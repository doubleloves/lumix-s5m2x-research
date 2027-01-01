# 25 · ISP 命名寄存器字典（固件自带 dump 名表，13,318 条）

> 来源：app（`06_compress_pr.bin` → `compress_pr_app.bin`，36.16 MB）内固件的 **iefw dump 元数据**：
> `iefw:dump_<UNIT>` 单元头 + `{u64 addr, u64 name_ptr}` 记录，name 指向 `.rodata` 里的 `IO_*` 全路径名。
> 方法：全镜像扫 8 B 对齐 u64 → 命中 VA 区间且解出 ASCII 名 → 与相邻 8/16/24 B 的 MMIO 地址配对 → 去重 → 限定 ISP 窗口。
> 结果：**13,318 条命名寄存器 / 162 个块**，全部来自固件自身，不是外部推测。

## 1. 覆盖总表（Top 20）

| 块 | 寄存器数 | 地址范围 |
|---|---:|---|
| IO_R2Y（[0]+[1]） | 2878 | `0x16300000..0x16389340` |
| **IO_CNR** | **2124** | **`0x16400000..0x16409D58`** |
| IO_RSZ | 2035 | `0x16420000..0x16432818` |
| IO_PRO.STAT.AF[0] | 513 | `0x16022004..0x16022D5C` |
| IO_PRO.STAT.AF[1] | 513 | `0x16024004..0x16024D5C` |
| IO_PRO.SEN.SDC[0..13] | 117×14 = 1638 | `0x16007800 + ch*0x800` |
| IO_PRO.SEN.PHYCTL | 113 | `0x16000400..0x160006F8` |
| IO_PRO.SEN.SENTOP | 108 | `0x16000000..0x1600026C` |
| IO_PRO.SEN.LVDS[0..3] | 95×4 | `0x16000C00 + ch*0x200` |
| IO_PRO.SEN.PTG | 55 | `0x1600FF00..0x1600FFFC` |
| IO_PRO.SEN.SLVS[0..3] | 49×4 | `0x16001400 + ch*0x400` |
| IO_PRO.SEN.LNR[0..7] | 49×8 | `0x16003800 + ch*0x100` |
| IO_PRO.SEN.LDIV[0..3] | 42×4 | `0x16003000 + ch*0x200` |
| IO_PRO.SEN.FSHD[0..2] | 43×3 | `0x1600EC00 + ch*0x200` |
| IO_PRO.SEN.MIPID[0..3] | 19×4 | `0x16002400 + ch*0x100` |
| IO_PRO.SEN.MONI[0..3] | 18×4 | `0x16002C00 + ch*0x100` |
| IO_PRO.SEN.OBD0..7 | 18×12 | `0x16004000..0x160057B8` |
| IO_PRO.SEN.OBT0..7 | 17×16 | `0x16005800..0x160067FC` |
| IO_PRO.SEN.PWCH[0..7] | 21×8 | `0x16007000 + ch*0x100` |
| IO_PRO.SEN.P2M[0..7] | 16×8 | `0x16006800 + ch*0x100` |
| IO_PRO.SEN.PRCH[0..8] | 21×9 | `0x1600F500 + ch*0x100` |
| IO_PRO.STAT.AEAWB[0..3] | 49×4 | `0x16026000 + ch*0x100` |
| IO_PRO.STAT.HIST[0..3] | 24×4 | `0x16026600 + ch*0x100` |
| IO_PRO.STAT.FLCK[0..1] | 23×2 | `0x16026400/0x16026500` |
| IO_PRO.STAT.PG | 7 | `0x16027018` 附近 |
| IO_PRO.STAT.LBUF[0..2] | 6×3 | `0x16020100 + ch*0x100` |
| IO_PRO.SEN.AFPB[0..3] | 6×4 | `0x1600E800 + ch*0x100` |
| IO_PRO.SEN.LRSB | 7 | `0x1600FE00..0x1600FE18` |
| IO_PRO.SEN.LINKMG[0..1] | 3×2 | `0x16002A00/0x16002B00` |
| IO_PRO.SEN.M2P[0..2] | 8×3 | `0x1600F200 + ch*0x100` |
| IO_PRO.SEN.SG[0..3] | 23×4 | `0x16000800 + ch*0x100` |

完整 162 块：`blocks.csv`；逐条 13,318 条：`registers_clean.csv`（列 `addr,name`）。

## 2. 本轮新增的块（之前 atlas 里没有）

