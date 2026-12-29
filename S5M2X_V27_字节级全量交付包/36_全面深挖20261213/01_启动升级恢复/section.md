# 443-deep-data 01-boot · WF01/WF02/WF16 深挖（S5M2X V2.7）

> 对象：Panasonic DC-S5M2X（机型码 `MC8223X`），固件 V2.7（容器版本 `0x0274`）。
> 方法：**纯离线只读**。逐字节解析 `fw/S5m2XV27.bin`、`work/upd_tools/out/v27_plain/*`、`work/compress_pr_app.bin`、
> `work/smcentry/bootmon_27_full.bin`、`work/unpacked/*`；AArch64 逐指令反汇编（capstone 5.0.7）。
> 地址口径（CANON §3）：`file`=组件内偏移；app `VA=file+0x1_1CA36000`、`PA=VA+0x3_00000000`；
> loader1 载荷 `file0 = PA 0x08200000`；RTOS `file0 = VA 0x1_0F926000`、`PA=VA+0x3_00000000`。
> 证据等级：**◆** 本机字节/指令/真机页直证；**◇** 多源自洽强推断；**○** 未闭环。
> 合规：不含 AES 密钥本体、签名/公钥原始字节、机身序列号、公网 IP、口令；未连相机、未跑 QEMU、未改任何包/镜像。
> 产物：`rows.csv`（136 行，◆129/◇5/○2）、`relations.csv`（23 条写者→读者关系）、`graph.json`（WF01/WF02/WF16 三图）、
> `evidence/`（脚本/JSON/逐指令摘录/SHA 清单）、`qa.py`（已通过）、`README.md`。

---

## 0. 结论摘要（相对 443 §2/§3/§9 的新增与勘误）

1. **勘误（高价值）**：loader1 **不 DMA 8 个子镜像**。`loader1 main 0x082020A8` 只消费 `T1[0]`（rtos）并单独读 `compress_pr`；
   `T1[1..7]` 在该函数内无任何访问（◆ 全函数反汇编；BOOT-0084）。443 §2.3 的“读 program 表 → DMA 8 镜像”与 09d §3.3 的
   “按 8 项 load/entry/start/count DMA 到各自 PA”应改为“**loader1 只载 rtos + compress_pr**；U-Boot/kernel/DTB/rootfs 的载入在 RTOS/app 侧”。
2. **闭环（443 未决）**：`T1[0].alt_start/alt_count` = **热启动（warm）增量重载描述**：`mode!=0` 时只把扇区 `[0x5FF,0xD2E)`
   重载到 `PA 0x4_0F926000+0xBFC00`，且跳过 compress_pr 读取（◆ 0x082021F4-0x08202230）。09d 未决 #1 关闭。
3. **闭环（新机制）**：冷/热启动通过 **PA `0x4_00080100` 状态块** 传递：loader1 写 `+0x100`=compress_pr[0]、
   `+0x104`=compress_pr[4]、`+0x108`=mode（◆ 0x0820222C/0x08202264/0x08202274）；RTOS loader `0x1_0F958060` 读同一块
   决定“跳过/执行 LZ4”并取期望长度（◆ DEEP-01-0066/BOOT-0081）。该块即 443 未决 warm boot 的落点。
4. **闭环（quickboot 魔数对）**：`PA 0x4_00080C08 == 0xDEADCAFE0001BEEF` 的 quickboot 入口，写者有三处：
   EL3 park 服务 `0x0820BF80`（写 {entry,magic} 对 + wfi）、app `0x131F40`（写魔数）、app `0x131F90`（重启序列）；
   清除者两处：app 状态机 `0x132170` 与 loader1 冷路径 `0x08201D48`；读取者 = core3 分发 `0x08200248`（◆ DEEP-01-0071/0075-0078）。
   entry 取自 `PA 0x4_00080C00`（同一条 `stp` 写）。
5. **新增（UPD 容器边界）**：`data_align`（头 +0x08）不只是对齐：**它决定 TOC 记录步长**——`>0x1FF` 用 92 B/条，否则 **24 B/条紧凑记录**
   （只有 name/offset/size/logical，无 flags/SHA/IV），且紧凑记录 + `enc_mode=0` + 全局开关非 0 被拒（◆ 0x7CFE88-0x7CFF60、0x7D15C8）。
   这是 443/09d 完全未记录的第二种容器形态。
6. **新增（UPD 头部未记录字段）**：`+0x38 = 0x200`（与 header_size/data_align 同值，引擎全段无读取点，语义 ○）；`+0x44..0x1FF` 全 0；
   记录表尾 `0x17C4..0x1800` 共 `0x3C` B 全 0（可用于检出 record_count 被改）——DEEP-01-0012/0022。
7. **新增（记录边界）**：4 条空记录不占包内空间、其 `file_offset` 与下一条非空记录相同；记录名可重复（4 组/54 唯一），
   引擎按 index 遍历而不是按名字定位（◆ DEEP-01-0025/0026）。
8. **新增（NAND 写基址）**：引擎写记录时把 **NAND 相对基址固定为 `0x80000`**（`0x7D18CC`），逐记录写偏移 =
   `(record.logical - [sp+0x9c]) >> 9`（`0x7D1CBC`；`[sp+0x9c]` 初始 0x80000、另一分支 0x7D1BD4 可重设）——即 **UPD 的 `logical` 字段被当作 NAND 绝对逻辑偏移直接信任**（◆ BOOT-0116/0117）。
9. **新增（恢复边界量化）**：128 KiB 块共享实测：`T1+rtos 头` 同块 4（0x80000-0x100000）；`rtos 尾 + U-Boot 头` 同块 17
   （0x220000-0x240000，共享 23,552 B）；`U-Boot 尾 + kernel 头` 同块 19（0x260000-0x280000）；`eep_act/eep_exp` 小记录占 0x20000 槽（◆ DEEP-01-0029/BOOT-0133/BOOT-0134）。
10. **转折（443 未决 prop(0x89)）**：prop 系统是“id→下标→3 B 描述符→指针表→**MMIO 寄存器 bit**（可选反相）”。
    `prop(0x89)=!bit5(0xD151034)`、`prop(0x43)=bit7(0xD15101C)`、`prop(0x78)=bit0(0xD151030)`、`prop(0x7C)=bit4(0xD151030)`。
    真机普通模式页 `0xD151000` 实测 `0xD15101C=0xF8F`（prop(0x43)=1）、`0xD151034=0x53`（prop(0x89)=1）
    ⇒ **条件1 的 prop 子条件在普通模式即成立；条件2 被 prop(0x43)=1 否决**。443 §5“prop(0x89) 的物理含义决定盲刷可达性”的提问方向应修正（◆ BOOT-0128-0132）。
