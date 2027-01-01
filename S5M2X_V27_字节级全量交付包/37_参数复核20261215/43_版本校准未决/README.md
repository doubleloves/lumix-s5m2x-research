# 43 · 版本校准未决项深挖（VDSEM 3 / EEPR 2 / EEB 1 / EET 1 + VDC-0288）

> 对象：`全量逐项复核.csv` 中前缀 `VDSEM(3)/EEPR(2)/EEB(1)/EET(1)` 且总体结论“未决”的 **7 条**；`全量版本复核.csv` 中总体结论“未决”的 **VDC-0288**。
> 性质：**本地离线只读静态复核**。未改原件、未联网、未连接设备或模拟器，未展开安全/解密/验签操作。代码地址均为镜像文件偏移（或由既有基址换算的 VA），不表示运行验证。
> 结果：8 条中 **差异 1（VDC-0288）、限定 1（EEB-0015）、未决 6**。

## 1. 结论表

| RID | 结果 | 一句话结论 |
|---|---|---|
| EEB-0015 | **限定** | 12×658 B 记录实际起于 `0x14EF2`（非 `0x14DBE`）；RTOS `0x1372D8` 的 12 条绝对指针依次指向它们（步长 658 B），`0x14DBE–0x14EF2` 为 308 B 前置块、`0x16DCA–0x16E20` 为 86 B 尾块；分档轴/字段名与 RTOS 代码使用点未证。 |
| EEPR-0085 | 未决 | 13 版 `xtk` 模板全零；X 区 3 份 64 KiB 导出逐字节相同（4,783 非零、0x40 基本周期），但与 F/A/U/ow 任一半区匹配≤9 个非零字节，无法定位对应模板前半/后半或 A/B 槽，另 64 KiB 未知。 |
| EEPR-0086 | 未决 | A/B 模板、act/exp 均逐字节相同；V27 全组件 `eep_ow_a` 基址字面量 1,984 处、`eep_ow_b` 仅 3 处（postboot5 2、app 1），静态仍偏向 A，但物理槽激活选择未证。 |
| EET-0066 | 未决 | R6（`0x1E400–0x20000`）13 版冻结；V27 全组件 8 B 对齐 qword 扫描无指针落入 R6，app/RTOS 等消费者仍未定位。 |
| VDSEM-0101 | 未决 | 汇总项；0102/0104/0105/0106 的静态子项已补（含 V20–V23 与 V24–V27 的 `0x5C26/5C40/5C7E/5DB8` 取值），运行期效果与其余子项仍未证。 |
| VDSEM-0103 | 未决 | V2.3→V2.4 eep_fix 差 264 B/221 段与关键新值已复算；全组件无绝对指针指向这些字段，物理含义/消费者仍未证。 |
| VDSEM-0107 | 未决 | V2.4→V2.5 app +16,640 B、V2.5→V2.6 −61,056 B；对齐相同 64.55%/74.95%，代码区 0–18 MiB 相同 40.77%/59.94%、数据区 100%；官方修复未映射到函数。 |
| VDC-0288 | **差异** | 24 B 记录是 arm64 Linux 内核 `.rela.dyn` 的 `Elf64_Rela` 重定位项：`{r_offset; r_info; r_addend}`，`0x403=R_AARCH64_RELATIVE`；由 `__relocate_kernel` 启动期消费。实际起于 `0xAE9D98`、52,579 条有效项（另 8,024 条零槽），非原登记 `0xAE9E10`/约 658 条。 |

## 2. 主要发现

### 2.1 VDC-0288：kernel 24 B 记录 = `.rela.dyn`（用途与字段语义闭合）

**结构更正**

- 有效记录起于 **`0xAE9D98`**（即 `__per_cpu_end`；镜像偏移，VA `0xffffff8008b69d98`），止于 `0xC1DEE0`，共 **52,579 条**；每条是 `Elf64_Rela`：
  - `+0x00 r_offset`：待写 8 B 字面量的地址（VA）；
  - `+0x08 r_info`：恒 `0x403`——低 32 位 `R_AARCH64_RELATIVE`（1027），高 32 位符号索引 0，**不是普通常量**；
  - `+0x10 r_addend`：写入值（VA）。
