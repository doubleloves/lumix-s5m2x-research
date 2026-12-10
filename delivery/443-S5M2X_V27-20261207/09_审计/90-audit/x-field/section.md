# 90-audit / x-field · 跨域字段字典（canonical_fields + conflicts）

> 生成时间 2026-12-07；输入 `analysis/443-data/00-base/master_rows.csv`（7860 行）、`work/audit/dup_reg.csv`（155 组同名多义）、`work/audit/scan.json` 的 `same_addr`（106 组同址多寄存器）；判据参考 `analysis/446-全库一致性审计.md`（E1–E10）与 `445-格式与DISP深挖.md`。

## 1. 方法

1. **实体化**：把 7860 行按"块 + 绝对地址/块内偏移"或"结构体字段名"归并为 609 个实体，经非字段/窗口/API 过滤后保留 **553 个 canonical 字段**（`canonical_fields.csv`）。

2. **地址归一**：MMIO 窗口按块基址+通道步长归一（LVDS 4×0x200、MONI 4×0x100、DISP 2×0x4000、I2C 3×0x400）；字段名去通道实例、`.word`、尾随 `[hi:lo]`/地址；CCU 门控/分频/选择器拆成 125 条 1-bit/多-bit 子字段。

3. **方向/写者/读者**：从 meaning/evidence 的"写者/写入器/读者/消费者/worker"标签与写/读动词窗口提取；行内 `va` 为代码地址时按行语义归入 writer/reader/code_ref；无法判定的保留"未定"，不臆造。

4. **冲突判定**：同址两名互斥 = 真冲突；同址多名可并存 = 同义/双域名；一名多址 = 同名不同义/重载；容器/条目/字段混用 = 层级混淆；函数/字符串/ABI 寄存器被当字段 = 非字段（伪冲突）。

## 2. 统计

| 项 | 数值 |
|---|---:|
| master 行 | 7,860 |
| canonical 字段 | 553 |
| 有 writer | 245 |
| 有 reader | 28 |
| direction 未定 | 287 |
| 未命名（仅地址/偏移） | 38 |
| 冲突/命名问题记录 | 48（P1 6 / P2 9 / P3 33） |
按块（前 12）：

| block | 字段数 |
|---|---:|
| CCU | 136 |
| CRUS | 100 |
| LVDS | 95 |
| DISP | 39 |
| MONI | 22 |
| I2C | 20 |
| R2Y | 20 |
| TG | 18 |
| SDM | 15 |
| AVIO | 13 |
| PMU | 13 |
| SRAM | 13 |
按空间：`MMIO=368`, `CODEC_REG=98`, `FIELD=51`, `STRUCT=19`, `EEPROM=7`, `TABLE=6`, `SYSREG=3`, `PHY_REG=1`

按方向：`未定=287`, `W=238`, `R=21`, `R/W=7`

## 3. 命名规范（本字典采用的 canonical 规则）

1. **块限定**：`BLOCK.NAME`（如 `CCU.CLKSTOP1`、`DISP.L0YHGA`、`MONI.MONICTL`、`SDM.H_win`）；跨块同名必须带块前缀（`CCU.CLKSEL1` vs `MISC_TOP.CLKSEL1_SDCLK0`）。

2. **偏移/地址**：MMIO 用块内偏移 `+0xNNN`，通道实例地址列在 `address_instances`；绝对地址仅用于无块归属的 SRAM/全局寄存器。

3. **位段**：`REG.field[bit]`（如 `CLKSTOP1.aclk_pcie1[28]`），位宽列给 bit 数。

4. **实例不进名**：`LVDS.LVDSPAEN` 而不是 `LVDS[2].LVDSPAEN`；实例号在地址列。

5. **层级分清**：数组/窗口用 `SDM[]`/`CNR_WINDOW`，条目用 `SDM[id=N]`，字段用 `SDM.H_win`；函数/字符串不作字段名。

6. **别名保留**：同一字段多域名（如 `LVDSDATS` = `CE_AREA_CH0.pos`）在 `aliases` 并列，不强行二选一。

## 4. 真正冲突（P1，需回填修正）

