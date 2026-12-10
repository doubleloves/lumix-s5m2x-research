# 11c — Sony A7M4 `CH89101_AF1.bin` 容器与 AF 目录条目拆解

> 证据等级：**◆** = 本次逐字节复算可重复；**◇** = 由 ◆ 数据推断、未独立验证；**○** = 假说/语义未定。
> 输入只读，未改任何固件；本文不含密钥/序列号/公网 IP。
> 复算脚本：`drafts/sony_af1/af1_extract.py`（生成 `data/sony_af1_header.csv`、`data/sony_af1_modules.csv`、`data/sony_af1_summary.json`）；
> 探针：`probe1.py`…`probe10.py`（同一目录，日志 `*.log`）。

---

## 0. TL;DR 与三条必须先纠正的前提

| # | 交接前提 | 实测 | 依据 |
|---|---|---|---|
| 1 | "AF1.bin = 自动对焦(AF)模块容器" | **AF1 是地区/语言组后缀**，不是 AutoFocus。同目录 15 个后缀 `AF1/E38/J1/KR2/KRY/UC2/CN1/CN2/IN5/INY/AP2/APY/CEC/JE3/ALLLANG` 共享同一模板，彼此只差 37–131 B | ◆ §6 |
| 2 | "名字表 348 条" | **112 条 × 32 B**（0x65CEC–0x66AEC）。块长字段 0x12C0=4800=**150 槽容量**，只用了 112 槽 | ◆ §2.4 |
| 3 | "AF 相关 8 条含 `sa_face_enc32.bin`" | 该名字**不存在**；实际是 `sa_fec_enc32.bin`（idx 53，FEC 前向纠错，与 face 无关）。真正存在的是 6 个 AF 相关名 + `LensAberrationData.bin` | ◆ §2.5 |

**一句话结论**：本文件是 LS（语言/地区）**配置与目录 bank**，不是可执行容器，也不是 AF 参数库。
它把 112 个 DSP 子应用（`sa_*.bin`）的**名字**和 8 条**搜索路径**列出来，供加载器按名查找；
**模块本体与 AF 参数都不在这个文件里**（§3、§4、§5 给出三条独立反证）。

---

## 1. 文件身份与上下文

| 项 | 值 | 等级 |
|---|---|---|
| 路径 | `analysis/462-data/00-base/tar_members/0110_backup__SYSIPSX-DSLR__LS__CH89101_AF1.bin` | ◆ |
| 大小 | 2,369,436 B (0x24279C) | ◆ |
| sha256 | `c9b8ba6af44491ef15df52d744af9766f79e5173d16f5188dab1e7008ecb4d67` | ◆ |
| 全局熵 | **2.563 bits/B**（4 KiB 块均值 1.317，最大 6.485；只有 3 块 >6.0） | ◆ |
| 版本串 @0x40 | `30181_18.2026041801` | ◆ |
| 容器名 @0xC0 | `CH89101_AF1`（0xC9 起 `AF1`） | ◆ |
| 构建时间 @0x38 | block1 2026-04-18 02:28:38；block2 2026-04-18 03:03:04 | ◆ |
| 同区兄弟 | `LS/`+`LS_GLEE/` 共 **32 个**同尺寸文件（CH89100×6、CH89101×10、CX89100×6、CX89101×10） | ◆ |
| 区索引 | `0110_backup__MainDest.txt` = `SYSIPSX-DSLR/nLS/nCH89100_UC2.bin` | ◆ |

> `MainDest.txt` 只点了 1 个"主文件"，而备份区实际放着 32 个变体 ⇒ 这是**按地区批量出包**的备份区，
> 每个地区一份，机器按目的地取其一（◇ 取哪份由机型/目的地决定，未在本文件内找到选择器）。

---

## 2. 容器结构

### 2.1 两个 BK4 卷（不是"两个子块"）