- 原登记偏移 `0xAE9E10` 不是表首：`0xAE9D98 + 5×24 = 0xAE9E10`，是第 6 条记录（`r_offset=regoffset_table`、`r_addend` 指向 `"x0"` 串）。原“约 658 条”为截断计数。
- 表区全貌：`0xAE9D98–0xC1DEE0` 52,579 条 `r_info=0x403` 有效项 → `0xC1DEE0–0xC4CF20` 8,024 条全零 24 B 槽（`r_info=0`，循环跳过）→ `0xC4CF20–0xC50000` 0x30E0 对齐填充 → `_data`/`_sdata`/`__init_end` = `0xC50000`。
- 内核中对应链接器边界：`__per_cpu_end=0xAE9D98`、`_data=0xC50000`；`__relocate_kernel` 代码内字面量 `__rela_offset=0xB69D98`（= `0xAE9D98+0x80000`，相对 `KIMAGE_VADDR`）、`__rela_size=0x163188`（60,603 槽）；`__rela_offset+__rela_size` 正好=`0xC4CF20`。

**消费者代码（V27 `__relocate_kernel` @ `0x6EA2B4`，V21–V27 同址同字节）**

```asm
6ea2b4  ldr  w9,  #__rela_offset        ; 0xB69D98
6ea2b8  ldr  w10, #__rela_size          ; 0x163188
...
6ea2cc  add  x9, x9, x11                ; x11 = KIMAGE_VADDR + x23
6ea2d0  add  x10, x9, x10
6ea2d4  cmp  x9, x10
6ea2d8  b.hs 6ea2f8
6ea2dc  ldp  x11, x12, [x9], #0x18      ; r_offset, r_info
6ea2e0  ldur x13, [x9, #-8]             ; r_addend
6ea2e4  cmp  w12, #0x403                ; R_AARCH64_RELATIVE
6ea2e8  b.ne 6ea2d4
6ea2ec  add  x13, x13, x23
6ea2f0  str  x13, [x11, x23]            ; 写回 r_offset
```

- 该段即 arm64 `head.S` 的 `__relocate_kernel` 逻辑；`x23` 为 KASLR 偏移；本内核 `CONFIG_RANDOMIZE_BASE=n`（`CONFIG_RELOCATABLE=y`），`x23=0`，等价于把 `r_addend` 写到 `r_offset`。
- 首记录验证：`r_offset=0x6EA000`（`kimage_vaddr`，原文件为 0）、`r_addend=0xffffff8008000000`（`KIMAGE_VADDR`）；第 2–5 条分别把 `__secondary_switched`、`__primary_switched`、`_cpu_resume`、`vectors` 写入对应字面量槽（如 `0x6EA318`、`0x6EA320`）；第 6–35 条为 `regoffset_table` 的 `x0..x29` 名串指针。
- 定位方式：表外**没有任何 qword 指向表 VA 区间**；`r_offset`/`r_addend` 也**没有一条落在表内**（更正 36 原述“首/次指针均可指向表内”）。表不依赖 ADRP 或表地址指针，而是由 `__rela_offset` 字面量定位。
- 版本：V21–V27 同址、同长、同 52,579 条有效项且 `r_info` 恒 `0x403`；V23 有 **702 条**与其余六版不同，其余六版逐条相同（V24–V26 kernel 完全相同）。
- 结论：表用途是 **`CONFIG_RELOCATABLE` 内核启动期重定位表（`.rela.dyn`）**，位于 `__init_begin` 之后、`_data` 之前的 init 区；`0x403` 为 ELF 重定位类型 `R_AARCH64_RELATIVE`。原登记“未决字段语义/用途”已由内核代码+链接结构闭合，登记偏移/条数/字段描述需更正。

### 2.2 EEB-0015：RTOS 指针表定位 12 条 658 B 记录

- V27 `work/unpacked/rtos/rtos.bin`（1,726,976 B；`05_program.bin` +0x200 的同一镜像）：
  - `0x1372D0`：`eep+0x14C60` 绝对指针；
  - `0x1372D8` 起 **12 个绝对指针**，依次为 `eep+0x14EF2、0x15184、0x15416、0x156A8、0x1593A、0x15BCC、0x15E5E、0x160F0、0x16382、0x16614、0x168A6、0x16B38`，步长 **0x292 = 658 B**。
- 该 12 指针表在 V21–V27 `05_program.bin` 中均存在（相对 RTOS 的偏移：V21 `0x2335F68`、V22 `0x2365FA8`、V23 `0x2350FA8`、V24–V26 `0x139EE8`、V27 `0x1372D8`），目标字段偏移逐版一致。
- 因此记录边界更正：
  - 12 条记录实际起于 **`0x14EF2`**（非 `0x14DBE`），末条止于 **`0x16DCA`**；
  - `0x14DBE–0x14EF2` 是 **308 B 前置块**（RTOS 另有 `eep+0x14C60` 指针指向其前方 0x14C60 处），`0x16DCA–0x16E20` 是 **86 B 尾块**，二者不在 12 条指针目标内；
  - `0x14EF2` 起记录内容为 u16 混合序列，第一条开头 `[0,1,2,4,6,12,1152,1600,3008,4672,…]`，各条 5 元组随条递增（如首条 `[6,12,1152,1600,3008]`，末条 `[299,624,1152,1792,3072]`）。