| id | kind | identity | claimants（节选） | verdict |
|---|---|---|---|---|
| CF-001 | same_addr_diff_name | DISP ch0/ch1 输出块 +0x1470（0x16481470/0x16485470） | HW-0082/HW-0162: "OVSIZE / OHSIZE（输出时序块第12字）" ◆ ; FMT-0011: "CLBDT[12]" ◆ | 同一地址两名互斥；writer 是 IM_DISP_Set_Color_Bar，写的是 Color Bar 表 |
| CF-002 | same_addr_diff_name | DISP ch0/ch1 输出块 +0x1474（0x16481474/0x16485474） | HW-0083/HW-0163: "输出时序块第13字" ○ ; FMT-0012: "CLBDT[13]" ◆ | 旧名 OHSIZE 高半已被 445 否定；该字是 Color Bar 数据 |
| CF-003 | semantic_conflict | DISP 输出块 16 字（+0x1440..+0x147C） | HW-0070..HW-0085/HW-0150..HW-0165: "输出时序块第 N 字，字段未解" ○ ; 445/446: "CLBDT[0..15] Color Bar" | 整块身份已定：Color Bar 数据表，不是输出 timing；逐字字段仍未解 |
| CF-004 | address_discrepancy | PD 扫描/排序表（8×u32=0x00..0x1F 恒等序列） | BOOT-2005/PMU2-0094: register=0x0DFF0800 ; PMU2-0026/PMU2-0090: 0x0DFFF080 | 地址写法冲突（0x0DFF0800 少一位 F）。loader1 代码构址 0x0DFFF080 |
| CF-005 | address_discrepancy | ttyUSI0 控制台 UART 基址 | 旧记录: 0xE700070 ; SW-0374/SW3-0007/LIN-0263: 0xE700010 | 旧地址错；0xE700070 只是 USIO 8 通道表(0xE700000+7*0x10)中的第 7 项，不是 ttyUSI0 |
| CF-023 | semantic_conflict | DISP +0x1328/+0x132C | 旧: +0x1470 打包 OVSIZE/OHSIZE ; FMT-0013/0014/0026: +0x1328=OVSIZE, +0x132C=OHSIZE（独立 u16） | 旧地址错位；真值在 +0x1328/+0x132C，live 640/960 |
**P1 说明**：CF-001/002/003 是同一组 DISP Color Bar 误标（446 E1/E2；445 §2.2）；CF-004 是 PD 顺序表地址笔误（loader1 dis 08201F8C 实证 0x0DFFF080）；CF-005 是 ttyUSI0 控制台旧址 0xE700070（真址 0xE700010）；CF-023 是 OVSIZE/OHSIZE 旧址 +0x1470（真址 +0x1328/+0x132C）。

## 5. 命名不统一（P2）

| id | kind | identity | claimants（节选） | verdict |
|---|---|---|---|---|
| CF-006 | synonym_diff_name | LVDS 通道 +0x54（0x16000C54 + ch*0x200） | LVDS[0..3].LVDSDATS（名表） ; SEN4-0242: CE_AREA_CH0.pos | 同一寄存器两个域内合法名：LVDS 名表名 + CE 输入面积语义；并存而非互斥 |
| CF-007 | synonym_diff_name | LVDS 通道 +0x58（0x16000C58 + ch*0x200） | LVDS[0..3].LHSADD ; SEN4-0243: CE_AREA_CH0.size | 同上：一个寄存器两种域内名 |
| CF-008 | synonym_diff_name | CCU 0xD1520A0 等门控/选择寄存器 | CLKSTOP1 (0xD1520A0) / CCU_CLKSTOP1+0xA0 / CCU_CLKSTOP(n) 三种写法 | 同一寄存器族三种命名（裸名+地址 / 前缀+偏移 / 通配 n）；组级模型行不应成为字段 |
| CF-009 | homonym_diff_meaning | CLKSEL1：CCU 0xD152000 vs MISC_TOP 0xD150000 | CCU 行: CLKSEL1 (0x0D152000) 分频器组 ; STOR-0166/0167: misc_top@0xD150000 的 CLKSEL1_SDCLK0/1（低6位选源/bit7 使能） | 同名不同块不同义；必须块限定 |
| CF-010 | level_confusion | SDM 结构体 24×0xC0（slot 排列，id 置换） | SEN4-0001 SDM_ARRAY / SEN4-0002 SDM_PTR_TABLE / SDM[].H_win 等字段 / SDM23.FULL / SDM[id=23]（slot=4） | 容器、条目、字段三层混用；id 与 slot 不是同一索引 |
| CF-011 | level_confusion | 0x20C4D60 = TG_INDEX[79] 还是 TG_VFR[0] | SEN4-0061: TG_VFR 表首项 ; SEN4-0073: 边界伪项（0x20C4870+79×16） | 地址重合；按索引格式解会得伪项 {18,3200,VA}，实际是 VFR[0] |
| CF-012 | homonym_diff_meaning | I2C_BASE / i2c@… 用于 4 个控制器基址 | HW2-0145/0146/0147/0148: 0xE005000/5400/5800/0xE007000 都叫 I2C 基址; HW2-0145 同段称 E007000 为 I3C | 标签过载：I2C0/1/2 与 I3C0 不能共用一个 "I2C_BASE" |
| CF-014 | semantic_conflict | MONI +0x38（4 通道，名表 MONIBLLMAX） | HW-0181/0204/0227/0250: "MONIBLLMAX（名表）" ; 421: 把该组称"几何"（Set_Area） | 名表名与 421 的几何解释冲突；Set_Area 只是同一组寄存器的一个 writer |
| CF-019 | unit_conflict | Linux↔RTOS 通用消息体 struct ipcufs_info_table | IO7-0037: 2048 B（+0 action/+4 buffer_num/+8 plane_num/+12..31 reserved/+32 union 2016 B）; STOR-0224: 头 0x20 + 1024×u32 联 | 两行组成描述不自洽：0x20+1024×4=0x1020，不是 0x800；2048 B=0x800 与 IO7 的分段自洽 |
## 6. 非字段/伪冲突（P3 与 seed 判读）