11. **新增（EL3 服务面）**：loader1 有 SMC 分发表（跳转表 @file 0xBE34）：功能号 3 → 写 `PA 0x084001F8/0x084001F0`
    （core3 下一级 entry/arg，函数 `0x08201D84`）；另有 park 分支（写魔数对 + wfi）、`0xD154244=8`、`0xD154024=0x80000` 等
    ——WF04/WF17 可复用的跨域事实（◆ DEEP-01-0073/0074/0075/BOOT-0080）。
12. **修正“盲刷三条件”表述**：条件1 = `(全局byte==0 || 全局u16==3) && prop(0x89)==1`；条件2 = `去抖 && 拨盘==3 && ADC(ch0x11)<=0x4D9 && prop(0x43)==0`
    （◆ 直译）。拨盘解码的档 3 ADC 窗已由算式给出：`[0xBE3,0xDA1]`；物理档位仍 ○（需机身/原理图）。

---

## 1. WF01：UPD 容器与 program（file / 逐字节）

### 1.1 端到端（本册覆盖）

```
fw/S5m2XV27.bin (179,207,168 B)
 ├─ 0x000..0x1FF  0x200 头：magic/size/align/model/ver/format/crc_mode/enc_mode/span/CRC32
 ├─ 0x200..0x2EB  签名/厂商/头副本/首组件/记录数
 ├─ 0x2EC..0x17C3 58×92 B 记录表（flags 2 明文 / 3 AES-5，逐记录 SHA-256 + IV 槽）
 ├─ 0x17C4..0x17FF 0x3C B 全 0（表尾填充）
 └─ 0x1800..EOF   组件负载（58 条记录 offset+size 自洽）
        │
        ├─ 记录 5: program (46,923,776 B, logical 0x80000)
        │     ├─ 0x000..0x0FF  T1 = 8×32 B（load/entry/start/count/alt_start/alt_count）
        │     ├─ 0x100..0x1FF  全 0（无第二表/无校验）
        │     └─ 0x200..0x1D4B3FF 8 子镜像首尾相接；其后 16,206,848 B 全 0xFF
        └─ 记录 6..57：compress_pr / postboot / eep / osd / lut / hm_d_nw …（logical 连续，见 1.4）
```

### 1.2 0x200 头逐字段（file 相对 `fw/S5m2XV27.bin`，实测）

| 偏移 | 长度 | 字段 | V2.7 值 | 说明 | 等级 |
|---:|---:|---|---:|---|---|
| 0x000 | 4 | magic | `55 50 44 00` | `UPD\0` | ◆ |
| 0x004 | 4 | header_size | 0x200 | 引擎要求 ≤0x200（否则 0x80000006） | ◆ |
| 0x008 | 4 | data_align | 0x200 | **同时决定 TOC 记录步长**（>0x1FF→92 B，否则 24 B） | ◆ |
| 0x00C | 16 | model | `MC8223X` | 身份 strcmp；format 低 nibble=0 时跳过比较 | ◆ |
| 0x01C | 2 | version | 0x0274 | 引擎要求 > cfg.min_version | ◆ |
| 0x01E | 2 | version_copy#1 | 0x0274 | 四处副本之一 | ◆ |
| 0x020 | 4 | format | 0x00010004 | 低 nibble=4 → 执行 model strcmp | ◆ |
| 0x024 | 4 | build_stamp | 0x02102019 | BCD 02/10 20:19 | ◆ |
| 0x02C | 4 | crc_mode | 3 | 白名单 {0,2,3}；3 → CRC 流 0x7CE758 | ◆ |
| 0x030 | 4 | reserved | 0 | 引擎要求 ==0 | ◆ |
| 0x034 | 4 | enc_mode | 3 | 白名单 {0,2,3}；3 → AES 流 0x7CF030 | ◆ |
| **0x038** | 4 | **未记录字段** | **0x200** | 443/09d 表未列；引擎校验段无读取点（语义 ○） | ◆ |
| 0x03C | 4 | data_span | 0x0AAE7A00 | =文件长−0x200；组件校验的 span 上限 | ◆ |
| 0x040 | 4 | crc32 | 0x752E308D | `zlib.crc32(file[0x200:])` 实测相等 | ◆ |
| 0x044..0x1FF | — | — | 全 0 | 头区除上述字段外无非零字节 | ◆ |
| 0x200 | 32 | 厂商 tag | `panasonic` | 9 B+NUL | ◆ |
| 0x220 | 64 | ECDSA P-256 | 指纹 6601f80a… | r‖s；63 B 非零；本体不入报告 | ◆ |
| 0x2A0 | 64 | header_copy | =header[0:0x40] | 逐字节相同（双份头） | ◆ |
| 0x2BC/0x2BE | 2+2 | version_copy#2/#3 | 0x0274 | 四处版本一致 | ◆ |
| 0x2E0 | 4 | first_component | 0x1600 | 绝对首组件 = 0x1800 | ◆ |
| 0x2E4 | 4 | payload_bytes | 0x0AAE6400 | =span−0x1600，自洽 | ◆ |
| 0x2E8 | 4 | record_count | 58 | 0x2EC 起 92 B/条 | ◆ |
| 0x2EC | 58×92 | records | — | 见 1.3 | ◆ |
| 0x17C4..0x1800 | 0x3C | 表尾填充 | 全 0 | record_count 被改大/改小可从“填充被吞/孤儿记录”检出 | ◆ |

### 1.3 58 条记录：核对结果与边界条件

- **逐条 SHA-256 全部对上**：58/58 记录的 `sha256`（明文摘要）== 解密后 `v27_plain/` 组件的 SHA-256（◆；`upd_program_crosscheck.json`）。
- 分类：**4 空**（boot/loader2/loader3/storage，`size=0`）+ **11 明文**（flags=2）+ **43 AES-5**（flags=3）。
- **空记录不占空间**：空记录的 `file_offset` 与下一条非空记录相同（boot/loader1 均 0x1600；loader2/3/storage+program 均 0x21800）。
  ⇒ 若只按 `file_offset+size` 判断，空记录与后继重叠不是错误，是格式约定（DEEP-01-0025）。
- **记录名可重复**：`postboot1_r[7,12]`、`postboot3_r[9,13]`、`postboot5_r[11,14]`、`dsp_eisldc_[45,46]`；
  唯一名 54 个。引擎按 index 取记录（`0x7CFE40` 入参 w1=index），特殊记录白名单按名 strcmp —— 重名记录不会被“名字”区分（DEEP-01-0026）。
- 记录字段（92 B）：`+0x00 name[12] / +0x0C file_offset / +0x10 size / +0x14 logical / +0x18 flags / +0x1C sha256[32] / +0x3C iv[16]`；
  本册只记 IV 位置，不抄值（◆）。

### 1.4 NAND logical 布局（记录 +0x14）与新发现的边界