```
0x000000 ┌ BK4 卷1  span 0x0F3000 (995,328 B) ──────────────┐
         │ 头 0x40 + 版本串@0x40 + 容器名@0xC0               │
         │ ... 名字目录@0x65CEC / 路径表@0x66FB0 / 属性表@0x671B0 ...
0x0F2F64 └ 卷1 内容结束（+0x9C 对齐填充）                      ┘
0x0F3000 ┌ BK4 卷2  span 0x14F79C (1,374,108 B) = 到 EOF ───┐
         │ 同一套头/版本串/容器名，构建时间晚 35 分钟          │
0x24279C └ EOF ────────────────────────────────────────────┘
```
等级：◆（两个完整魔数 `00000004 AAAAAAAA 00000000 "BK4\0"` 出现在 0x0 与 0xF3000，各 16 B 全等）

### 2.2 卷头字段（两卷同构，字段偏移一致）

| 偏移 | 长度 | 卷1 值 | 卷2 值 | 含义 | 等级 |
|---|---|---|---|---|---|
| 0x00 | 4 | `00000004` | 同 | 卷魔数 | ◆ |
| 0x04 | 4 | `AAAAAAAA` | 同 | 定界/填充标记 | ◆ |
| 0x08 | 4 | 0 | 同 | 保留 | ◆ |
| 0x0C | 4 | `"BK4\0"` | 同 | 容器类型 | ◆ |
| 0x10 | 4 | 0x333 | 0x333 | 常量（32 变体全等），疑格式版本 | ○ |
| 0x14 | 4 | 36,894 (0x901E) | 31,161 (0x79B9) | 卷内常量；疑条目/计数 | ○ |
| 0x18 | 4 | 0x37500 (226,560) | 0x2EEA0 (192,160) | **段1 尺寸** | ◆ |
| 0x1C | 4 | 0xBB8E4 (768,228) | 0x1208FC (1,181,948) | **段2 尺寸** | ◆ |
| 0x20 | 4 | 0x0196A0C6 | 0x094745E9 | **内容相关校验**（32 变体 32 个不同值；CRC32/和校验均不匹配） | ◆/○ |
| 0x24 | 4 | 0x30 | 0x30 | 头长 48 | ◆ |
| 0x28 | 0x10 | 0 | 0 | 保留 | ◆ |
| 0x38 | 2 | 0x07EA=2026 | 同 | 构建年 u16 LE | ◆ |
| 0x3A | 1 | 4 | 4 | 月 | ◆ |
| 0x3B | 1 | 0x12=18 | 0x12 | 日 | ◆ |
| 0x3C | 1 | 2 | 3 | 时 | ◆ |
| 0x3D | 1 | 0x1C=28 | 3 | 分 | ◆ |
| 0x3E | 1 | 0x26=38 | 4 | 秒 | ◆ |
| 0x40 | 0x20 | `30181_18.2026041801` | 同 | 版本串 | ◆ |
| 0xC0 | 0x20 | `CH89101_AF1` | 同 | 容器名 = 型号族 + `_` + 地区码 | ◆ |

**段尺寸的关键验证（◆）**：`0x18 + 0x1C` 恰等于卷跨度
- 卷2：192,160 + 1,181,948 = 1,374,108 = 0x14F79C = 卷2 实际长度，**精确相等**；
- 卷1：226,560 + 768,228 = 994,788 = 0xF2F64，卷跨度 0xF3000，差 0x9C 正好补到 4 KiB 边界。
- 卷2 在 `0xF3000+0x2EEA0 = 0x121EA0` 处确实出现内容切换（全 0 → 全 0xFF 填充），与"段2 起点 = base+0x18"一致 ◇。

### 2.3 名字块尺寸字段（◆）

`0x65CEA` 处 u16 LE = **0x12C0 = 4800 = 150 × 32**，而 0x65CEC 起实际用了 112 条（0xE00），
其后 0x66AEC–0x66FAC 共 1216 B 空闲（全零，仅末字节 0x02 属于下一张表）。
⇒ 名字表是**定容 150 槽 / 已用 112 槽**的 32 B 定长字符串表。

### 2.4 名字目录（112 条）