`seed_adjudication.csv` 对 155 组 dup_reg + 106 组 same_addr 逐组给了判读：伪冲突-非字段标签=9；伪冲突-同寄存器多字段/多实例=6；伪冲突-同义复述=116；候选-同名不同义（待人工）=19；伪冲突-DTB reg 单元=5；伪冲突-同址多结构/多点写=47；伪冲突-结构体多字段=34；伪冲突-一指令写多址=24；伪冲突-同义名写法=1。

主要伪冲突类型：

- **同寄存器多字段/多实例**：CLKSTOP1 的 13 个 bit 门控、ESR_EL1 的 61 个位段切片、LVDS/MONI/DISP 的 4/4/2 通道同名寄存器；

- **重复写/重复行**：CRUS 0x880 等在同一初始化序列被多次写不同值；

- **非字段标签**：`AUDIO_API`、`char* slot`、`PMU_INIT_ROUTINE`、`x16`、日志字符串、函数名（`AudioICIf_SendData` 等）；

- **DTB reg 单元**：`0x1..0x4` 被扫描器当同名寄存器；

- **结构体 base 撞地址**：compress_pr_app.bin 的 86 组 same_addr 中 48 组是 SDM/描述符表字段共用 base offset。

真正的跨域函数身份争议保留在 P3/open：`0x748540` 同时被音频（AudioICIf_SendData）与 AF（镜头写命令）引用，疑似共用 IOS 外设传输封装，需按 caller 拆分后才能定名。

## 7. 未闭环与限制

1. **direction 未定 287 条**：多为"值来自表/由上游初始化"的寄存器（SDM 字段、部分 CCU/I2C、R2Y 组）；缺 writer/reader 观测，按 446 标准只能 ◇。

2. **writer/reader 覆盖 245/553 与 28/553**：来自文本标签与代码地址提取；未命中不等于无访问者。

3. **PMU 寄存器名**（PMU_CMD/PD_ON/PD_OFF/PD_STATUS/PATH_EN/ACK）来自 DD_PMU/loader1 行；0x0DFFC000 基址与 0x0DFFF000 页的关系保留在 notes。

4. **SDM id≠slot**：字段名按 id 归一，实例地址按 slot；见 `SDM[]`/`SDM_PTR_TABLE` notes。

5. **未命名 38 条**为名表无名/未解字段（MONI +0x00/+0x24、DISP 部分 +0x14xx 等），保留地址不臆造名。

6. **输入缺口**：`work/audit/same_addr.csv` 实际不存在；本表由 `work/audit/scan.json` 的 `same_addr` 数组还原（106 组，见 `same_addr_from_scan.csv`）。

## 8. 复现

```powershell
cd <workdir>
python analysis\443-data\90-audit\x-field\build.py       # canonical_fields.csv（约 5 s）
python analysis\443-data\90-audit\x-field\finalize.py  # conflicts/seed/section（约 2 s）
```

辅助证据：`review_names.txt`（多名字段候选）、`build.out.txt`（构建统计）、`stats.json`。

## 9. 合规

无密钥/IV/S9/序列号/公网 IP；只读源文件，未改 master/seed；未上传。