58 条非空记录的 logical 全部 **64 KiB（0x10000）对齐**。布局特征（◆ 实测）：

| 特征 | 数据 | 含义 |
|---|---|---|
| 起止 | 首条 logical 0x0（loader1），末条结束 0xABE0000（180,224,000 B） | 约 172 MiB 逻辑占用 |
| 空隙 | loader1 尾 0x20000 → program 0x80000（3×128 KiB） | loader2/loader3/storage 三个空槽预留 |
| eep 小记录 | eep_act_a/b(512B)、eep_exp_a/b(12288B) 各占 0x20000 槽 | eep 类按 128 KiB 擦除块落槽 |
| 64 KiB 空洞 | hr_c_prog→hr_d_prog、pzm_data→xtk 各 0x10000 | 目标区域对齐要求 |
| 仅 64 KiB 对齐 | dsp_kizu_d(0x9F90000)、dsp_eisldc_#2(0x9FB0000)、raw_kizu_d(0x9FD0000) | 不要求 128 KiB 对齐 |
| 连续段 | program(0x80000)+…+compress_pr(0x2D40000) 首尾恰好相接 | 大组件按 128 KiB 整数倍排布 |

> 逻辑容量 250 MiB 口径来自 R290（◇）；本册只直证“已用逻辑末尾 = 0xABE0000”。

### 1.5 program 容器与 T1（8×32 B）

| # | 名称 | program 内偏移 | size | load PA | start/count | alt_start/alt_count |
|---:|---|---:|---:|---:|---|---|
| 0 | rtos | 0x200 | 1,726,976 | 0x4_0F926000 | 1 / 0xD2D | **0x5FF / 0x72F** |
| 1 | linux_entry | 0x1A5C00 | 0 | 0x4_03700000 | 0xD2E / 0 | 同左 |
| 2 | uboot | 0x1A5C00 | 309,248 | 0x4_00180000 | 0xD2E / 0x25C | 同左 |
| 3 | kernel(gzip) | 0x1F1400 | 5,625,856 | 0x4_00200000 | 0xF8A / 0x2AEC | 同左 |
| 4 | devicetree | 0x74EC00 | 26,624 | 0x4_01290000 | 0x3A76 / 0x34 | 同左 |
| 5 | rootfs_slram0 | 0x755400 | 3,497,984 | 0x4_012A0000 | 0x3AAA / 0x1AB0 | 同左 |
| 6 | rootfs_slram1 | 0xAAB400 | 19,226,624 | 0x4_016A0000 | 0x555A / 0x92B0 | 同左 |
| 7 | image7 | 0x1D01400 | 303,104 | 0（不加载） | 0xE80A / 0x250 | 同左 |

自洽性（全部 ◆）：`count*512 == size`（8/8）、8 段首尾相接无 gap、数据止于 0x1D4B400、其后 16,206,848 B 全 0xFF、
`0x100..0x1FF` 全 0（无第二表/无 checksum/无签名）；`T1[0].alt_start+alt_count = 0xD2E = T1[1].start`，
即 alt 描述 rtos 自身范围的第二段（warm 重载用；见 §2.2）。

子镜像交叉核对（独立解包器 `work/unpacked/`）：

| 子镜像 | 切片 SHA-256 | 外部对照 | 结果 |
|---|---|---|---|
| rtos | d5560d15… | work/unpacked/rtos/rtos.bin | ✅ |
| uboot | db60b0cc… | work/unpacked/uboot/uboot.bin | ✅ |
| devicetree | d7d5db72… | work/unpacked/dtb/devicetree.dtb | ✅ |
| image7 | 3a589041… | work/unpacked/image7/image7.bin | ✅ |
| kernel | d3bba1ce…(gzip) | 解压 13,834,248 B，SHA 671b7dcf…7f52 | ✅ |
| rootfs0 | hsqs，bytes_used 3,494,565 | squashfs 4.0/LZO，block 128 KiB | ✅ |
| rootfs1 | hsqs，bytes_used 19,226,570 | squashfs 4.0/LZO，block 128 KiB | ✅ |

---

## 2. WF02：上电与启动链（逐跳地址 / 寄存器 / 失败分支）

### 2.1 三条线的端到端

```
PMIC 上电 → BootROM
  └─ loader1：组件 0x800 头(version=1,load=entry=0x08200000,size=0x1F800,header=0x800) + 载荷 129,024 B @PA 0x08200000
       ├─ EL3 入口清零寄存器 → cache/TLB 初始化 → UART 115200 → 清 PA 0x4_00080000 状态块(0x100 B)
       ├─ main 0x082020A8：
       │    ├─ 读 program T1（分区0，4×512 B → sp+0x60）
       │    ├─ mode = 0x08201550()；写状态块 0x4_00080108
       │    ├─ cold：读 T1[0] start=1/count=0xD2D → PA 0x4_0F926000
       │    │  warm：读 T1[0] alt=0x5FF/0x72F → PA 0x4_0F926000+0xBFC00（只第二段）
       │    ├─ cold：读 compress_pr 头(sector 0x16600,4) + 载荷(sector 0x16604) → PA 0x4_2D0E0000
       │    │        并把 compress_pr[0]/[4] 写状态块 +0x100/+0x104
       │    ├─ 0x08201DF4(T1[0].entry)：写 PA 0x08400200 → 0x08200408(SCR_EL3=0x400,SPSR_EL3=0x3C5) → eret EL1h
       │    └─ core3 分支：先看 PA 0x4_00080C08 quickboot 魔数对，再冷路径 [0x084001F8]/[0x084001F0]
       └─ EL3 SMC 服务：功能号 3 → 0x08201D84(entry,arg) 写 [0x084001F8]/[0x084001F0] 并置 0xD154244=8
                      park 分支 0x0820BF80 → 写 {entry,0xDEADCAFE0001BEEF} 到 PA 0x4_00080C00/08 → wfi
RTOS core0-2：eret 到 0x4_0F926000 → RTOS loader 0x1_0F958060
  ├─ 读 PA 0x4_00080108：非 0 → ret（warm，app 已在 DRAM）
  └─ cold：packed=[0x104] 三道门 → LZ4 → PA 0x4_1CA36000 → 校验 ==[0x100]=36,160,000 → app 入口
core3：冷路径 → 0x0820B3D0(entry,arg) → U-Boot（entry 由上层预置）；quickboot → 直接跳 [0x4_00080C00]
U-Boot → booti → kernel → DTB/rootfs → init → 守护进程 → 首屏
```

### 2.2 冷/热启动：新增的完整机制（443 未决）