| 块 | 地址 | 意义 |
|---|---|---|
| **IO_CNR** | `0x16400000` | **CNR（色度降噪）块基址首次确认**，2124 个命名寄存器 |
| **IO_PRO.SEN.SDC[0..13]** | `0x16007800 + ch*0x800` | 14 通道 SDC（sensor data converter），117 regs/通道 |
| IO_PRO.SEN.OBD0..7 | `0x16004000` 起 | 8×OBD0 + 4×OBD1..7，18 regs/通道 |
| IO_PRO.SEN.OBT0..7 | `0x16005800` 起 | 8×OBT0 + 8×OBT1..7，17 regs/通道 |
| IO_PRO.SEN.P2M[0..7] | `0x16006800` | 8 通道并行转 MIPI |
| IO_PRO.SEN.PWCH[0..7] | `0x16007000` | 8 通道像素宽通道 |
| IO_PRO.SEN.PRCH[0..8] | `0x1600F500` | 9 通道 |
| IO_PRO.SEN.PTG | `0x1600FF00` | 图案生成（pattern generator） |
| IO_PRO.SEN.FSHD[0..2] | `0x1600EC00` | 阴影/镜头阴影表通道，43 regs |
| IO_PRO.SEN.AFPB[0..3] | `0x1600E800` | AF 像素块（PDAF 相关） |
| IO_PRO.SEN.LRSB | `0x1600FE00` | 7 regs |
| IO_PRO.SEN.LINKMG[0..1] | `0x16002A00` | 链路管理 |
| **IO_PRO.STAT.AF[0/1]** | `0x16022000/0x16024000` | **AF 统计块，各 513 个命名寄存器**（之前只有名字没地址） |
| **IO_PRO.STAT.AEAWB[0..3]** | `0x16026000 + ch*0x100` | AE/AWB 统计，49 regs/通道 |
| IO_PRO.STAT.HIST[0..3] | `0x16026600 + ch*0x100` | 直方图 |
| IO_PRO.STAT.FLCK[0/1] | `0x16026400/0x16026500` | 闪烁检测 |
| IO_PRO.STAT.LBUF[0..2] | `0x16020100 + ch*0x100` | 亮度缓冲 |

> 这批发现把「AF 统计寄存器」「AE/AWB 统计寄存器」「CNR 块」从“只有名字/只有概念”推进到“有基址 + 有逐寄存器名”。

## 3. 与之前结论的一致性

- `0x16000400` = CE PHY → 名表里是 `IO_PRO.SEN.PHYCTL`（113 regs），**一致**；
- `0x16000000` = SENTOP（108 regs），之前叫“CE/MONI 父块”，现精确为 **SEN.SENTOP**；
- `0x16000C00 + ch*0x200` = LVDS[0..3]，**一致**；
- `0x16001400 + ch*0x400` = SLVS[0..3]，**一致**；
- `0x16002400 + ch*0x100` = MIPID[0..3]，**一致**；
- `0x16002800 + ch*0x100` = MPIMBRD[0..1]，**一致**；
- `0x16003000 + ch*0x200` = LDIV[0..3]，**一致**；
- `0x16003800 + ch*0x100` = LNR[0..7]，**一致**；
- `0x16002C00 + ch*0x100` = MONI[0..3]，**一致**。

⇒ 上一轮的 16 页归属**全部被固件名表复核通过**，没有需要推翻的。

## 4. 用法

### 4.1 查某个地址是什么寄存器

```powershell
python -c "import csv;[print(r['addr'],r['name']) for r in csv.DictReader(open(r'analysis/443-data/25-isp-registers/registers_clean.csv',encoding='utf-8-sig')) if r['addr']=='0x16022004']"
```

### 4.2 真机读一组块（只读）

```powershell
# 例：AF 统计块前 16 个寄存器（4 B 试探）
python work/ctl/lumixctl.py snap --addr 0x16022004 --len 64

# 例：CNR 块首页
python work/ctl/lumixctl.py page --addr 0x16400000 --out work/realread/cnr/page_16400000.bin
```

### 4.3 与 443 master 对齐

- 本字典是“寄存器级全量”，master 只收录**块级摘要 + 关键寄存器**，避免 8022 行被 13k 行淹没；
- 需要把某条寄存器升为 master 行时：取 `addr/name`，补 `meaning/evidence`，写进对应 `rows.csv` 再 build。

## 5. 局限与注意事项

1. **名字是固件作者起的**，等于“寄存器名”，不等于“位域语义”；位域仍需反汇编确认；
2. 少数条目可能因 8 B 对齐/字面量池相邻而配错（估 <1%）；可疑条目用 `registers.csv` 的 `slot` 回查；
3. `IO_PRO.SEN.SENTOP` 等以 `0x16000000` 为基的块，`addr=0x16000000` 是组头记录，已从 clean 里剔除；
4. 本字典**不含 B2B/B2R/LTM** 的逐寄存器名（那三块用“单元函数 + 地址算式”，见 `19_主ISP`）；B2B 559/B2R 176/LTM 217 已由子代理统计，未进本 CSV；
5. 编码器（MCE/RCM/VCL）不在这张表里 —— 在 postboot3 的 VCL 固件侧（另一个任务）。

## 6. 复现

```powershell
python work/ispreg/extract_registers.py   # -> registers.csv（原始 13,348）
python work/ispreg/clean_regs.py          # -> registers_clean.csv + blocks.csv（13,318 / 162 块）
```

## 7. 合规

纯静态只读；未启动模拟器、未上机、未上传；无密钥/S9/序列号/公网 IP。
