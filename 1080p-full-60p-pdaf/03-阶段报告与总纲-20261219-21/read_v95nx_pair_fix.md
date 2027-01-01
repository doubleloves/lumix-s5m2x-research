# round11 · u249 — v95nx 读侧 `_pair` / `gate.total` / verdict 修正：5 轮重算 + 恒等式闭合

> 2026-12-16 23:5x｜**全程离线**：未连相机、未 stage/apply、未写 NAND/EEPROM/F 区。
> 输入（只读）：u240 `v6gate_result_analyze.md` §0.1、u243 `g3thr_review.md` §1、`work/round11/{nx_read_60p_rec,eep_v6_nx_read_60p_rec,nx_read_60p_highcontrast,v6gate_skip_read_60p_rec,g3thr100_read_60p_rec}.json`（**原文未改**）、`work/s9port/probe/v95nx/{read_v95nx.py,build_v95nx.json,disasm_v95nx.txt}`、`work/round11/BACKFILL_11953_NOTE.md` §4.1。
> 产物：`work/s9port/probe/v95nx/read_v95nx.py`（修）、`README_v95nx.md` / `NOTES.md`（相应段改写）、`SELFTEST_v95nx_pairfix.txt`（新）、`work/round11/v95nx_pairfix_recompute.py`、`work/round11/v95nx_corrected/*_corrected.json`（5）+ `summary.json`、本文件。

## 0. 结论（一屏）

1. **根因确认（u240/u243 已证，本次复核）**：`read_v95nx.py` 旧 `_pair` 把 u64 `[lo,hi]` 当 `[face0,face1]`，`gate.total = face0+face1` ⇒ **face1 双计**；`hist` 的 total/face0、`nelem` 同样错。正确语义：**lo=两 face 合计、hi=仅 face1 → total=lo、face1=hi、face0=lo−hi**；**`w27p` 是唯一真正的 per-face u32**（`w27p_0=face0, w27p_1=face1, total=和`）。
2. **脚本已修**：`_pair` 语义 + gate/hist/nelem 的 face 拆分 + warnings + verdict 份额分母（按 README §四 原定义 = **nbb8**）+ 新 CLI `--from-json`（旧 JSON → 修正口径重算）。`--self-test` **36 PASS / 0 FAIL**（原 31 项，已加 pair 语义断言）。
3. **5 个旧 JSON 已按 `fields` 重建 raw（重建 sha256 == 原 `raw_sha256`，5/5）并重算** → `work/round11/v95nx_corrected/*_corrected.json`。**5 轮 × 74 项恒等式检查 = 370/370 PASS，warnings 6 → 0**。
4. **g3thr 修正后关键数**：`w27p 275,300 / g3p 275,073 / g3fail 227 / vap 248,354 / vcp 225,736 / nbcond 141,139 / v6e 166,930 / patb 58,806 / nb7c 70,414 / v6fail 96,516 / nbb8 146,080 / nelem 501,600`（与 u243 独立算数逐项一致）。
5. **g3thr loss budget（占 w27p）**：`v6fail 35.06% + nb7c 25.58% + pathB 21.36% + vA 9.71% + vC 8.22% + G3 0.08% = 100.00%`（六项恰为 w27p 的划分）。
6. **verdict 重算**：nx `NX_MIXED → NX_G3_DOM`（g3fail 85.35% nbb8）；eep_v6 / 高对比 / v6gate 仍 `NX_G3_DOM`；g3thr 仍 `NX_V6_DOM`（v6fail 66.07% nbb8，u243 同数）。g3thr 的 `V6_NONZERO_MAJOR → V6_ZERO_MAJOR`（v6==0 50.32%）；5 轮 `W16_BUCKET_MISMATCH → W16_PASS_BUCKETS_OK`。

---

## 1. 正确语义（证据 + 公式）

### 1.1 制桩写法（u240 §0.1 / u243 §1.1，`disasm_v95nx.txt`）

gate 的 7 个 pair 计数（g3p/vap/vcp/dfail/v6e/patb/nb7c）与 v6h/w16h/v8h/nelem 都是同一形态：

```
ldr  x22,[x17]              ; 64-bit pair (lo | hi)
add  x22,x22,x10,lsl #32    ; x10=face(0/1)：face1 时高字 +1
add  x22,x22,#1             ; 低字永远 +1（64-bit add 无饱和）
str  x22,[x17]
```

⇒ `x10=0`：lo+1；`x10=1`：lo+1 且 hi+1 ⇒ **lo = face0+face1 合计，hi = 仅 face1**。

**唯一例外 `w27p`**：`ldr w16,[x17,x10,lsl #2]; add; str` → 真 per-face u32：`w27p_0=face0`、`w27p_1=face1`、`total=w27p_0+w27p_1`。
（`x10` 是 face 索引：`0x11D14A970 cbz x10` / `0x11D14A990 mov x10,#1`。）

### 1.2 旧读错在哪、新读怎么取