| 项 | 冷启动（mode==0） | 热启动（mode!=0） | 证据 |
|---|---|---|---|
| RTOS 读段 | T1[0] start=1,count=0xD2D → PA 0x4_0F926000 | T1[0] alt_start=0x5FF,alt_count=0x72F → PA 0x4_0F926000+0xBFC00 | 0x08202188/0x082021F8（◆） |
| compress_pr | 读头(sector 0x16600)+载荷(sector 0x16604) 到 PA 0x4_2D0E0000 | **跳过读取**（cbnz mode → 0x0820228C） | 0x08202230/0x0820248（◆） |
| 状态块写 | +0x100=packed 期望长度、+0x104=packed、+0x108=0 | 同写、+0x108=nonzero | 0x0820222C/64/74（◆） |
| RTOS loader | 读块 → LZ4 三道门 → app 入口 | 读块 byte[+8]!=0 → 直接 ret（app 保留在 DRAM） | 0x1_0F958070（◆） |

> 044 判定：mode 由 `0x08201550` 读板级/PMIC 寄存器块（0x08200550 内读取 `[x+0x2200..0x220C]`）后综合，不是静态常量；
> 具体 bit 语义 ○（需 PMIC 文档/真机寄存器扫描）。

### 2.3 core3 与 quickboot：写者/清者/读者全表（新增）

| 角色 | 地址 | 动作 | 等级 |
|---|---|---|---|
| 写者① EL3 park 服务 | `0x0820BF9C` | `stp x19,0xDEADCAFE0001BEEF → PA 0x4_00080C00/08`，随后 dsb/isb/wfi | ◆ |
| 写者② app | `0x131F40` | `memcpy(PA 0x4_00080C08,&magic,8)`，成功置 `[x19+0x10]=1` | ◆ |
| 写者③ app 重启序列 | `0x131F90` | 写魔数 → 全局置 3 → `0x7D2A80` 对 PA 0x4_00080C00 做 cache 维护 → 置标志 2 | ◆ |
| 清者① app 状态机 state0 | `0x132170` | `memset(PA 0x4_00080C08,0,8)` 后调 loader `0x7D27E0` | ◆ |
| 清者② loader1 冷路径 | `0x08201D48` | `stp xzr,xzr,[0x4_00080C00]`（当 mode==0） | ◆ |
| 读者 | `0x08200248` | 读 PA 0x4_00080C08 比魔数：匹配→清魔数→`x0=[0x4_00080C00]`→0x0820B3D0(entry,0) | ◆ |
| cache 维护 | `0x7D2A80`→`0x9A0EA0` | 对 PA 0x4_00080C00 做 clean/invalidate（非普通 memcpy） | ◆ |

> 089 判定：`PA 0x4_00080C00`（entry）与 `+0x08`（magic）由同一条 `stp` 成对写入 ⇒ 魔数有效时 entry 必然有效。
> 443/09d 只写了“core3 比 magic”，未给出任何写者；本表补全。

### 2.4 EL3 服务面（SMC 分发表）与跨域寄存器

- loader1 内存在 SMC 分发跳转表（file 0xBE34：`ldrb w2,[x3,w2]; add x2,x3,w2,sxtb #2; br x2`），各分支处理功能号；
  已确认：功能号 `x19==3` → `0x08201D84(entry=x0,arg=x1)` 写 core3 交接（◆ DEEP-01-0074）。
- 分支内还出现：`0xD154244 = 8`（core3/U-Boot 交接）、`0xD154244 = 6`（RTOS 交接，0x08201E38）、`0xD154024 = 0x80000`、
  读 `0xD154024` bit3、读 `0x0C86A010` bit3 等（◆ 反汇编；语义 ○，WF04/PMIC 域可接）。
- **0xD154244 双值**是第一个可交叉复用的跨域事实：RTOS 交接写 6、core3/U-Boot 交接写 8（BOOT-0080）。

### 2.5 其余逐跳（与 09d 一致项，只列要点）

| 阶段 | 关键值 | 依据/等级 |
|---|---|---|
| EL3 入口首指令 | `0x08200000 mov x0,xzr`，随后寄存器清零 | ◆ |
| VBAR_EL3 / SP_EL3 | VBAR=0x0820C800；SP_EL3=0x0840D190/590/990/E190 | ◆（09d 表 + 本轮 0xAA0 字面量） |
| 串口 | main 早期 `w1=0x1C200`（115200） | ◆ DEEP-01-0060 |
| T1 读 | `0x0820215C bl 0x08205E08(part=0,count=4,off=0)` → sp+0x60 | ◆ |
| T1 信任边界 | 无 magic/CRC/签名；load PA 与 entry 直接被使用（load 作 DMA 目的、entry 作 ELR），仅靠分区范围检查 | ◆ BOOT-0085 |
| DDR 参数表 | `file 0xD3D0` u16 序列（0x26/0x29/0x33/0x3A/0x43/0x4A…），由 `0x08201D5C` 消费 | ◆ BOOT-0092 |
| compress_pr 头 | [0]=36,160,000、[4]=14,783,531（本册只列数值，不涉密钥） | ◆ |
| RTOS 门 1/2/3 | packed-1≤0x7DFFFFFF；LZ4>0；输出==[0x100]；cap=0x2380000 | ◆ BOOT-0082 |
| app 入口 | `bl 0x1_0F9373D4` + 尾跳 `0x1_0F937294` → br app+0xBB0280（VA 0x1_1D5E6280） | ◆（入口值沿用 04/236-a 口径） |
| U-Boot | 0x30 B 自定义头（b #0x28/load=0x4_00180000/FDT off 0x4AC00）；bootcmd `unzip…; booti…` | ◆（切片 SHA）/◇（字段语义引 09d） |
| booti 重定位 | Image 落 PA 0x4_03880000（09d 由 GPL 源码 + defconfig 逐字匹配；未采到真机 “Moving Image” 日志） | ◇ |
| kernel | Image 13,834,248 B，SHA 671b7dcf…；bootargs 见 09d §5.2（本轮未重读 DTB 全属性） | ◆（Image）/◇（cmdline） |
| rootfs0/1 | squashfs 4.0/LZO；bytes_used 3,494,565 / 19,226,570 | ◆ |
| init | inittab→finit→rc.local→S02/S03/S10→nwa→守护进程（09d §8，本轮未重跑） | ◇ |
| image7 | 75,776 u32；首字 0xA0000002；0x10000 起 (addr,value) 对；末 0xF0000000 结束；T1 load=0；loader1 不加载；消费方 ○ | ◆（结构）/○（消费者） |

---

## 3. WF16：盲刷 / 更新引擎 / 可恢复边界

### 3.1 状态机