- 仍未证：分档物理轴（ISO/模式）、字段名，以及 RTOS 代码侧对该表的实际读取点（表在 RTOS 数据区，未找到直接 ADRP/绝对引用到表首的指令）。

### 2.3 其余未决项的补证与负结果

- **EEPR-0085**：13 版 `*_xtk.bin` 均 131,072 B 全零（SHA-256 前 16 `fa43239bcee7b97c`）；X 区导出 65,536 B 的三份副本 `work/eeprom_sd/S5M2XX.bin`、`work/eeprom/S5M2XX_xtk.bin`、`work/eeprom/eep_xtk_64k.bin` 逐字节相同（SHA-256 前 16 `ec194eabac943096`），4,783 非零字节，非零段以 0x40 为基本周期（`0x0–0x1c`、`0x40–0x5c`、`0x80–0x9c`、`0x100–0x11c`…，≥16 B 段 167 段）。将其与 F/A/U/ow 的 0–64 KiB、64–128 KiB 半区比较，同值非零字节最多 9，不能靠内容定位槽位；另 64 KiB 仍缺。
- **EEPR-0086**：13 版 `eep_ow_a/b` 逐字节相同（V11–V15 前 12 位 `3ba279f05cee`，V20–V27 `24455f01ae33`）；`eep_act_a/b`（仅 0x1FE/0x1FF 两非零字节）与 `eep_exp_a/b` 也逐字节相同。全 V27 组件扫描：`eep_ow_a` 基址 `0x10F810000` 共 **1,984** 处（app 1,891、postboot3 51、postboot5 23、postboot1 19）；`eep_ow_b` 基址 `0x10F830000` 仅 **3** 处（postboot5 2、app 1）；loader1/RTOS/kernel/05_program 0。静态引用仍偏向 A 槽，但无启动/运行期选择证据。
- **EET-0066**：R6 `0x1E400–0x20000` 13 版逐字节冻结；按统一 VA 基址 `0x10F870000` 对 V27 全组件（含 app/loader/RTOS/kernel/postboot）做 8 B 对齐 qword 扫描，无任何指针落入 R6；消费者仍未定位。
- **VDSEM-0101**：静态 eep 值 `0x5C26/0x5C40/0x5C7E/0x5DB8`：V20–V23=`0/800/800/0`，V24–V27=`800/1800/1800/100`；0102/0104/0105/0106 的静态证据见 36 目录。仍未决的是 0x5C28/0x18843 消费者、V2.5/V2.6 修复函数、V2.2 MP4-lite/3.8K 与 V2.7 4ch/DMS 的运行可用性、以及 0x5C26 的运行效果。
- **VDSEM-0103**：V2.3→V2.4 eep_fix 差 264 B/221 段：`0x0000–0xBFFF` 251 B、版本窗口 `[0x181E2,0x181F6)` 10 B、尾部 3 B（`0x1D044/45/48`）；关键值 `0x2B00` 起 8×i16 `(-1400,-1400,594,594,-1400,-1400,405,405)`、`0x5021–0x5197` 奇数偏移 184 处置 `0x80`（`0x50D9/DB/DD/DF` 仍为 0）、`0x4A9D 0x70→0x60`、`0x5007 0→1`、`0x6130–0x613A` 新增、`0xACF8 0→5`、`0xB5A2 0→1`、`0x1D044` u16 `1000→244`；相邻 `eep_adj` 仅 `0x18843` `FF→0F`。V27 全组件 8 B 指针扫描未见指向这些字段的绝对指针；app/RTOS 指令立即数扫描只有分支/常量噪声，无唯一消费者。
- **VDSEM-0107**：app 尺寸 V24 `36,097,920` → V25 `36,114,560`（+16,640）→ V26 `36,053,504`（−61,056）；`19_应用版本/anchors.csv` 对齐相同率 64.55%/74.95%，代码区 0–18 MiB 相同 7,695,024/11,312,694 B（40.77%/59.94%），数据区 24–28 MiB 均 4,194,304/4,194,304（100%）；V24→V25/V25→V26 eep_fix 各仅 8 B 版本窗口差（`0x181E2..0x181F3`）。app 无符号表/DWARF，现有块对齐未映射到函数，官方“录像停止/环状噪声/四角缺失”修复未定位。

## 3. 保留未决与具体缺口