| lane | 旧 `read_v95nx.py`（错） | **修正后（u240/u243）** |
|---|---|---|
| pair 字段 `*_0`（`g3p_0`/`v6h_i` 低字/…） | face0 | **lo = total = face0+face1** |
| pair 字段 `*_1` | face1 | **hi = 仅 face1** |
| `total` | `*_0 + *_1`（face1 双计） | **`*_0`（=lo）** |
| `face0` | `*_0` | **`*_0 − *_1`（lo−hi）** |
| `face1` | `*_1` | `*_1`（=hi，不变） |
| `w27p` | `w27p_0`=f0、`w27p_1`=f1、total=和 | **不变**（唯一真 per-face） |
| `nelem` | `nelem_0`=f0、`nelem_1`=f1 | total=`nelem_0`、f1=`nelem_1`、f0=`nelem_0−nelem_1` |
| hist（v6h/w16h/v8h） | `_pair` 的 [0]/[1] 当 f0/f1、total 相加 | 每桶 total=lo、f1=hi、f0=lo−hi |

**不是 RMW 丢计数 / 重入**（u243 已排除；本次复核）：下面 1.3 的 6 个独立精确闭合在 5 轮全部差 0。

### 1.3 数据校验尺（5 轮全 exact；**这是 lo=total / hi=face1 的算术铁证**）

| 轮 | Σw16.lo = w27p | Σw16.hi = w27p_1 | Σv6.lo = nelem_0 | Σv6.hi = nelem_1 | Σv8.lo | Σv8.hi |
|---|---:|---:|---:|---:|---:|---:|
| nx 22:16 | 834,118 = 834,118 | 395,948 = 395,948 | 1,337,600 = 1,337,600 | 653,600 = 653,600 | 1,337,600 | 653,600 |
| eep_v6 22:32 | 564,311 = 564,311 | 252,869 = 252,869 | 1,371,040 = 1,371,040 | 669,940 = 669,940 | 1,371,040 | 669,940 |
| 高对比 22:47 | 1,196,777 = 1,196,777 | 533,134 = 533,134 | 3,136,672 = 3,136,672 | 1,532,692 = 1,532,692 | 3,136,672 | 1,532,692 |
| v6gate 23:00 | 495,684 = 495,684 | 226,056 = 226,056 | 1,083,456 = 1,083,456 | 529,416 = 529,416 | 1,083,456 | 529,416 |
| g3thr100 23:33 | 275,300 = 275,300 | 142,305 = 142,305 | 501,600 = 501,600 | 245,100 = 245,100 | 501,600 | 245,100 |

- `Σw16.lo == w27p_0+w27p_1` 且 `Σw16.hi == w27p_1`（w27p 是唯一真 per-face 尺）。
- `Σv6.lo == Σv8.lo == nelem_0`；`Σv6.hi == Σv8.hi == nelem_1`。
- 旧读 `w16 直方图合计 (lo+hi) != w27p`、`face0 g3fail<0` 的 warning 都是 `_pair` 伪影 —— 修正后 **5 轮 warnings 全 0**。

### 1.4 被 `_pair` 污染 / 不受影响

- **受污染**：`analysis.gate` 的 `face0/face1/total`（7 个 pair 字段 + 由其差出来的 g3fail/vafail/vcfail/nbcond/tfail/v6fail/nbb8）、`gate.shares`、`hist.v6/w16/v8` 的 total 与 face0、`nelem` 总/分量、`verdict` 的 reasons/split/conclusion 触发。
- **不受影响（逐位不变，已验证）**：`u32`、`y1`、`gatesite`、`last`、`w27p_0/1`、`raw_sha256`、`fields`。`last` 是按 `last0_*`/`last1_*` 分地址采的 u16 数组，不是 pair。

---

## 2. `read_v95nx.py` 改了什么

### 2.1 语义修复（`read_v95nx.py`，行号=修改后）

| 位置 | 改动 |
|---|---|
| L44 | 新增 `PAIR_GATE_KEYS = ["g3p","vap","vcp","dfail","v6e","patb","nb7c"]`（w27p 另算） |
| L70 `_pair` | doc 改为 **返回 `[lo,hi]=[total,face1]`**；加制桩公式注释（不是 `[face0,face1]`） |
| L100 `analyse` | gate：`total=lo`、`face1=hi`、`face0=lo−hi`（7 个 pair）；`w27p` 仍 `face0=w27p_0 / face1=w27p_1 / total=和`；**每个 face + total 各自**套用同一组派生式 |
| L139 `_hist3` | v6/w16/v8 的 total=lo、face1=hi、face0=lo−hi；v8 归并（low/inrange/delta/high）对三套 face 同式 |
| L156 | 新增 `analysis["nelem"] = {total, face0, face1}`（`nelem_0`=total、`nelem_1`=face1） |
| L132 | 新增 `gate["shares_w27p"]` = 四项 / w27p（loss budget）；`gate.shares` 语义改为 **/nbb8**（见 2.2） |
| L210 起 `verdict_of` | warnings 改用 `nelem.total`；新增 total nbb8 对账 / v6.face1 vs nelem.face1 / w16.face1 vs w27p.face1；不再把 `nelem_0+nelem_1` 当总数 |
| L369 `summary_lines` | 增打 `[nelem] total/face0/face1` 一行 |
| L403 `_set_gate_faces` | 自测合成数据按 pair 口径写（`*_0=f0+f1`, `*_1=f1`） |
| L501 `self_test` | 期望值/同名项同步 + 新增 pair 语义、nelem、hist 拆分、warnings==[] 等断言 → **36 PASS** |
| L664/678 `_raw_from_fields` / `reanalyse_json` | 由 `fields` 重建 512B raw，**sha256 必须等于原 `raw_sha256`** 才重算（否则拒） |
| L738 CLI | 新增 `--from-json <old.json> [--out <corrected.json>]`；`--raw` / `--apply` / `--self-test` / `--make-samples` 行为不变 |