```
启动任务 0x73E110 → 0x73F0AC
  └─ 扫描 0x988710：500×0x697 tick 等待 → 身份 MC8223X → 探 a:
       ├─ a: 不 ready → 探 b:（同样 e→普通）→ 失败退出
       └─ a: ready
            ├─ a:\MC8223Xe.upd 存在 → mode=3 → 引擎 → 0x7D151C 拒绝(0x80000064) → LED6（不回退普通文件）
            ├─ a:\MC8223X.upd 存在  → mode=2 → 引擎
            └─ 都不存在 → 退出（不探 b:）
 条件1 0x747410：(global_byte==0 || global_u16==3) && prop(0x89)==1
 条件2 0x771CE0：0x743EA0 去抖 && 拨盘解码==3 && ADC(ch 0x11)<=0x4D9 && prop(0x43)==0
```

### 3.2 prop 注册表机制（新解，替代“prop 物理含义未知”）

`prop(id)`（入口 file 0x7F2C80）对 class-0 id（id≤0x135）执行：

```
index = value_table[id]                       # u32 表 @app file 0x1E8AD20
desc  = descriptor_table[index]               # 3 B/项 @app file 0x2248160；desc[2]&0x60=“bit 型”
bitv  = (u32@ptr_table[index>>4] >> (index & 0xF)) & 1   # ptr_table u64[index>>4] @app file 0x22487A8
prop  = invert_table[id] ? bitv^1 : bitv       # u8 表 @app file 0x1E8B200
```

本册解出的门用 prop 与其真机值：

| prop | value_table | 描述符 | 指针表项 | bit | 反相 | 真机普通模式实测 | prop 值 |
|---:|---:|---|---|---|---|---|---:|
| 0x40 | 0x64 | 000036 | 0xD15101C | 4 | 否 | 0xD15101C=0xF8F | 0 |
| **0x43** | 0x67 | 01003e | **0xD15101C** | **7** | 否 | 同上 | **1** |
| 0x78 | 0xB0 | 000036 | 0xD151030 | 0 | 否 | 0xD151030=0x7BE | 0 |
| 0x7C | 0xB4 | 000036 | 0xD151030 | 4 | 否 | 同上 | 1 |
| **0x89** | 0xC5 | 01003e | **0xD151034** | **5** | **是** | 0xD151034=0x53 | **1** |
| 0x8A | 0xC6 | 03003f | 0xD151034 | 6 | 否 | 同上 | 1 |

结论：
- **prop 不是 EEPROM 属性，而是 MMIO 状态位读取**（0xD151010..0xD151064 一组 misc_top 状态寄存器；指针表还含 0xDFFB000.. 与 0xD151414..）。
- 普通模式真机会话：`prop(0x43)=1` ⇒ **条件2 的 prop 子条件不成立**；`prop(0x89)=1` ⇒ 条件1 的 prop 子条件成立。
  ⇒ 443 §5 的“prop(0x89) 物理含义决定盲刷可达性”应改为“**prop(0x89) 在普通模式即满足；真正否决普通模式的是 prop(0x43)=1**”。
- 真机页来自 443 交付包 `11_真机服务模式/page_0D151000.bin`（单会话普通模式只读）；不同状态（服务模式/盲刷流程）位值可能不同 ⇒ 未跨会话验证 ○。

### 3.3 拨盘解码（0x770320）

| ADC(ch 0x1C) 窗口 | 返回 |
|---|---|
| `[0x000, 0x0DF]` | 2 |
| `[0x270±0xDF]` | 0 |
| `[0x4F7±0xDF]` | 7 |
| `[0x7AA±0xDF]` | 8 |
| `[0xA29±0xDF]` | 4 |
| `[0xCC2±0xDF]` = `[0xBE3,0xDA1]` | **3（盲刷要求）** |
| 其余/不匹配 | 2（默认） |

> 窗口比较用 “减常量后取绝对值 ≤0xDF”，按 0x270/0x4F7/0x7AA/0xA29/0xCC2 顺序短路；0x000 档先判 `adc<=0xDF`（◆）。
> 物理档位映射仍 ○：只知 6 个可识别 ADC 值，档 3 的物理丝印/档位需机身或原理图。

### 3.4 引擎：校验顺序与错误码（直证）

| # | 检查点 | 位置 | 失配错误码 |
|---:|---|---|---|
| 1 | magic `UPD\0` | 0x7CF410 | 0x80000064 |
| 2 | header_size ≤0x200 | 0x7CF440 | 0x80000006 |
| 3 | data_align ≤0x200 | 0x7CF460，0x7D14DC（w23!=0 时另要求 >0x1FF） | 0x80000064 / 0x80000006 |
| 4 | 机型 strcmp（format 低 nibble=0 时跳过） | 0x7D14FC/0x7D1798 | 0x80000064 |
| 5 | version > cfg.min_version | 0x7D1504 | 0x80000064 |
| 6 | cfg.mode==3 拒绝 | 0x7D151C | 0x80000064 |
| 7 | crc_mode ∈ {0,2,3} | 0x7D1528 | 0x80000006 |
| 8 | enc_mode ∈ {0,2,3} 且 header+0x30==0 | 0x7D1560/0x7D1588 | 0x80000006 |
| 9 | 紧凑记录(24B)+enc==0+w23!=0 拒绝 | 0x7D15C8 | 0x80000006 |
| 10 | 组件：CRC/AES/SHA-256；policy!=1 时 ECDSA | 0x7CF630/0x7CEB00 | 0x80000065/66 |
| 11 | 记录 index 越界 / 未解析 | 0x7CFE00/0x7CFF70 | 0x80000003/05 |
| 12 | eep 标志冲突 | 0x7D1CA8 | 0x8000000C |
| 13 | 读错误/空指针 | 0x7CF5DC/0x7CF5E8 | 0x8000000B/0x80000002 |

- AES key 缓冲：引擎把 **RTOS VA 0x1_0F9E6B90 的 16 B** 拷入 ctx+0x60（0x7CF2E0），再以 key_len=0x80 bit 装入 AES 上下文
  （0x7C27A0）；**本册只记位置/长度，不记密钥值**（BOOT-0111）。
- policy：`eep_fix+0x1801A` u16 ==1 → 跳过 ECDSA（0x7CEB00）；提交阶段 eep_fix 保活段为
  `+0x1C020(16B)/+0x1C040(6B)/+0x17E00(512B)/+0x1FE00(512B)`，`+0x1801A` 不在其中 ⇒ 整包安装后 policy 复位（◆ BOOT-0114）。
- keep-alive 跳过表（按名 strcmp）：`loader1/loader2/loader3/program/storage/eep_ow_a/eep_ow_b/eep_adj`（8 个；名称实体 0x1E2CF58 起）。

### 3.5 写路径逐层（新：logical→偏移的消费者）