| 项 | 值 | 等级 |
|---|---|---|
| 起止 | 0x65CEC – 0x66AEC（不含端点） | ◆ |
| 条数/步长 | 112 × 32 B | ◆ |
| 结构 | `char name[32]`，ASCII + NUL 填充 | ◆ |
| sha256 | `c56d2d92535306ad7308c9d360446acfed649746734f58fc80d75eb0575793e1` | ◆ |
| 跨变体 | 32 个变体**逐字节相同** | ◆ |
| 对齐 | 条目起点 ≡ 0xC (mod 0x20) | ◆ |

内容覆盖 SoC 的全部 DSP 子应用：音频编解码（`sa_aaclcenc/dec`、`sa_ac3dec`、`sa_zma_lpcmdec`…）、
图像管线（`sa_camdsp_bayer`、`sa_jpeg_enc/dec`、`sa_bfnr`、`sa_kknr`、`sa_lfnr_*`、`sa_spica_*`…）、
识别/对焦类（见 2.5）、以及数据文件（`LensAberrationData.bin`、`dcv_psf_table.bin`、`startsound.bin`、`logo.bin` 等）。

### 2.5 AF 相关的 6 条 + 1 条数据（◆）

| idx | 名字条目偏移 | 名字 | 说明（仅名字证据） |
|---|---|---|---|
| 10 | 0x65E2C | `sa_linear_phase.bin` | 前后邻居是 `sa_zoom_nr.bin` / `sa_pro_lpcmenc.bin` ⇒ 目录**不按 AF 聚类** |
| 32 | 0x660EC | `sa_dm_af_dirdet.bin` | `dm`=? `af` `dirdet` |
| 35 | 0x6614C | `sa_bayes_tracker_edge.bin` | 贝叶斯跟踪（edge 变体） |
| 53 | 0x6638C | `sa_fec_enc32.bin` | **不是** `sa_face_enc32.bin`；FEC 编码器 |
| 60 | 0x6646C | `sa_bayes_tracker.bin` | 贝叶斯跟踪 |
| 72 | 0x665EC | `sa_target_area_tracker.bin` | 目标区域跟踪 |
| 85 | 0x6678C | `LensAberrationData.bin` | 镜头像差**数据**文件（非代码） |

（`sa_dm_af_movie.bin` 在 idx 52 / 0x6636C，同属 `dm_af_*` 家族。）

### 2.6 名字目录后的两张表

**(a) 路径表 @0x66FB0，8 条 × 64 B**（每条第 32 B 起全零）◆

| idx | 偏移 | 路径 |
|---|---|---|
| 0 | 0x66FB0 | `/usr/sabin/` |
| 1 | 0x66FF0 | `/system/sabin/` |
| 2 | 0x67030 | `/system/lensbin_lensproperty/` |
| 3 | 0x67070 | `/usr/` |
| 4 | 0x670B0 | `/usr/share/startbinary/` |
| 5 | 0x670F0 | `/usr/share/dspbin-mag/` |
| 6 | 0x67130 | `/setting/` |
| 7 | 0x67170 | `/usr/sabin/`（重复） |

`0x66FAE` 处 u16 = **0x0200 = 512 = 8×64**，即本表字节数，与名字块同一"表前放长度"惯例 ◆。
sha256(0x66FB0–0x671B0) = `5dc46f11726fea0abadfb5579a132cc2a322ca7586678f85db7d52604361d1b3`。
⇒ **`sa_*.bin` 的本体在这些目录里（rootfs/系统分区），不在本文件** ◇（强）。

**(b) 属性记录表 @0x671B0，8 B/条**（`u16 id_lo, u16 value, u16 index, u16 id_hi`）◆/○

实测前 12 条（class/id_hi=0x93）：`0x0000: val=0x04B0(=1200)`、`0x00D0: 2`、`0x00D1: 2`、`0x00D2: 2`、
`0x00D6: 2`…`0x00DE: 5`…，index 连续递增；随后 id_hi 切换为 0x03（`0x0700`,`0x0701`…）、0x69、0xFFFF 等。
0x67448 起 id_hi 由 0x93 变 0x03，故 0x93 组实际只连排 **82 条**，与首条 value=1200 **不对应** ⇒
0x04B0 更像"属性 ID 上限/基数"而非本表条数 ○。

