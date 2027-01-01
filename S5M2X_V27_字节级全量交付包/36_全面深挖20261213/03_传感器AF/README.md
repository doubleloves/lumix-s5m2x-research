# 03-sensor-af · WF05 传感器读出 / WF07 AF·AE·AWB·镜头（深挖）

> 2026-12-13｜子代理 `deep-sensor-af`（task-3）。对象：S5M2X V2.7（MC8223X），`work/compress_pr_app.bin`（sha256 前 16 `75a4946f2b762f0b`）。
> **纯离线**：只读 app / `analysis/443-data`（D）/ `analysis/443-S5M2X_V27_交付包`（P）/ `work/pdaf_verify` / eep 明文；未连相机、未跑 QEMU、未联网、未改包/镜像、未写 NAND。
> 只写本目录。等级：**◆** 字节/指令/真机直读｜**◇** 强推断｜**○** 未闭环。

## 交付物

| 文件 | 内容 |
|---|---|
| `section.md` | 正文：端到端图、24 SDM 全字段、TG 79/78/103、VdOut、map/ims、T0..T4、PD 生产者链（逐指令）、PD 使能链、AF 门/资格/779、AF Info TLV、未决、443 增补/勘误、交叉冲突、复跑 |
| `rows.csv` | **110 行 × 18 列**（严格按 `443-S5M2X_V27_交付包/05_数据/schema.md`）；◆107 / ◇1 / ○2（**◆ 97.3%**）；WF05 80 行 + WF07 30 行 |
| `relations.csv` | **44 条**「rid,subject,writer,reader,condition,evidence,confidence」写→读关系（SDM/TG/VdOut/ims/T0、PD 生产者→快照→AF、AFP B/STAT.AF/LDIV、镜头协议） |
| `graph.json` | WF05（13 节点/12 边）+ WF07（13 节点/10 边） |
| `evidence/` | `verify_all.py`（271 行原始复核）+ `verify_all.txt`；`build_outputs.py`；8 个反汇编 dump（0xA13770/0xA1DE20/0xA23B40/0xA9FD50/0x5CC650/0x205808/0x374450/0x388100/0x8A55F0 族）；PD 生产者链 BL 调用图来自全镜像扫描 |
| `qa.py` | 自检：18 列/rid 唯一/置信度枚举/◆ 占比/地址回源/**7 组独立复算**（不是读 rows 自证）/relations/graph/合规 |

## 复跑（纯离线）

```bash
python3 analysis/443-deep-data/03-sensor-af/evidence/verify_all.py   # 全量原始复核 → evidence/verify_all.txt
python3 analysis/443-deep-data/03-sensor-af/evidence/build_outputs.py # 生成 rows/relations/graph
python3 analysis/443-deep-data/03-sensor-af/qa.py                     # 自检（退出码 0=全过）
```

## 本轮新增的关键事实（详见 section.md §0）

1. **三处旧错误实测纠正**：728a h=1 集合 7 个→**10 个**（漏 0/2/3）；728a「TG23=TG7 逐字节相同」→**5 B 不同**（sha 4832e2d1 vs 6b7fd816）；09o/585/728a「tail 只有 SDM23 非 0」→**{1,12,13,23}**（585 漏 SDM12）。
2. **TG 新的哨兵别名**：TGi=78（mode24 哨兵）与 TGi=18（mode4）**共用 rec23**（0x20BD548，800/800/2002/linebase120）⇒ 新增 mode24 若沿用 idx78 会拿到 mode4 时序；`flag_a=flag_b=0xFFFC0000` 只属 mode23 四条记录。
3. **ims 描述符数组 26 项**（file 0x1DB9CB0）= 9 头组 + 14 主表（13×181+130=2483）+ 3 尾组；map 消费者 0x97A470（cap 24）→ 0x97A49C handler 逐项解码出 14 preset。
4. **PD 生产者链逐指令**：`0x8A5B80→0xA1DE20→0xA13770`（+姊妹 0x8A5D50→0xA1E1F0、DSP 0xA23B40、pattern 0xA9FD50）；**四个函数体内 0 条 MMIO 立即数，全部经 PLT 0x8DC 调外部模块** ⇒ 443「写 SRO 单元寄存器」降级为「构造 DRAM 参数块」。
5. **PD 行/间隔的静态源（新）**：44 B 请求 +0x18=IntervalH、+0x1C/+0x20=IntervalV[0]/[1]、+0x24/+0x28=h/v 回退；由两条 `tPdafPixel.IntervalH/IntervalV` 错误串实参反证；0xA1396C–0xA139A0 把 H/V 起点向上对齐到 IntervalH/V 整数倍。
6. **PD 使能链（新）**：事件码 getter 0x1589B0 → 分发 0x204DF4 `cmp #0x5E` → 0x205808 `ldrh [x20+0xBDA]` → 0x5CC650 写 begin_in+0xB64/shadow+0x998。
7. **LDIV 真机两态 A/B（新）**：LDIVIHW 0xBEA vs 0x7F0；LDIVOH[1] 3042 vs 2028；LDIVOVW 2052 vs 1376 ⇒ 给 P1/P6/H2/H3 一条「切 h=1 后 LDIVOH[1]≈6064/4160」的只读判据。
8. **静态 eep ≠ 真机活值**：静态 0x5C26=800；真机 af_thresholds.txt 里 0x0708×3、0x0320×0 ⇒ 本机活门限 F18 档。
9. **PTP AF Info 对 PD 不可判**：123 份 dump 仅 3 个唯一内容且 APS-C=FF；PDAF=0、PDAFFrame 全 0。
10. **新 SENTOP.PDW=1（两会话）**、**VdOut[9].+0x08=1（24 项中唯一）** 等小事实。

## 边界

- 真机结论只引用 P 包/`work/pdaf_verify` 的**既有只读工件**；本任务未新增真机操作。
- AFPB/STAT.AF 真机值 ○（两套只读页清单都不含 0x1600E800/0x16022000）；AFP B/STAT.AF 写者/读者链引用 729a。
- 60p PD=0 的运行期断点（652 C1–C10）不在本表闭环范围；本表只把「h、PD enable、IntervalH/V、LDIV、AFP B」这些静态/半静态层钉死。
- `af_thresholds.txt` 的 96 B 只做「值存在/不存在」断言，不做逐 u16→eep 偏移映射（○）。