```
记录取出 0x7CFE40(index) → out{+0x10=data指针, +0x18=size, +0x1C=logical}
   │  步长：header+8>0x1FF → 92 B/条；否则 24 B/条
   ├─ 紧凑/首条：0x7E4DF0(size,buf) → (size+0x1FF)>>9 → 0x1003140(part=0, sector=0, count, buf)
   └─ 一般：0x7E4E40(sector=(logical-0x80000)>>9, count=size>>9, buf) → 0x1003140
        └─ 0x1003140 分区写：dev=[[0x1003000+0x248]]；dev+0x60 起 4 项×12 B {+0=base_sector,+4=size_sectors}
             ├─ count==0/part>3/buf==NULL → 3；越界/sector+count>size → 3
             └─ 0x1101590(base+sector,count,buf) FTL 扇区写
                  ├─ 几何 struct=[[0x1101000+0x6B8]]，+0x0C/+0x10/+0x18/+0x1C 参与块号上限 (C-C%1000)*B 计算；越界 → -2
                  └─ 0x1100380 块写（+0x14/+0x18/+0x1C 求块内偏移）→ 0x10FFD60 页编程
提交：0x7D1D68 → 0x1003460（{ptr,bytes,1,flags}）；加锁 0x1002F70 / 解锁 0x1002F00
```

- **写基址常量 0x80000**：`0x7D18CC mov w0,#0x80000; str [sp+0x9c]`，恰等于 UPD `program.logical`；另一分支 `0x7D1BD4` 会把 `[sp+0x9c]` 改写为某条记录的 logical（分支归属 ◇）。
- **写后回读校验未发现**：写链 0x7E4DF0/0x7E4E40/0x1003140/0x1101590/0x1100380 全段无“读回+memcmp”序列；
  0x7E4E90 的读只用于非对齐头/尾 RMW ⇒ 回读校验 ○（BOOT-0122）。
- FTL 页/块几何常量（页 2 KiB+OOB 64 B、64 页/块、2048 块、128 KiB 擦除）来自 R290（◇）；本册直证的是**代码里几何字段的位置与使用方式**（+0x0C/+0x10/+0x14/+0x18/+0x1C）与分配粒度 64 KiB（◆）。

### 3.6 可恢复边界（量化到 128 KiB 块）

| 对象 | NAND logical | 所在 128 KiB 块 | 风险 |
|---|---:|---|---|
| program T1（0x100 表） | 0x80000..0x80200 | **block 4**（0x80000-0x100000） | 与 rtos 头同块：块级擦写伤到 T1 ⇒ loader1 解析失败 ⇒ **不可救** |
| program#0 rtos | 0x80200..0x225C00 | block 4..17 | rtos 坏 = 不可救 |
| compress_pr | 0x2D40000..0x3D40000 | block 362..489 | 通道本体坏 = 不可救 |
| program#2 U-Boot | 0x225C00..0x271400 | **block 17 头段 + 18 + block 19 头段** | 与 rtos 尾同块 17（共享 23,552 B）；块级 RMW 缺失或掉电 → 可能连带 #0 |
| program#3 kernel | 0x271400..0x7CEC00 | block 19 头段.. | 与 U-Boot 尾同块 19（共享 0xEC00） |
| program#4..#7 | 0x7CEC00..0x1D01400+0x4A000 | 后续块 | 可救（前提：写入完成 + 未伤 #0/头块） |
| postboot1–5 / eep 资源类 | 0x3D40000.. | 各自块 | 可救（eep 逐机校准另备份） |

> 结论不变（三级链 loader1→program#0→compress_pr 任一坏 = 无软件通道）；
> 新增的是“**为什么 program 头/rtos 头特别脆**”：它们与 program 表同块，块级操作/掉电会一起带走 T1。443 §5.5 的定性说法得到块号级量化。

---

## 4. relations.csv：写者→读者关系（本次重点）

旧 20,063 行总表只有 66 行同时写了写者和读者，WF01/07/14 为 0。本册把 WF01/02/16 的链拆成 **23 条** 结构化关系（同一 rid 可多行），核心 10 条：

| subject | writer | reader | 条件 |
|---|---|---|---|
| 状态块 +0x108（mode） | loader1 `0x0820222C` | RTOS loader `0x1_0F958070` | 每次启动；非 0=warm 跳过 LZ4 |
| 状态块 +0x100/+0x104 | loader1 `0x08202264/74` | RTOS loader `0x1_0F9580C0/7C` | cold 期望长度/输入长度 |
| program T1 | UPD 引擎（写 program 记录） | loader1 `0x0820215C` | 每次冷启动；无 CRC/签名 |
| T1[0] alt | UPD program 记录 | loader1 `0x082021F8` | warm 分支 |
| quickboot 魔数对 | EL3 park `0x0820BF9C` / app `0x131F40` | core3 `0x0820024C` | 下次上电；写 entry 对 |
| core3 交接 | loader1 `0x08201D84` | core3 `0x0820B46C` | SMC 功能号 3 |
| core0-2 交接 | loader1 `0x08201DF4` | `0x0820041C`（ELR） | eret EL1h |
| 引擎 w23 全局字节 | app `0x68F0E0/68F0FC` | 引擎 `0x7D12E4` | 更新/盲刷；RTOS 初值=1 |
| AES key 缓冲 | RTOS VA `0x1_0F9E6B90` | 引擎 `0x7CF2E0`→`0x7C27A0` | 每次更新（不记值） |
| UPD logical→写偏移 | TOC +0x14 | `0x7D1CBC`→`0x7E4E40` | 逐记录；base 0x80000 |

其余见 `relations.csv`（保留 3 条 ○：T1[1..7] 消费者、image7 消费者、0xD154244 读取者）。

---

## 5. 未决清单（本册新增/收窄）

| # | 项 | 状态 | 说明 / 下一步 |
|---:|---|---|---|
| 1 | 拨盘档 3 的物理位置 | ○ | 已得 ADC 窗 `[0xBE3,0xDA1]` 与 6 档短路序；需机身丝印/原理图或真机拨盘扫描 |
| 2 | `0x08201550` 冷/热 mode 的寄存器 bit 语义 | ○ | 已定位读块 `[x+0x2200..0x220C]` 与 UART/延时调用序列；需 PMIC 文档或真机寄存器 A/B |
| 3 | EL3 SMC 功能号完整表 | ○ | 分发跳转表 @file 0xBE34；已确认 x19==3 与 park 分支，其余分支待逐项映射 |
| 4 | T1[1..7] 的读取者 | ○ | loader1 已排除；候选 app loaders `0x7D27E0…0x7D2A80` 及 RTOS NAND 中间件，未逐项证实 |
| 5 | image7 消费者 | ○ | 结构/切片已复核；loader1/T1 排除；DSP 初始化数据仍为假设 |
| 6 | 写后回读校验 | ○ | 全链未发现；不排除 FTL/硬件层，需 NAND 写日志或真机对比 |
| 7 | `0x4_036FFFC` / `0x4_001FFFFC` 标记字语义 | ○ | app 状态机写入/比较（0x1320FC-0x132114 / 0x1321C8），含义待定 |
| 8 | 紧凑 24 B TOC 的实际使用场景 | ○ | 引擎支持且限制 enc!=0；官方 V2.7 未使用；可能是“内存镜像/特殊包”形态 |
| 9 | 头部 +0x38=0x200 语义 | ○ | 无读取点；疑为容器保留的对齐/块大小 |
| 10 | 条件1 的两个全局（byte/u16）来源 | ○ | 只定位到 0x747458/0x747460 指针，未回溯写者（可能是启动任务状态） |
| 11 | 真机不同状态下 prop 位值 | ○ | 仅普通模式单会话页；服务模式/盲刷候选态需只读复采 |
| 12 | 0xD154244=6/8 的硬件动作 | ○ | 跨域事实；需 PMIC/复位域文档或真机寄存器读 |