### 2.7 文件内还有别的清单（非本任务重点，仅登记）

- `0x66FB0` 路径表（上）
- `0x6CBF8`–`0x6D108`：10 条 Windows 风格启动文件 `\av-cam.bin`、`\vmlinux.bin`、`\initrd.img`、`\cxd90057.dtb`、`\btfw32a.tlv`…
- `0x156518`–`0x156AB8`：9 条 `\sabin\idt_cam.bin`、`\bonobo.bin`、`\DmmCfg.bin`、`\OldAmtCL.bin`、`\SysSound.bin`、`\cpapp-b.bin`、`\defdet.bin`、`\psd.bin`、`\lensfile.bin`
- `0x677D0`：Sony 注册 URL + `PRODUCTCODE_SERIALNUMBER=` 字段名（**只有字段名，无值**）
- `0x96550`：`/usr/share/grm/fbCondList.bin`、`fbScreenMode.bin`
- `0x6559C`：`192.168.20.1`（内网，设备自用）

---

## 3. 模块内容判定：4 个 AF 模块是"代码"还是"数据"？

**判定：既不是代码，也不是"本文件内的数据块"——它们只是 32 B 的目录名字符串。**（◆）

三条独立反证：

1. **没有 offset/size 目录**（◆）
   全文件扫描"≥40 个严格递增且 < 文件大小的连续 u32"：**0 处命中**（`af1_extract.py: ascending_offset_table_candidates=0`）。
   也没有任何"名字 → 偏移/长度"的并列表：名字块后紧接的是 8×64 B 路径表和 8 B 属性记录，
   属性记录里 `index` 是 0,1,2… 的序号而非文件偏移。
2. **名字块在 32 个变体里逐字节相同**（◆）
   若名字后跟着 payload，各变体至少会在 payload 上有差异；实际 32 份（含 CX 与各目的地）该块 sha256 全等，
   差异全部落在别处（§6）。
3. **相邻名字之间没有任何二进制块**（◆）
   名字条目步长恰为 32 B，第 k+1 条紧接第 k 条；名字块 4800 B 里除 112 条名字外仅 1216 B 全零。

各模块的"局部熵"（32 B 记录本身）3.0–3.7 bits/B，只是 ASCII 串的正常值，不代表内容熵：

| 模块 | 名字条目偏移 | 32 B 记录熵 | 类型 | arch |
|---|---|---|---|---|
| `sa_linear_phase.bin` | 0x65E2C | 3.04 | 目录名（无 payload） | — |
| `sa_dm_af_dirdet.bin` | 0x660EC | 3.07 | 目录名 | — |
| `sa_bayes_tracker_edge.bin` | 0x6614C | 3.65 | 目录名 | — |
| `sa_bayes_tracker.bin` | 0x6646C | 3.19 | 目录名 | — |
| `sa_target_area_tracker.bin` | 0x665EC | 3.46 | 目录名 | — |
| `sa_dm_af_movie.bin` | 0x6636C | — | 目录名 | — |

（`data/sony_af1_modules.csv` 给出 112 条全表。）

---

## 4. 架构识别：本文件不含任何指令流

即便"没有目录"也可能有裸代码，所以另做了三重代码指纹 + capstone 抽样。

### 4.1 指令指纹 census（全文件，◆）

| 指纹 | 命中数 | 参照：2.37 MB 真实 ARM 代码应有 |
|---|---|---|
| ARM `bx lr` (`1e ff 2f e1`) | **0** | 数千 |
| ARM `push {…,lr}` (`E92D`) | **0** | 数千 |
| ARM `mov r0,r0` (`00 00 a0 e1`) | **0** | 若干（对齐填充） |
| Thumb `bx lr` (`70 47`) | **0** | 数千 |
| ARM64 `ret` (`c0 03 5f d6`) | **0** | 数千 |
| ARM64 `stp x29,x30` (`fd 7b bf a9`) | **0** | 数千 |
| ARM64 `nop` (`1f 20 03 d5`) | **0** | 若干 |
| ARM64 `stp` 扫描（`A93F/A97F`） | **0** | — |