### 2.2 verdict 的份额分母（一并修正，有 README 依据）

- README §四 原话：`NX_G3_DOM`（**g3fail ≥80% nbb8**）/ `NX_VC_DOM`（vcfail ≥50%）/ `NX_VA_DOM` / `NX_V6_DOM`（v6fail ≥50%）/ `NX_MIXED`。
  但旧代码 `gate.shares = total[k]/w27p`，把阈值套在 **w27p** 上；再加上旧 total 双计，旧 shares 甚至为负/和>1。
- **修**：`gate["shares"]` = 四项 / **nbb8**（verdict 分类用，`verdict.split` 同）；新增 `gate["shares_w27p"]` = 四项 / **w27p**（loss budget，`verdict.split_w27p` 同）；`verdict.split_basis="nbb8"`。
- `nbcond_frac` / `npatb_frac` / `nb7c_frac` 仍是 /w27p（名字没变；用于 NB7C_RARE 等）。
- 结果：g3thr `v6fail 96,516/146,080 = 66.07% ≥50%` → **NX_V6_DOM**（u243 相同）；nx `g3fail 711,344/833,471 = 85.35% ≥80%` → **NX_G3_DOM**（旧为 NX_MIXED）。

### 2.3 新增 `--from-json`（重算入口；不改旧 JSON）

```
python read_v95nx.py --from-json work/round11/g3thr100_read_60p_rec.json \
       --out work/round11/v95nx_corrected/g3thr100_read_60p_rec_corrected.json
```

- 读旧 JSON 的 122 个 `fields` → 按 layout 重打包 512B raw（padding 32B 为 0）→ **`sha256(raw) == raw_sha256` 断言通过**（5/5）→ `decode(raw, cave=CAVE_PAY if cave_ok else None, mode)`。
- 追加 `correction` block：`schema=v95nx_pair_fix_v1`、`source_json`、`source_json_sha256`、`source_raw_sha256`、`raw_rebuilt_from_fields=true`、`raw_sha256_match=true`、`rule`、`old_conclusion`、`old_warnings`。
- 输出 JSON 除 `analysis`/`warnings`/`verdict` 换成修正口径外，**与原结构兼容**；新增 `analysis.nelem`、`gate.shares_w27p`、`verdict.split_w27p/split_basis`。

---

## 3. 每轮"修正前 → 修正后"对照表

> "旧 `gate.total`" = 原 JSON `analysis.gate.total`（lo+hi 双计，**勿再引用**）。
> 修正列：total（=lo）、f0（=lo−hi）、f1（=hi）。`patb` 即 `npatB`。`v6fail` 是残差（`v6e−nb7c`），不是直计站。

### R1 · nx 22:16 · `nx_read_60p_rec.json` → `v95nx_corrected/nx_read_60p_rec_corrected.json`

| 量 | 旧 `gate.total` | 修正 total | 修正 f0 | 修正 f1 |
|---|---:|---:|---:|---:|
| w27p | 834,118 | 834,118 | 438,170 | 395,948 |
| g3p | 208,898 | 122,774 | 36,650 | 86,124 |
| g3fail | 625,220 | 711,344 | 401,520 | 309,824 |
| vap | 203,979 | 119,910 | 35,841 | 84,069 |
| vafail | 4,919 | 2,864 | 809 | 2,055 |
| vcp | 199,948 | 117,485 | 35,022 | 82,463 |
| vcfail | 4,031 | 2,425 | 819 | 1,606 |
| dfail | 97,721 | 58,356 | 18,991 | 39,365 |
| nbcond | 102,227 | 59,129 | 16,031 | 43,098 |
| v6e | 199,274 | 116,939 | 34,604 | 82,335 |
| tfail | 101,553 | 58,583 | 15,613 | 42,970 |
| patb | 674 | 546 | 418 | 128 |
| nb7c | 198 | 101 | 4 | 97 |
| v6fail | 199,076 | 116,838 | 34,600 | 82,238 |
| nbb8 | 833,246 | 833,471 | 437,748 | 395,723 |

- **hist（旧 → 新）**：v6 `[1041607,439487,510106,0] → [703111,302118,332371,0]`（v6==0 52.31% → **52.57%**）；w16 `[0,1018869,77244,80187,53766] → [0,709980,45212,47369,31557]`；v8 low/inrange/delta/high `582642/854452/272511/554106 → 385841/590649/188921/361110`。
- **nelem**：旧 `fields.nelem_0+nelem_1 = 1,991,200` → 修正 **1,337,600**（f0 684,000 / f1 653,600）。
- **u32（不受影响）**：hist `[2,2,6]`、valid 10、invalid 311,590、n 311,600、invalid 99.9968%。
- **verdict**：`NX_MIXED → NX_G3_DOM`；`W16_BUCKET_MISMATCH → W16_PASS_BUCKETS_OK`；warnings 1 → 0（旧"w16 合计 1,230,066 != w27pass 834,118"消失）。