---

## 6. 相对 443 / 09c / 09d 的增补与勘误

| # | 位置 | 旧表述 | 本册 | 等级 |
|---:|---|---|---|---|
| 1 | 443 §2.3 / 09d §3.3 | loader1 读 program 表 → DMA 8 镜像 | **只载 T1[0] + compress_pr**；T1[1..7] 无消费者（BOOT-0084） | ◆ 勘误 |
| 2 | 09d 未决 #1 | T1 alt 语义未定 | alt = warm 增量重载段（0x5FF/0x72F → PA+0xBFC00） | ◆ 闭环 |
| 3 | 443 §5 未决#1 | prop(0x89) 物理含义决定盲刷可达性 | prop=MMIO 位读取；prop(0x89)=!bit5(0xD151034)，普通模式=1；否决位是 prop(0x43)=bit7(0xD15101C)=1 | ◆ 改写提问 |
| 4 | 443 §5 未决 warm boot | warm 链路未动态验证 | 状态块 +0x100/104/108 写者/读者/三道门全部定位 | ◆ |
| 5 | 443 §1.2/09d §2.2 | 记录固定 92 B | 还有 24 B 紧凑形态（由 data_align 决定），及“紧凑+enc0+w23”拒绝规则 | ◆ 新增 |
| 6 | 443 §1.1 | 头字段表 0x00..0x44 | 补 `+0x38=0x200`、`+0x30=0` 校验、`+0x44..0x1FF` 全 0 | ◆ |
| 7 | 443 §2.2 | program 头无 checksum（正确） | 补：T1 表尾/0x100..0x1FF 形状、alt 自洽、切片外部 SHA 交叉 | ◆ |
| 8 | 09c §3.1 | 写路径层号（基本正确） | 补：写基址 0x80000、offset=(logical-base)>>9、分区表 dev+0x60 4×12B | ◆ |
| 9 | 09c §2.2 | 盲刷三条件（条件1 表述为 prop(0x89)==1） | 补条件1 的“或”分支实测、条件2/去抖的 prop 位映射与真机值 | ◆ |
| 10 | 443 §4.2 / 09c §5.5 | “可救/不可救”定性 | 量化到 128 KiB 块号（block 4/17/19 共享），T1 与 rtos 头同块 | ◆ |
| 11 | 09d 未决 #6 | DDR/NAND 搬运耗时未实测 | 未推进（仍 ◇）；但补 DDR 参数表位置与消费函数 | ◇ |
| 12 | 443 未决 quickboot | 无写者 | 三个写者 + 两个清者 + cache 维护全部定位 | ◆ 新增 |

---

## 7. 复跑（纯离线）

```bash
cd <workspace>
PY=.venv-mac/bin/python3
# 1) 容器/记录/program 全量核对（58 SHA、T1、切片、logical 布局、块共享）
$PY analysis/443-deep-data/01-boot/evidence/parse_upd_program.py
# 2) prop 注册表解码 + 真机页对照
$PY analysis/443-deep-data/01-boot/evidence/prop_decode.py
# 3) 逐指令证据摘录（loader1/main/RTOS loader/引擎/条件/prop/quickboot）
$PY analysis/443-deep-data/01-boot/evidence/gen_dis_excerpts.py
# 4) 重新生成 rows.csv + relations.csv
$PY analysis/443-deep-data/01-boot/evidence/build_rows.py
# 5) QA（18 列/rid 唯一/必填/地址/◆ 占比/relations/graph/evidence sha）
$PY analysis/443-deep-data/01-boot/qa.py
# 任意地址反汇编（app/boot/rtos）
$PY analysis/443-deep-data/01-boot/evidence/a64.py app 0x7D12C0:0x120
$PY analysis/443-deep-data/01-boot/evidence/a64.py boot 0x21F8:0x30
$PY analysis/443-deep-data/01-boot/evidence/a64.py rtos 0x32060:0x80
```

输入（只读）：`fw/S5m2XV27.bin`、`work/upd_tools/out/v27_plain/`（58 组件+manifest）、`work/compress_pr_app.bin`、
`work/smcentry/bootmon_27_full.bin`、`work/unpacked/{rtos,uboot,dtb,kernel,rootfs0,rootfs1,image7}`、
`analysis/443-S5M2X_V27_交付包/11_真机服务模式/page_0D151000.bin`。
产物 SHA 清单：`evidence/sha256.txt`。

## 8. 边界与合规

- 未连接相机、未启动 QEMU、未访问网络、未写 NAND、未修改任何固件包/交付包；只在 `analysis/443-deep-data/01-boot/` 落盘。
- 不写 AES 密钥本体、ECDSA/IV 原始字节、机身序列号、公网 IP、口令；AES 只记“RTOS VA 0x1_0F9E6B90 的 16 B → ctx+0x60”位置关系。
- 所有“表”给：表地址（file/VA/PA）、条目大小、条目数、字段偏移、消费者函数；每条事实可回 `evidence/` 或 rows.csv 的 evidence 列。
- 本册相对 443 的“原字节事实”与“推断”严格分级：凡只引旧报告而未本轮直读的（如 bootargs/init 脚本/DDR 时序量级/写后回读缺失的反证）
  在 rows.csv 标 ◇/○，并在 section 中注明。


---

## 9. 救砖可行性深挖增补（2026-12-29，BOOT-0137–BOOT-0157）

> 对象：本机变砖状态（`0x0379` U-Boot 写坏 CPU3、`loader1=s3`、零售 strap mode 7、RTOS CPU0-2 仍活）。
> 方法：纯离线只读（本机字节 + 逐指令反汇编 + 已有真机只读记录的交叉），**未连接相机、未写 NAND、未改任何包/镜像**。
> 新证据行 21 条：`BOOT-0137`–`BOOT-0157`（`rows.csv` 共 157 行，WF02=55 / WF16=50）；`relations.csv` 新增 4 条。

