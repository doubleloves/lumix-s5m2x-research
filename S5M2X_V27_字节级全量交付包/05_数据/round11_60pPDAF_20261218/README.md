# 05_数据 · round11 60pPDAF 真机采样数据（2026-12-17 ~ 12-18）

> **本目录 = 原始采样 / 读数数据（不做分析、不放结论）**。
> 分析文档留 `work/round11/`（不进交付包）。
> 相机：LUMIX DC-S5M2X V2.7，USB-C 调试控制台 04da:2380 root shell（只读采样：`pdmulti` / `pdstream`）。
> 2026-12-18 采样镜头：20-60mm 变焦 @ 23.8mm F4.0（`P+0x88=238`、`P_A8=400`、`K=150733`、`w0=34`）。

## 1. 内容（1028 个数据文件 + 本 README + INDEX.csv + fields.csv = 1031 文件）

| 路径 | 数量 | 说明 |
|---|---:|---|
| `pdmulti/` | 33 | `pdmulti` 50 ms 定时采样：`pdmulti_60p_*.txt` ×32 + `pdmulti_30p_stock.txt` ×1（30p；22 列）|
| `t0_read/` | 7 | ns1（12:31:07）/ ns2（12:55:40）同 boot T0 直读 JSON + `copy.raw`；ns1 record T1/T2 raw + summary |
| `readout_json/` | 83 | round11 各轮探针/直读 JSON 读数（v95*、cg*、nx*、fp*、s16* …）|
| `raw_dumps/` | 23 | 同期的块 raw dump（`pdctx60_*.raw`、`cg*_h*.raw`、`nx60_*_h1.raw`、`sb_console_h1.raw` …）|
| `logs/` | 865 | round11 的读数/探针日志（JSONL / 文本，console 输出）|
| `aux/v95nx_corrected/` | 6 | v95nx 修正版读数（5 份 corrected JSON + summary）|
| `aux/zero_holes/` | 2 | zero-hole 批（`build_zero_holes.json`、`cur.json`）|
| `patches/` | 9 | 本轮的补丁/描述符 build 记录（`build_*.json`：sdm18_8e / sdm10_7c / t0_46_7 / v6gate_skip / g3thr_100 / w34_100 / nop_37dce8 / revert_8c_7c / zero_hole）|
| `fields.csv` | — | 地址 → 字段名/宽度/说明（常用地址；完整列见每个 pdmulti 的第 2 行 `#f`）|
| `INDEX.csv` | — | 本目录逐文件清单（path / bytes / sha256 / kind）|

## 2. pdmulti 文件格式

```
# pdmulti interval=50 count=2200 nf=32
#f 0 000415c88fe8 w 8| 1 000415c89450 w 8| 2 000415c89470 w 8| ...     ← 列定义：序号 地址 类型 位宽
<ts_hex> <v0> <v1> ... <v31>                                          ← 2200 行
```

- 第 1 行：`interval=50`（50 ms 一拍）、`count=2200`（110 s）、`nf=32`（列数）。
- 第 2 行 `#f`：每列 `序号 地址 类型 位宽`（`w`=4 B、`h`=2 B、`b`=1 B；地址为 PA 低 32 位，完整 PA = `0x4_00000000 + 该值`）。
- 数据行：第 1 个 token = 时间戳（64-bit hex，ns 计数）；后面 `nf` 个 token = 该拍各列的 hex 值。
- **各批次的列集不同**（本批共 14 种列集：28 列 / 32 列 / 20 列 / 22 列 …）→ **以每个文件自己的第 2 行 `#f` 为准**。`fields.csv` 只覆盖常用地址。
- 列序示例（32 列主集，如 `a1`/`w28`/`ns1`/`ns2`/`s16scale`）：`state s78 s98 s74 sB0 D0 s38 s70 A4 B4 BF A0 EC mode eSM s4C S3C S34 S30 S40 S49 sB8 s8C s24 s1C W04 T0_46 w28 D45 D49 sA8 sAC`；
   `half` 批次把最后 5 列换成 `S+0 (S0) / S+44 / S+20 / S+2C`（并去掉 T0_46/D45/D49/sAC）。

## 3. t0_read JSON 字段

- 指针链：`R`（= [S+0xC0]）、`rs`（record 槽号 = (R−R0)/0x96B8）、`Punit0` / `Punit8`、`curslot`、`nextslot`、`head`、`dedup_key`。
- R 元数据：`R_byte0`、`R_key`、`ROI`、`K`、`w0`、`anchor`。
- **`copy`（= R+0x61D0，0x3498 B）** 解析：`copy_AC`、`copy_6C`、`copy_A0`、`copy_B0`、`copy_74`、`copy_s16_face0_nvalid` / `copy_s16_face1_nvalid`（≠0x7FFF 的个数）、`copy_cover_nz`、`copy_roi_b1_head`、`copy_AC_match_slot`。
- 两个 PD_CTX 槽（`slots`）：`head0/head1`、`roi0/roi1`、`s16_0/1_nvalid`、`u32_0/1_hist`、`bit0/1_nz`、`flags`（flag0/recval0/flag1/recval1）、`second_tbl_155F_nz`。
- 其它：`W5C03`、`cam_CC4_desc_idx`、`desc8_*`、`last_DTO`、`last_slot`、`DTO_A074`、`R_after`、`R_changed`。
- `copy.raw` 内布局（相对 copy 起址）：`+0xC0` = face0 s16[779]；`+0x192C` = face1 s16[779]；`+0xAC` = AC/序号；`+0x6C` = key；`+0xB0` = recval0；`+0x191C+5..8` = block1 头 ROI。

## 4. 已附批次（文件名）

- `pdmulti_60p_<批次>.txt`：`a1`、`a1rt`、`af_single`、`af_wide`、`cg60e`、`g3_150`、`goodfill_rec`、`goodprev_rec`、`half`、`ns1`、`ns2`、`obs5`、`qualfields`、`qualfields2`、`rt`、`rt2`、`s16scale`、`s16scale2`、`sfields`、`sfields2`、`sfields3`、`sfields4`、`u32relax`、`v6open`×4、`w28`、`incr`、`np2` 等。
- 12-18 的 3 个批次：`ns1`（12:29 采样起，main 窗）、`ns2`（12:53，no-main 窗）、`half`（13:43，半按窗）——对应 `t0_read/` 的 ns1/ns2 直读。
- 批次条件（补丁 / 探针 / 光圈 / 模式）见 `work/round11/` 的当轮记录（不在本包）。
- `logs/`、`readout_json/`、`raw_dumps/` 为 12-16 → 12-18 各轮对应的探针读数（批次名一致）。

## 5. 边界

- 只读采样结果；`pdmulti` 的采样为 50 ms 一拍，短于 50 ms 的事件不可见。
- `t0_read` 的 `copy.raw` / `slots` 为**同一时刻**的快照；读的过程中状态可能已被下一次 fill 覆盖（以 `R_changed` 为准）。
- 不做结论、不做更正；引用时以当轮报告原文为准。