### R2 · eep_v6 22:32 · `eep_v6_nx_read_60p_rec.json` → `..._corrected.json`

| 量 | 旧 `gate.total` | 修正 total | 修正 f0 | 修正 f1 |
|---|---:|---:|---:|---:|
| w27p | 564,311 | 564,311 | 311,442 | 252,869 |
| g3p | 73,324 | 41,405 | 9,486 | 31,919 |
| g3fail | 490,987 | 522,906 | 301,956 | 220,950 |
| vap | 71,749 | 40,514 | 9,279 | 31,235 |
| vafail | 1,575 | 891 | 207 | 684 |
| vcp | 70,223 | 39,664 | 9,105 | 30,559 |
| vcfail | 1,526 | 850 | 174 | 676 |
| dfail | 39,993 | 22,162 | 4,331 | 17,831 |
| nbcond | 30,230 | 17,502 | 4,774 | 12,728 |
| v6e | 70,206 | 39,649 | 9,092 | 30,557 |
| tfail | 30,213 | 17,487 | 4,761 | 12,726 |
| patb | 17 | 15 | 13 | 2 |
| nb7c | 1,340 | 676 | 12 | 664 |
| v6fail | 68,866 | 38,973 | 9,080 | 29,893 |
| nbb8 | 562,954 | 563,620 | 311,417 | 252,203 |

- **hist**：v6 `[967111,424142,649727,0] → [665940,292146,412954,0]`（v6==0 47.38% → **48.57%**）；w16 `[0,742741,28286,25134,21019] → [0,522258,16448,14227,11378]`；v8 `721149/776567/246221/543264 → 474647/537284/170631/359109`。
- **nelem**：2,040,980 → **1,371,040**（f0 701,100 / f1 669,940）。
- **u32**：hist `[5,82,54]`、valid 141、invalid 319,249 / 319,390（99.9559%）。
- **verdict**：`NX_G3_DOM` 不变；warnings 1 → 0；`W16_PASS_BUCKETS_OK`。

### R3 · 高对比 22:47 · `nx_read_60p_highcontrast.json` → `..._corrected.json`

| 量 | 旧 `gate.total` | 修正 total | 修正 f0 | 修正 f1 |
|---|---:|---:|---:|---:|
| w27p | 1,196,777 | 1,196,777 | 663,643 | 533,134 |
| g3p | 97,064 | 54,191 | 11,318 | 42,873 |
| g3fail | 1,099,713 | 1,142,586 | 652,325 | 490,261 |
| vap | 94,654 | 52,827 | 11,000 | 41,827 |
| vafail | 2,410 | 1,364 | 318 | 1,046 |
| vcp | 91,014 | 50,736 | 10,458 | 40,278 |
| vcfail | 3,640 | 2,091 | 542 | 1,549 |
| dfail | 45,280 | 24,947 | 4,614 | 20,333 |
| nbcond | 45,734 | 25,789 | 5,844 | 19,945 |
| v6e | 90,983 | 50,714 | 10,445 | 40,269 |
| tfail | 45,703 | 25,767 | 5,831 | 19,936 |
| patb | 31 | 22 | 13 | 9 |
| nb7c | 5,650 | 2,898 | 146 | 2,752 |
| v6fail | 85,333 | 47,816 | 10,299 | 37,517 |
| nbb8 | 1,191,096 | 1,193,857 | 663,484 | 530,373 |

- **hist**：v6 `[2225291,965444,1478629,0] → [1529508,663296,943868,0]`（v6==0 47.66% → **48.76%**）；w16 `[0,1630863,44874,30608,23566] → [0,1141471,25369,17177,12760]`；v8 `1631258/1779128/565195/1258978 → 1075085/1226400/389592/835187`。
- **nelem**：4,669,364 → **3,136,672**（f0 1,603,980 / f1 1,532,692）。
- **u32**：hist `[311,287,129]`、valid 727、invalid 729,975 / 730,702（99.9005%）。
- **verdict**：`NX_G3_DOM` 不变；warnings 1 → 0；`W16_PASS_BUCKETS_OK`。

### R4 · v6gate 23:00 · `v6gate_skip_read_60p_rec.json` → `..._corrected.json`