### 4.2 capstone 抽样（最"像代码"的 4 个区段，各 128 B）

| 偏移 | ARM32 | Thumb | ARM64 | 实际内容 |
|---|---|---|---|---|
| 0x15B000 | 16 条全是 `cdplo p0,#0,c0,c0,c0,#0`（重复模式） | `movs r0,r0 / subs r6,#0` 循环 | 0 条 | float32 常量 **0.125** 重复 |
| 0x15C000 | 32 条 `svclo #0` | `movs r0,r0 / subs r7,#0` | 0 条 | float32 常量 **0.5** 重复 |
| 0x134000 | 32 条 `andeq r0,r0,r0`（= 全 0 字） | `movs r0,r0` | 32 条 `udf #0` | 全零页 |
| 0x02D000 | 伪随机（`smlatbeq`、`ldcge`…无函数结构） | 伪随机 | 0 条 | 参数表 |

**线性反汇编 200 条**（要求项）：0x15B000 起 ARM 模式**只解出 16 条就遇非法编码**，且 5 种助记符里 12 条是 `cdplo`；Thumb 模式解 61 条、仅 22 种助记符，`subs/movs` 循环占 31 条；ARM64 **0 条**（首字节即非法）。三者都不是指令流。\n\n**结论**：ARM32 / Thumb / ARM64 **均无**；"最密"区段其实是 `0000003E`/`0000003F` 这类周期性 float32 常量表。
CEVA 也无法确认（无 CEVA 特征、无 DSP 代码段）；本文件不存在"入口/向量/调用约定"可谈。◆

### 4.3 那"代码"在哪？

- 加载路径表（§2.6）指向 `/usr/sabin/`、`/system/sabin/`、`/usr/share/dspbin-mag/` ⇒ **`sa_*.bin` 在 rootfs/系统分区**◇；
- 本文件只提供"名字 + 搜索路径 + 属性值 + 各种参数表"，是**加载器的输入清单**，不是被加载物 ◆。

---

## 5. 可提取性：不能切出独立模块

**结论：无法从本文件切出 `sa_*.bin` 或任何 AF 模块**（◆）。可切出的只是**有明确边界的结构块**：

| 逻辑块 | 偏移 | 大小 | sha256 | 说明 |
|---|---|---|---|---|
| 整文件 | 0x0 | 2,369,436 | `c9b8ba6a…8ecb4d67` | — |
| BK4 卷1 | 0x0 | 995,328 | `14ed13d1…cd6ab94a` | 到 0xF3000 |
| BK4 卷2 | 0xF3000 | 1,374,108 | `ce0ec9ab…ba064cac` | 到 EOF |
| 名字目录 | 0x65CEC | 3,584 | `c56d2d92…575793e1` | 112×32 |
| 路径表 | 0x66FB0 | 512 | `5dc46f11…4361d1b3` | 8×64 |
| 属性表 | 0x671B0 | ≥1,208 | — | 8 B/条，至少 151 条可解析 |
| 浮点参数区 | 0x15A000 | 0x4200 | — | float32（0.0/1.0/0.5/0.125/1/3…），CH/CX 差异集中区 |

### 5.1 extractor（已实现，只读）

`drafts/sony_af1/af1_extract.py`：

```python
# 伪代码
a = open(bin, "rb").read()
blocks = [parse_block(a, off) for off in find_all(a, MAGIC_16B)]     # 两卷
for b in blocks:                                                     # 每卷
    assert b.f18 + b.f1c ≈ b.span                                   # 段尺寸自检
    b.sha256 = sha256(a[b.base : b.base+b.span])
names  = [ read_fixed32(a, 0x65CEC + 32*k) for k in range(112) ]     # 112 条目录名
paths  = [ read_fixed64(a, 0x66FB0 + 64*k) for k in range(8) ]       # 8 条搜索路径
props  = parse_records(a, 0x671B0, stride=8, fmt="<4H")              # 属性表
assert count_ascending_offset_tables(a) == 0                         # payload 反证
assert code_fingerprints(a) == all_zero                              # 代码反证
write_csv("sony_af1_header.csv", blocks+header_fields)
write_csv("sony_af1_modules.csv", names)                             # payload_present=no
```