### 9.1 BootROM 层

- **模式分派仅由 strap 决定**：`0x0800E38C` 读 `[0x15FF4000]&0xF`（PA `0x0DFF4000`）存 `0x10407C68`；零售 `0x70000007 → mode 7`；无按键/软件覆写（BOOT-0137）。
- **Mode 2/3 `/SD.DAT` 免签**：`0x0800E190` 在 FAT 根目录按 8.3 名 `SD      .DAT` 读整文件到 `0x10200000`（PA `0x08200000`），无头/无签名/无校验，`0x0800E320→0x0800E664→0x08001104` 直接 `br x0`（BOOT-0138）。
- **Mode 4 USB**：`0x0800E518` 初始化 DWC3 `0x19880000`，收镜像到 PA `0x08200000`，成功状态 `0x0a` 后经同一跳转链进入；VID/PID `0x2B88/0x200F` 仅外部文献（◇）（BOOT-0139）。
- **Mode 7 失败不降级**：`0x0800E3B8` 对 mode 5–11 直接 `b 0x0800E508`；mode 7 只有 table `0x104002A8[7]` 返回 `w20=0` 才成功，非 0 只有 `w20==1` 重试（最多 4 次）后仍 `0x0800E508 b .`；无 NAND 内容依赖路径跳到 SD/USB（BOOT-0140）。
- **ROM 别名窗口**：`0x0800E190` 内硬编码 SD 基址 `0x21820000/0x21824000`、MDR/clock `0x15150000`、缓冲 `0x10200000`，全是硬件 PA `+0x08000000`；只在 ROM 自身别名窗口成立（BOOT-0141）。

### 9.2 loader1 (s3)

- 相对 V2.7 原厂共 **210 个差异字节**：入口 `0x00800` 由 `e0 03 1f aa` 改为 `00 58 00 14`（`b 0x08216000`）；其余在 `0x16800–0x168E7` 的 232B cave（BOOT-0142）。
- cave 在 `0x08216000` 读 `0xD15101C`(bit7) 与 `[+0x14]`=`0xD151030`(bit2)，键值满足写入 marker `SDDA@0x0821FF00` 并置 mode=2，再 `blr 0x08014B64(2)` / `blr 0x0800E190(2)`（BOOT-0143）。
- 这条调 ROM E190 在真机必挂：E190 硬编码 ROM 别名地址（见 9.1 / BOOT-0141），在 loader1 物理窗口读 SD 得到全 1，在 `0x08005F00` 的 `CLKCON bit26` 无超时死等，永远走不到恢复 mode=7 的返回路径（BOOT-0144；`analysis/468 §3.2/§7.2-7.3`）。

### 9.3 U-Boot `0x0379`

- `bootcmd`（1364B，`0x35058`）先写诊断头 `OH79` → GPIO → CCU `0xd1520a0/000` → 两控制器胶水层 `0x19820xxx/0x19824xxx` → `mmc list`，全部在 `mmc dev`/`fatload` 之前；挂死发生在预置段，换卡/插 `KERNEL.BIN` 无效（BOOT-0145）。
- CCU 位解码：`0xc0c→0x808` 只停/开 `sd4clk0/sd4clk1`（bit2/10+伴随 3/11）；`hclk_uhs10/11` 原本 0，CPU3/APB/AXI/DMAC 门控在 `0xd1520d0/d4` 未被写；不是“停 CPU 时钟”错误（BOOT-0146）。
- 挂死候选锁定在手写胶水层写（`+0x200=0` 复位断言 / `+0x1e0` 整字覆盖）或随后 `mmc list` 重探；具体单条未隔离（◇，真机无读回）（BOOT-0147）。
- U-Boot 自身初始化 `serial7=0xE700070`（1.8V，115200），会先打印横幅/`Model`/bootcmd 输出；`CONFIG_BOOTDELAY=-2` 下 `autoboot_command` 跳过 `tstc()`，UART 不能进 CLI（BOOT-0148/0149）。

### 9.4 RTOS / `compress_pr`

- 本地 DFS 栈**活着**：`TSK4273–4276`=`dfs_task` `0x5088c0`（MBX046–049 + MPF077–080），跑在 RTOS CPU0–2 不依赖 Linux；只支持 4 个文件 IO opcode（`0x1001` mount / `0x1002` open-create / `0x1003` rd-wr / `0x1004` wr-close），**无执行/无 NAND 写 opcode**（BOOT-0150）。
- 唯一消息构造者 `dfs_send 0x505860` 只有 4 个 BL 调用点、全在 `dfs_api_ex.c` 内（`0x100208/0x102744/0x10297c/0x1036bc`）；`0xa8c` 其余 6 个调用者目标 id 为 2/5/6/调用方传值，无一指向 MBX046–049（BOOT-0151）。
- 本地 NAND 驱动活着：read `0x7e5170` / write `0x7e4e90` / erase `0x7e53e0`（范围 `<=0xf980000`）；写/擦被 `eepapi.c`、`pq_nand_3dlut.c`、`AddrKizu_Hosei.c`、`avs_avc_api.c`、`sub_micon_ctrl_add.c`、`dfs_common.c` 等内部业务调用，无 boot task 自动调用、无外部触发写 U-Boot 路径（BOOT-0152/0153）。
- 更新链（`0x988710→0x5032D0→0x4FE920→0x132A50` ICC `0x12000`）全部等 Linux `dfs`，无本地 SD fallback；`DJlgn_updupdate_nand.c` 字符串无代码引用（BOOT-0154）。
- Boot task `0x73E110` 正常启动不等 Linux；仅盲刷分支 `0x73F0AC` 调 `0x988710`，先 `0x7CA400(0x7FFFFFFF,-1)` 永久等 RTOS 对象、再卡在 ICC 等 Linux（无超时/无回退/无看门狗），条件 `0x747410 && 0x771CE0`（BOOT-0155/0156）。
- 开机固定文件名只有盲刷 `a:\%s.upd`（依赖 ICC）与工厂诊断 `A:\DCIM\HORI.TXT` 等 5 个（工厂状态机写状态，`0x73E110` 不调用、不读作配置/脚本执行）（BOOT-0157）。

### 9.5 结论

纯软件层（BootROM 分发 / `s3` cave / `0379` U-Boot / RTOS 本地 SD 与 NAND / 盲刷链）**没有可在零售 mode 7 下自触发恢复或刷写的入口**；本地 NAND 写能力存在但仅封闭在 EEP/LUT/校准等内部业务；仍未闭环的真实希望集中在硬件侧：30-pin 上电实测（`A10` 有 1.8V 脉冲、`A10–A14/B5–B10` 270kΩ 簇是否 JTAG/UART）、`BOOT_STRAP` 扫描、UART7/JTAG 测试点、BGA67 编程器兜底。