| 量 | 旧 `gate.total` | 修正 total | 修正 f0 | 修正 f1 |
|---|---:|---:|---:|---:|
| w27p | 495,684 | 495,684 | 269,628 | 226,056 |
| g3p | 87,361 | 51,603 | 15,845 | 35,758 |
| g3fail | 408,323 | 444,081 | 253,783 | 190,298 |
| vap | 85,958 | 50,793 | 15,628 | 35,165 |
| vafail | 1,403 | 810 | 217 | 593 |
| vcp | 84,515 | 49,954 | 15,393 | 34,561 |
| vcfail | 1,443 | 839 | 235 | 604 |
| dfail | 59,570 | 33,821 | 8,072 | 25,749 |
| nbcond | 24,945 | 16,133 | 7,321 | 8,812 |
| v6e | 84,363 | 49,815 | 15,267 | 34,548 |
| tfail | 24,793 | 15,994 | 7,195 | 8,799 |
| patb | 152 | 139 | 126 | 13 |
| nb7c | 4,683 | 2,537 | 391 | 2,146 |
| v6fail | 79,680 | 47,278 | 14,876 | 32,402 |
| nbb8 | 490,849 | 493,008 | 269,111 | 223,897 |

- **hist**：v6 `[784271,338131,490470,0] → [536940,231928,314588,0]`（v6==0 48.63% → **49.56%**）；w16 `[0,633314,27939,36107,24380] → [0,443354,18689,20549,13092]`；v8 `539404/634763/202505/438705 → 358457/434007/137676/290992`。
- **nelem**：1,612,872 → **1,083,456**（f0 554,040 / f1 529,416）。
- **u32**：hist `[136,427,170]`、valid 733、invalid 251,663 / 252,396（99.7096%）。
- **verdict**：`NX_G3_DOM` 不变；warnings 1 → 0；`W16_PASS_BUCKETS_OK`。

### R5 · g3thr100 23:33 · `g3thr100_read_60p_rec.json` → `..._corrected.json`

| 量 | 旧 `gate.total` | 修正 total | 修正 f0 | 修正 f1 |
|---|---:|---:|---:|---:|
| w27p | 275,300 | 275,300 | 132,995 | 142,305 |
| g3p | 417,158 | 275,073 | 132,988 | 142,085 |
| g3fail | −141,858 | **227** | 7 | 220 |
| vap | 376,931 | 248,354 | 119,777 | 128,577 |
| vafail | 40,227 | 26,719 | 13,211 | 13,508 |
| vcp | 342,907 | 225,736 | 108,565 | 117,171 |
| vcfail | 34,024 | 22,618 | 11,212 | 11,406 |
| dfail | 134,272 | 84,597 | 34,922 | 49,675 |
| nbcond | 208,635 | 141,139 | 73,643 | 67,496 |
| v6e | 260,040 | 166,930 | 73,820 | 93,110 |
| tfail | 125,768 | 82,333 | 38,898 | 43,435 |
| patb | 82,867 | 58,806 | 34,745 | 24,061 |
| nb7c | 107,725 | 70,414 | 33,103 | 37,311 |
| v6fail | 152,315 | 96,516 | 40,717 | 55,799 |
| nbb8 | 84,708 | 146,080 | 65,147 | 80,933 |

- **hist**：v6 `[370239,170613,205848,0] → [252424,115775,133401,0]`（v6==0 49.58% → **50.32%**）；w16 `[0,363544,28477,16069,9515] → [0,245385,15674,9147,5094]`；v8 `207813/382794/145537/156093 → 142839/250443/91654/108318`。
- **nelem**：746,700 → **501,600**（f0 256,500 / f1 245,100）。
- **u32（不变）**：hist `[158,454,31230]`、valid **31,842**、invalid **85,008**、n 116,850、invalid **72.7497%**。
- **verdict**：`NX_V6_DOM` 不变；codes：`V6_NONZERO_MAJOR → V6_ZERO_MAJOR`（v6==0 50.32%）、`W16_BUCKET_MISMATCH → W16_PASS_BUCKETS_OK`；warnings **2 → 0**（"-142,078 face0 g3fail<0" 与 "w16 417,605 != 275,300" 两条伪影均消失）。
- **f0 g3fail 负值根因**：旧 `face0.g3fail = w27p_0 − g3p_0 = 132,995 − 275,073 = −142,078`（`g3p_0` 其实是 total）；修正后 f0 = 132,995 − 132,988 = **7**。

---

## 4. 5 轮统一对照表（修正后）

### 4.1 gate totals（修正后）

| 轮 | w27p | g3p | g3fail | vap | vcp | dfail | v6e | patb | nb7c | v6fail | nbb8 | nelem |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| nx 22:16 | 834,118 | 122,774 | 711,344 | 119,910 | 117,485 | 58,356 | 116,939 | 546 | 101 | 116,838 | 833,471 | 1,337,600 |
| eep_v6 22:32 | 564,311 | 41,405 | 522,906 | 40,514 | 39,664 | 22,162 | 39,649 | 15 | 676 | 38,973 | 563,620 | 1,371,040 |
| 高对比 22:47 | 1,196,777 | 54,191 | 1,142,586 | 52,827 | 50,736 | 24,947 | 50,714 | 22 | 2,898 | 47,816 | 1,193,857 | 3,136,672 |
| v6gate 23:00 | 495,684 | 51,603 | 444,081 | 50,793 | 49,954 | 33,821 | 49,815 | 139 | 2,537 | 47,278 | 493,008 | 1,083,456 |
| g3thr100 23:33 | 275,300 | 275,073 | **227** | 248,354 | 225,736 | 84,597 | 166,930 | 58,806 | 70,414 | 96,516 | 146,080 | 501,600 |