运行：`.venv/Scripts/python.exe af1_extract.py`
输出：`data/sony_af1_header.csv`（41 行）、`data/sony_af1_modules.csv`（114 行：112 目录名 + 2 卷）、
`data/sony_af1_summary.json`（结构/哈希/指纹/差异的机器可读版）。

若将来拿到真正含 payload 的容器，切法应为：`payload = a[base+off : base+off+size]`，用 `0x18/0x1C` 定位两段，
再在段内按 `(偏移,长度)` 目录切分；**本文件缺的正是那张目录**，故不可切。

---

## 6. 与 `CX89101_AF1.bin` 的差异（同尺寸对照）

| 项 | CH89101_AF1 | CX89101_AF1 | 等级 |
|---|---|---|---|
| 大小 | 2,369,436 | 2,369,436 | ◆ |
| sha256 | `c9b8ba6a…` | `6b0fab24f5e5e3f74561baf99911d3ad5b9620302799f90d313667a21b2e97d2` | ◆ |
| 差异字节 | **9,228 B / 1,405 段**，首 0x20，末 0x15EA0B | | ◆ |
| 名字表/路径表 | **逐字节相同** | 同 | ◆ |
| 容器名 | `CH89101_AF1` | `CX89101_AF1`（仅 0xC1 一个字节 H→X，0xF30C1 同） | ◆ |
| 卷头 0x20 校验 | 0x0196A0C6 | 0x0B…（每变体不同） | ◆ |
| 构建秒 0x3E | 0x26 | 不同 | ◆ |

差异的**页分布**（4 KiB 页，仅列 >10 B）：

```
0x15B000 2452 │ 0x15C000 2439 │ 0x15D000 2400 │ 0x15A000 959 │ 0x152000 438
0x133000  137 │ 0x15E000  118 │ 0x153000   79 │ 0x14C000  74 │ 0x03A000  64
0x154000   32 │ 0x097000   13
```

即 **9,228 B 里约 7.4 KB 集中在 0x15A000–0x15E200** —— 正是那两段 float32 常量表
（0x15B000 全 `0.125`、0x15C000 全 `0.5`，其间 4 B 元素 2355/4224 不同）。其余为零星参数：
- `0x3A000`：值 3→6、4→7（64 B，小参数表）
- `0x14C000`：u16 阶梯表（0,16,32,…,2640）中 74 B 不同
- `0x133000`、`0x152000`–`0x155000`：含 `0xF1xxxxxx` 形式地址的记录表，少量不同

**结论（◆）**：CH 与 CX 是**同一模板的两个型号族变体**；差异 = 型号名字节 + 卷校验 + 少量参数/常量表，
**没有逻辑/代码差异，也没有目录结构差异**。同族内 15 个目的地后缀（AF1/E38/J1/…/ALLLANG）之间只差 **37–131 B**
（名字末 3 字符 `AF1`↔`INY`↔`ALLLANG`、0x20 校验、0x3E 构建秒、几处 1–2 B 开关）。
`AF1` 与 `INY` 的差异样本：`0x0000C8` `41 46 31`→`49 4E 59`，`0x0F30C8` 同，另加 0x65CE6 两字节与 0x730A5/0x730A7 等。

---

## 7. 对 AF 逻辑的启示（只写证据支持的）

1. **AF 是独立 DSP 子应用，不是 ARM app 里的函数**（◇，强）：6 个 `sa_*af*/tracker/phase` 名字与其它
   DSP 内核并列在同一目录，加载器按 `/usr/sabin/` → `/system/sabin/` 搜索；AF 逻辑的**二进制本体不在 LS bank 内**。
2. **至少有两套跟踪器 + 一个 edge 变体**（◆ 名字层面）：`sa_bayes_tracker.bin` 与 `sa_bayes_tracker_edge.bin` 并存
   ⇒ 存在"带边缘/结构信息"的跟踪变体；另有 `sa_target_area_tracker.bin` 负责目标区域。
   佐证"贝叶斯"是跟踪器的实现族名（同一前缀出现两次），但**不能**由此推出任何公式。