| RID | 结论 | 具体缺口 / 需要的新证据 |
|---|---|---|
| EEPR-0085 | 未决 | X 区 64 KiB 在 128 KiB `xtk` 模板中的槽位（前/后半、A/B）与另 64 KiB 内容；需第二台机/工厂 128 KiB X 区导出，或模板/加载器槽位布局。 |
| EEPR-0086 | 未决 | `eep_ow_a/b` 模板完全相同，静态字面量只给出使用偏好；需引导/分区表/运行期读回证明 U 实际落入 A 槽还是 B 槽。 |
| EET-0066 | 未决 | R6 字段命名/分档轴与消费者；静态全组件无直接 qword 指向，需运行期/DSP/非指针偏移访问证据或内存快照。 |
| VDSEM-0101 | 未决 | 运行期效果（0x5C26 分支、MP4-lite/3.8K、4ch/DMS）不能用静态字节替代；`0x5C28`、`0x18843` 的消费者未证。 |
| VDSEM-0103 | 未决 | `0x2B00`、`0x5020` 图案、`0x6130` 等字段物理含义与消费者；需固定偏移访问/运行期追踪或对应算法源码。 |
| VDSEM-0107 | 未决 | 无符号级函数差分；需函数边界对齐/反编译或运行期 A/B（录像停止、环状噪声、四角缺失）验证。 |

## 4. 复算与自检

在仓库根运行：

```sh
.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/43_版本校准未决/recalc.py
# 只校验不落盘：
.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/43_版本校准未决/recalc.py --check
```

脚本只读本地原件，重算并写出 `rid.csv`（7 行）、`version.csv`（1 行）、`targets.csv`（36 行）。自检覆盖：

- 输入选择恰为 7 条前缀未决 + VDC-0288；RID 集合与唯一性；五列/四列齐全、非空、无换行、无绝对本机路径、无 URL、无 ≥32 位连续十六进制串。
- VDC-0288：V21–V27 kernel 长度/表地址/52,579 条 `0x403`/8,024 零槽/对齐填充、`__relocate_kernel` 代码段与字面量、首条及 x0..x29 指针、表外 qword 与表内指针统计、V23 差异计数。
- EEB-0015：RTOS 与 05_program 的 12 指针表、步长/记录边界、V21–V27 表位置与目标一致性、记录样本。
- EEPR-0085：13 版 xtk 全零哈希、X 三副本一致、非零计数/周期段、与 4 个模板半区的低匹配；EEPR-0086：ow/act/exp 逐版 a=b、全组件字面量计数分解；EET-0066：R6 13 版冻结与全组件零命中。
- VDSEM-0101：V20–V23 / V24–V27 阈值；VDSEM-0103：264 B/221 段与全部关键值/`eep_adj` 单字节；VDSEM-0107：app 尺寸、eep 8 B 窗口、anchors 对齐率与代码/数据区比例。

当前输出：

```
rid.csv 7 Counter({'未决': 6, '限定': 1})
version.csv 1 Counter({'差异': 1})
targets.csv 36
hashes {'rid.csv': '3c5d882ef2d2f7bd', 'version.csv': '50f90730e387acc8', 'targets.csv': '8707038cf98cb391'}
PASS
CHECK PASS
```

## 5. 文件

- [`rid.csv`](rid.csv)：7 条 WF16 未决记录（`rid,test,result,detail,source`）
- [`version.csv`](version.csv)：VDC-0288（同五列）
- [`targets.csv`](targets.csv)：`rid,module,offset,topic` 定位点 36 条
- [`recalc.py`](recalc.py)：复算、断言与自检脚本
- `README.md`：本说明

## 6. 依据与边界

- 原始件：`fw/S5m2XV27.bin`、`work/upd_tools/out/v{11..15,20..27}_plain/`、`work/upd_tools/out/v21..27_plain/05_program.bin`、`work/unpacked/kernel/{Image,kallsyms.csv}`、`work/unpacked/rtos/rtos.bin`、`work/compress_pr_app.bin`、`work/eeprom_sd/S5M2XX.bin`、`work/eeprom/`。
- 内核结构依据：`work/oss/vanilla/linux-4.19.124/arch/arm64/kernel/{head.S,vmlinux.lds.S}`、`arch/arm64/include/asm/memory.h`，以及 `work/unpacked/kernel/kernel.config.embedded` 中 `CONFIG_RELOCATABLE=y`、`CONFIG_RANDOMIZE_BASE` 未设置；内核版本 `4.19.124`（`linux_banner` @0x6F00BC）。
- 既有复核：`analysis/443-S5M2X_V27_交付包/37_参数复核20261215/` 下 `18_校准`、`19_应用版本`、`30_版本缺口`、`36_版本固件未决`、`00_证据`，以及报告 `211`、`247`、`444` 等。
- 边界：代码地址为静态文件偏移/换算 VA，未在模拟器或真机执行；EEPR/EET/VDSEM 的运行语义、物理槽位与函数级差异均未做运行期验证；未读取/输出密钥、签名或设备标识，未改原件。