补充派生量（修正后）：`vafail` = 2,864 / 891 / 1,364 / 810 / 26,719；`vcfail` = 2,425 / 850 / 2,091 / 839 / 22,618；`tfail` = 58,583 / 17,487 / 25,767 / 15,994 / 82,333。

### 4.2 份额：loss budget（占 w27p）与判读份额（占 nbb8）

| 轮 | g3fail | vafail | vcfail | v6fail | patb | nb7c | 判读（占 nbb8） |
|---|---:|---:|---:|---:|---:|---:|---|
| nx 22:16 | 85.28% | 0.34% | 0.29% | 14.01% | 0.07% | 0.01% | g3 85.35% / vA 0.34% / vC 0.29% / v6 14.02% → **NX_G3_DOM** |
| eep_v6 22:32 | 92.66% | 0.16% | 0.15% | 6.91% | 0.00% | 0.12% | g3 92.78% / vA 0.16% / vC 0.15% / v6 6.91% → **NX_G3_DOM** |
| 高对比 22:47 | 95.47% | 0.11% | 0.17% | 4.00% | 0.00% | 0.24% | g3 95.71% / vA 0.11% / vC 0.18% / v6 4.01% → **NX_G3_DOM** |
| v6gate 23:00 | 89.59% | 0.16% | 0.17% | 9.54% | 0.03% | 0.51% | g3 90.08% / vA 0.16% / vC 0.17% / v6 9.59% → **NX_G3_DOM** |
| g3thr100 23:33 | 0.08% | 9.71% | 8.22% | 35.06% | 21.36% | 25.58% | g3 0.16% / vA 18.29% / vC 15.48% / v6 66.07% → **NX_V6_DOM** |

- 每行前 6 项（g3fail/vafail/vcfail/v6fail/patb/nb7c）**恰为 w27p 的 100% 划分**（恒等：`w27p = g3fail+vafail+vcfail+patb+nb7c+v6fail`，5 轮 exact）。例 g3thr：`227+26,719+22,618+58,806+70,414+96,516 = 275,300`。
- `loss budget` 用 `gate.shares_w27p` / `verdict.split_w27p`；判读 `shares`/`split` 用 nbb8。

### 4.3 直方图 / u32（修正后）

| 轮 | v6==0 | v6 hist total | w16 100–149 | w16 ≥150 | u32 hist | valid | invalid | invalid% |
|---|---:|---|---:|---:|---|---:|---:|---:|
| nx 22:16 | 52.57% | 703,111 / 302,118 / 332,371 / 0 | 709,980 | 124,138 | [2, 2, 6] | 10 | 311,590 | 99.9968% |
| eep_v6 22:32 | 48.57% | 665,940 / 292,146 / 412,954 / 0 | 522,258 | 42,053 | [5, 82, 54] | 141 | 319,249 | 99.9559% |
| 高对比 22:47 | 48.76% | 1,529,508 / 663,296 / 943,868 / 0 | 1,141,471 | 55,306 | [311, 287, 129] | 727 | 729,975 | 99.9005% |
| v6gate 23:00 | 49.56% | 536,940 / 231,928 / 314,588 / 0 | 443,354 | 52,330 | [136, 427, 170] | 733 | 251,663 | 99.7096% |
| g3thr100 23:33 | 50.32% | 252,424 / 115,775 / 133,401 / 0 | 245,385 | 29,915 | [158, 454, 31230] | 31,842 | 85,008 | 72.7497% |

- u32 是单计数器，**不受 pair 影响**（旧=新）；`invalid%` 的分母 = `n = valid+invalid`。
- g3thr 的 w16 ≥150 = 29,915 是**过 G3 后剩余池**（阈值已改 100：100–149=245,385 也过 G3）→ 本轮 `sum(bins2..4)` 不再等于 g3p（=245,385+29,915−227=275,073 ✓）。stock 150 轮才近似 `bins2..4≈g3p`。
- 4 轮（非 g3thr）的 v8 归并（修正后）：nx 28.8%/44.2%/14.1%/27.0%；eep 34.6%/39.2%/12.4%/26.2%；hc 34.3%/39.1%/12.4%/26.6%；v6gate 33.1%/40.1%/12.7%/26.9%；g3thr 28.5%/49.9%/18.3%/21.6%（low/inrange/delta/high）。旧值分母是 lo+hi（双计），全部作废。

### 4.4 verdict / warnings 前后

| 轮 | 旧 conclusion | 新 conclusion | 旧 warnings | 新 warnings |
|---|---|---|---|---:|
| nx 22:16 | NX_MIXED | **NX_G3_DOM** | 1 | 0 |
| eep_v6 22:32 | NX_G3_DOM | NX_G3_DOM | 1 | 0 |
| 高对比 22:47 | NX_G3_DOM | NX_G3_DOM | 1 | 0 |
| v6gate 23:00 | NX_G3_DOM | NX_G3_DOM | 1 | 0 |
| g3thr100 23:33 | NX_V6_DOM | NX_V6_DOM | 2 | 0 |