3. **`dm_af_*` 是一个子家族**（◆ 名字层面）：`sa_dm_af_dirdet.bin`、`sa_dm_af_movie.bin`
   ⇒ 方向检测与视频 AF 是**分开的两个内核**，不是同一份代码的两个分支。
4. **`linear_phase` 与 AF 的关系存疑**（○）：它在目录里紧邻 `sa_zoom_nr.bin`（变焦降噪）与音频编码器，
   不在 AF 名字簇中；"phase"更可能指图像相位（分辨率/MTF 相关核），把它当"相位检测 AF 的线性模型"缺证据。
5. **镜头像差数据独立于 AF**（◆）：`LensAberrationData.bin` 与路径 `/system/lensbin_lensproperty/`
   说明镜头属性/像差是单独的数据通道，与 AF 参数不同源。
6. **本文件里没有 AF 参数可读**（◆）：全文 `focus/FOCUS/pdaf/PDAF/defocus/face` 命中 **0**；
   `AF` 仅 4 处（0xC8、0xF30C8 的容器名，0x241852/0x241898 的二进制巧合）；
   `tracker/bayes/phase` 命中全部落在名字表条目内。属性表 ID（0x0093D0…）无 AF 语义可归因。

---

## 8. 未决（◇/○，按价值排序）

| # | 未决 | 现状 | 下一步 |
|---|---|---|---|
| 1 | 卷头 0x14（36894/31161）与 0x10（0x333）语义 | 32 变体恒定，无对照 | 找同族其它 BK4 容器（partinf.conf 等）比对 |
| 2 | 0x20 校验算法 | CRC32/字节和/u32 和均不匹配 | 试 Sony 常见 16-bit 累加/CRC16/模 0xFFFF 变体；用 32 个变体做差分方程 |
| 3 | 0x15A000–0x15E200 float32 表归属 | 值域 0/1/0.5/0.125/1/3，CH↔CX 大改 | 需 rootfs 侧同名 sa_* 的符号/调用点交叉，禁止凭空归因 |
| 4 | 0x152000–0x155000 的 `0xF1xxxxxx` 记录表 | 形如 (addr,1,2) 12 B 记录 | 对照 DSP 内存映射文档/其它容器 |
| 5 | 块2 的用途 | 同头同版本、段长自洽、内容为属性/参数 | 解 0x121EA0 起的 0xFF 填充区边界与后段表 |
| 6 | 15 个后缀 ↔ 具体国家/语言 | 仅按命名惯例（E38/J1/KR2/UC2/CN1/CN2/IN5/AP2/CEC/AF1/ALLLANG） | 需 Sony 目的地码表或菜单语言表佐证，本文不武断 |
| 7 | `sa_*.bin` 本体位置 | 路径表指向 rootfs，但 462 数据集未在本次时间盒内检索 | 在 rootfs/系统分区按 `sa_linear_phase.bin` 文件名或 ELF/头部特征搜 |

---

## 9. 复算清单

```
drafts/sony_af1/
  probe1.py  probe1.log    头部/名字表/熵/零区/初版差异
  probe2.py                名字表边界（发现 0x65CEC）
  probe3.py                名字断裂点、sa_ 对齐、BK4 出现点
  probe4.py  probe4.log    段地图、4 KiB 熵、ASCII 串聚类
  probe5.py                33→32 文件两两差异 + 名字表一致性
  probe6.py                32 变体差异矩阵（CH 37–131 B / CX ~9.2 KB）
  probe7.py  probe7.log    头部字段跨 32 变体、CH-CX 差异明细、校验和假设
  probe8.py  probe8.log    魔数位置、名字/路径/属性表、指令指纹、capstone 抽样、AF 关键字
  probe9.py  probe9.log    尾部、升序表检测（0 命中）、0x15B000 周期、块2 结构
  probe10.py probe10.log   0x15A000 浮点表 CH/CX、块2 无 sa_、熵统计
  af1_extract.py           正式 extractor（生成 data/*.csv、*.json）
```

**未改动任何固件/相机文件；只在 `analysis\AI识别全景\` 下写入。**