- 5 轮旧 codes 都有 `W16_BUCKET_MISMATCH` → 修正后都是 `W16_PASS_BUCKETS_OK`。
- g3thr：旧 `V6_NONZERO_MAJOR` → **`V6_ZERO_MAJOR`**（v6==0 修正后 50.32% ≥50%；旧 49.58% 是双计分母 746,700）。
- 旧 warnings 全是 `_pair` 伪影：4 轮是 w16 合计=lo+hi，g3thr 再加 `face0 g3fail<0 (-142078)`。

---

## 5. g3thr 后的 loss budget（占 w27p；u243/u244）

| 去向 | 计数 | 占 w27p | 占 nbb8 |
|---|---:|---:|---:|
| **v6fail**（v6e−nb7c，到 v6 终门但 v6≠0） | 96,516 | **35.06%** | 66.07% |
| **nb7c**（VALID plane0 写点；不属 nbb8） | 70,414 | **25.58%** | 48.20% |
| **pathB / patb**（npatB；不属 nbb8） | 58,806 | **21.36%** | 40.26% |
| **vafail**（g3p−vap） | 26,719 | **9.71%** | 18.29% |
| **vcfail**（vap−vcp） | 22,618 | **8.22%** | 15.48% |
| **g3fail**（w27p−g3p） | 227 | **0.08%** | 0.16% |
| **合计** | **275,300** | **100.00%** | — |

- 精确划分：`227 + 26,719 + 22,618 + 58,806 + 70,414 + 96,516 = 275,300 = w27p`。
- G3 已不是卡点（0.08%）；前二 = **v6fail 35.06% + nb7c 25.58%**；pathB 21.36% 第三。
- 占 nbb8 的四项（g3fail/vafail/vcfail/v6fail）为 0.16/18.29/15.48/66.07%，sum=100% ⇒ `NX_V6_DOM`。

---

## 6. 验证（脚本 + 算术）

### 6.1 自动校验

| 项 | 结果 |
|---|---|
| `read_v95nx.py --self-test` | **36 PASS / 0 FAIL**（原 31 → 现 36；新增 pair 语义、nelem、hist 拆分、warnings==[]、30p 全闭合等断言） |
| `unicorn_test.py`（未改站点） | 34 PASS / 0 FAIL |
| `stage_v95nx.py --offline-final`（未改站点） | 32 PASS / 0 FAIL |
| `stage_sim_test.py`（含 read --apply 合成解析） | 21 PASS / 0 FAIL |
| `v95nx_pairfix_recompute.py` | **5 轮 × 74 项 = 370 checks，0 fail；all_ok=True** |
| `--from-json` raw 重建校验 | 5/5 `sha256(raw)==raw_sha256` |
| 旧 JSON 原文 | 未改（mtime/字节 sha 见 `summary.json` 的 `source_json_sha256`） |

### 6.2 每轮都验的恒等式（`v95nx_pairfix_recompute.py::check_round`，74 项/轮）

对 **f0 / f1 / total** 三套，各自验：

```
g3fail = w27p − g3p
vafail = g3p − vap
vcfail = vap − vcp
nbcond = vcp − dfail
tfail  = v6e − dfail
v6fail = v6e − nb7c
nbb8   = g3fail + vafail + vcfail + v6fail  ==  w27p − patb − nb7c
patb   = nbcond − tfail  (= vcp − v6e)
v6e    = dfail + tfail
派生计数 >= 0
```

+ `face0 + face1 == total` 逐项（8 个原始量 w27p/g3p/vap/vcp/dfail/v6e/patb/nb7c + 8 个派生量 g3fail/vafail/vcfail/nbcond/tfail/v6fail/nbb8/check_nbb8 = 16 项/轮）。
+ 直方图：`Σv6.total == Σv8.total == nelem.total`；`Σv6.face1 == Σv8.face1 == nelem.face1`；`Σv6.face0 == nelem.face0`；`Σw16.total == w27p`；`Σw16.face1 == w27p_1`；每桶 `f0+f1==total`；`Σv8.total == low+inrange+high`；`inrange=sum(bins4..12)`；`delta=sum(bins7..9)`；`u32.n == sum(hist)+invalid`。
+ 不变性：`u32`、`y1`、`gatesite`、`last`、`fields`、`raw_sha256` 旧==新。

### 6.3 g3thr 逐式（全部差 0）

```
g3fail = 275,300 − 275,073 = 227
vafail = 275,073 − 248,354 = 26,719
vcfail = 248,354 − 225,736 = 22,618
nbcond = 225,736 − 84,597 = 141,139
tfail  = 166,930 − 84,597 = 82,333
v6fail = 166,930 − 70,414 = 96,516
nbb8   = 227 + 26,719 + 22,618 + 96,516 = 146,080 = 275,300 − 58,806 − 70,414
patb   = 141,139 − 82,333 = 58,806 = 225,736 − 166,930
v6e    = 84,597 + 82,333 = 166,930
face0: w27p 132,995; g3fail 7; vafail 13,211; vcfail 11,212; v6fail 40,717; nbb8 65,147
face1: w27p 142,305; g3fail 220; vafail 13,508; vcfail 11,406; v6fail 55,799; nbb8 80,933
65,147 + 80,933 = 146,080
```

### 6.4 与 u240 / u243 / u244 独立数字对照

- **u243（g3thr）**：w27p 275,300 / g3p 275,073 / g3fail 227 / vap 248,354 / vcp 225,736 / nbcond 141,139 / v6e 166,930 / patb 58,806 / nb7c 70,414 / v6fail 96,516 / nbb8 146,080 / nelem 501,600 — **本次输出逐项一致**。
- **u240（v6gate）**：v6e 49,815 / nb7c 2,537 / v6fail 47,278 / g3fail 444,081 / w27p 495,684 / nelem 1,083,456 — **一致**。
- **4 轮表（BACKFILL §4.1）**：nx 834,118 / g3fail 711,344；eep 564,311 / 522,906；hc 1,196,777 / 1,142,586；v6gate 495,684 / 444,081 — **一致**。
- 高对比 w16 100–149 = **1,141,471**（旧 double count 1,630,863，BACKFILL §5 已点到）— 一致。

---

## 7. 文件与复跑

```
work/s9port/probe/v95nx/read_v95nx.py                 （修：pair/gate/hist/nelem/verdict/--from-json）
work/s9port/probe/v95nx/README_v95nx.md               （改：布局表/判读段/自测计数/产物清单）
work/s9port/probe/v95nx/NOTES.md                      （改：计数结构 pair 口径/自测/复跑）
work/s9port/probe/v95nx/SELFTEST_v95nx_pairfix.txt    （新：read 36 PASS + 34/32/21 回归）
work/s9port/probe/v95nx/sample_raw_*.bin / sample_read_*.json  （--make-samples 按修正口径重生成）
work/round11/read_v95nx_pair_fix.md                   （本文件）
work/round11/v95nx_pairfix_recompute.py               （重算 + 74×5 恒等式验证）
work/round11/v95nx_corrected/
  nx_read_60p_rec_corrected.json
  eep_v6_nx_read_60p_rec_corrected.json
  nx_read_60p_highcontrast_corrected.json
  v6gate_skip_read_60p_rec_corrected.json
  g3thr100_read_60p_rec_corrected.json
  summary.json                                        （结构化 old→new + 每轮 checks + loss budget）
```

```bash
cd work/s9port/probe/v95nx
python3 read_v95nx.py --self-test                      # 36 PASS / 0 FAIL
python3 read_v95nx.py --from-json ../../round11/g3thr100_read_60p_rec.json \
        --out ../../round11/v95nx_corrected/g3thr100_read_60p_rec_corrected.json
python3 ../../round11/v95nx_pairfix_recompute.py       # 5×74 checks, 0 fail
```

---

## 8. 边界 / 注意事项

1. **原 5 个 JSON 未改**（`work/round11/*.json` 原文保留）：它们的 `analysis.gate.total`、`gate.face0`、`gate.shares`、`verdict`、`warnings` 是**旧 `_pair` 口径**，**不要再直接引用**。请用 `v95nx_corrected/*_corrected.json` 或本报告的修正表。
2. `v6fail = v6e − nb7c` 仍是**残差**（没有 `b.ls taken` / `0x714BB8` 的直计站）；`nbb8` 同为推导。恒等式闭合 ≠ 直计（u240 §0.2）。
3. g3thr 轮 **G3 阈值已改 100**：`w16` 桶 `100–149=245,385` 现在也过 G3；不要对 g3thr 用 stock 的 `sum(bins2..4)≈g3p` 对账（本轮 g3p=245,385+29,915−227=275,073）。`W16_PASS_BUCKETS_OK` 判的是 `sum(w16 total)==w27p`。
4. `gate.shares`/`verdict.split` 的语义已改为 **占 nbb8**（README §四 阈值定义）；**loss budget 的"占 w27p"用 `gate.shares_w27p` / `verdict.split_w27p`**。两者别混。
5. 负值/双计只出现在旧读：新读 5 轮 `face0` 全部 ≥0，`nbb8` 差 0，warnings 全 0。"RMW 丢计数"无证据（u243 已排除；本次 6 个独立精确闭合再证）。
6. `verdict` 的结论变化：nx 由 `NX_MIXED` → `NX_G3_DOM`（g3fail 85.35% nbb8，已 >80%）；g3thr 的 `V6_NONZERO_MAJOR` → `V6_ZERO_MAJOR` 是**分母修正**结果（v6==0 50.32% ≥50%），不是计数变化。g3thr 的 `NX_V6_DOM` 标签成立（66.07% nbb8），但 `reasons` 里的数已整段按修正数重写。
7. `u32`、`y1`、`gatesite`、`last` 是不受 pair 影响的单列计数：修正前后逐位一致，可继续用旧 JSON 的这几块（`u32 hist/invalid`、`S78/S98`、`sa4/a10/a11`、`last`）。
8. 未跑 `build_v95nx.py`（未改构建）；站点/cave/desc 均未动；Unicorn 34、stage offline-final 32、stage_sim 21 回归复跑仍 PASS（`SELFTEST_v95nx_pairfix.txt`）。
