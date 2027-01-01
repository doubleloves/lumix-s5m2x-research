# NAND_RAW_READER v6 — 独立审查报告（修复前记录）

> **归档位置**：本图为历史硬件问题清单，后续固件/上位机又有修订。现行范围与已确认冲突见 [救砖系列入口](../README.md)。

> **状态说明**：这是修复前的独立审查记录，仅供追溯。硬件两项闭环已修复、L2 GND 已补、Gerber/审计已重出，见 [FIX_REPORT](../NAND_RAW_READER_v6/FIX_REPORT-2026-12-26.md)。用户随后把范围收窄为“只确认硬件，固件另行重写”，因此本报告中的固件/上位机章节问题不作为当前硬件验收；其中一处单位说明有误：`nand_wait_ready(uint32_t timeout_us)` 的 `5000000`/`1000000` 分别是 **5 s / 1 s**（不是 5 ms/1 ms）。当前状态以 [`NAND_RAW_READER_v6/README-v6.md`](../NAND_RAW_READER_v6/README-v6.md) 与 `v6_final_audit.json` 为准。

- **审查日期**：2026-12-26
- **对象**：`<workdir>/pcb/NAND_RAW_READER_v6/`（01–06 目录、两份总说明；并对照父目录中的 `NAND_RAW_READER_v6_delivery.zip` 原布局）
- **方法**：逐文件盘点；重新解析 `.epcb2` / `.esch2` / `v6_routed.json`；独立复算几何、连通性、间距、长度、环路、铺铜面积；解包 Gerber 复核；读固件/上位机源码，在 `/tmp` 副本做方向感知模拟、截断文件恢复等测试；没有改动项目的设计文件。
- **总评**：**当前包不建议直接投板，也不建议把现有 UF2 当作可用的 v6 固件。** 用户截图标出的两处确实是**同网自闭环/重复铜**；另外独立发现固件总线方向、恢复工具文件长度校验等阻断级问题。

---

## 0. 先回答红框：这两处是什么，为什么会出现

你圈出的两处不是普通的 45° 等长蛇形，而是**同一网络内多了并行路径后形成的闭合铜环**。

| 网络 | 实际独立闭环周长 | 闭环范围（mil） | 同网重复铜长度 | 涉及的走线 |
|---|---:|---|---:|---|
| `NAND_RE_N` | **304.57 mil** | (1265,400) → (1358,514) | **813.51 mil** | track[107] 主路 + track[112] R19 上拉支路 |
| `NAND_WE_N` | **746.21 mil** | (1265,1400) → (1500,1124) | **34.14 mil** | track[106] 主路 + track[111] R18 上拉支路 |

> 口径说明：把同网所有几何交点拆开、合并完全重合的铜以后，独立闭环是 **304.6 / 746.2 mil**。如果把“两条路线的全长”直接相加，会得到约 1170 / 757.5 mil；其中大段是重合铜（重复绘制），不能当作额外的环路面积。用哪一种算法，两处都是实际存在的同网闭环。

![两处闭环标注](NAND_RAW_READER_v6_REVIEW_loops_2026-12-26.png)

- **上面红框**：`NAND_RE_N`。从串联电阻后的 via `(1265,400)` 出发，主路与 R19 上拉支路各走了一条不同的路径，到 `(1358,514)` 再次汇合；两条路还一路重画到 `(1664,820)`、`(1830,1032)` 一带。上面框里的 D1 等长 U 形是**单线回折，拓扑正常**，不是这个闭环；错的是同框的 RE_N 多路径。
- **下面红框**：`NAND_WE_N`。从 via `(1265,1400)` 到 `(1500,1124)`，主路与 R18 上拉支路形成两条并行路径，围成闭合环。
- D0–D7 的等长蛇形本身没有环路（cycle rank=0），是有意的等长结构。**不要把这两处闭环与等长 U 形混为一谈。**

### 为什么会出现

1. **布线器的同网避让规则放行了它。** `route_astar.py:42-44`、`57-58` 把“已有铜皮属于同一 net”时直接 `continue`，不作为障碍。主路先布好之后，给 R18/R19 上拉支路做 A* 时，最短路会直接钻进已有主路、与主路叠着走，并在另外的点再次分叉/汇合，于是产生闭环和重复铜。
2. **后续清理脚本没有检查拓扑。** `v6_make_audit.py:42` 和 `:67` 在间距统计里明确跳过同网；它只验证连通性/间距/长度，没有验证“每个信号网应是一棵无环树、没有同网重叠段”。“长度”还把所有重复铜一起相加，所以 `control_lens_mil` 里 `NAND_RE_N=3330.4`、`NAND_WE_N=1874.7` 是被重复铜灌水的数字。
3. **DRC 0 不覆盖这个问题。** 同网重叠不构成不同网络之间的间距违例，客户 DRC/netcheck 都只会看到“仍然连通”，所以通过并不矛盾。
4. **线索其实已经出现过。** `v6_build_final.json` 的 `D012=2` 正好在 `NAND_WE_N @ (1265,1400)` 与 `NAND_RE_N @ (1265,400)`——就是这两个闭环的起点。`v6_make_audit.py:153` 把它解释成“pull-up branch meeting series-resistor via pad，被 via 铜环覆盖”，这不是误报，而是环路拓扑的早期信号，被人工放过了。
5. **5 mm 右移和 EDA/Gerber 导出只做了坐标平移，没有改变拓扑。** 我解析最终 `PCB1.epcb2` 的 L2：1399 条 LINE、77 个 VIA，和 `v6_routed.json` 完全一致；最终 `Gerber_BottomLayer.GBL` 也是同 1399 条线段、同 1373 个顶点/12 个连通块/同样的环。**即最终 Gerber 也带着这两个环**，不是历史稿或截图伪影。

### 修复方法

- 重路由 `NAND_RE_N` 的 R19 上拉支路与 `NAND_WE_N` 的 R18 上拉支路：只在主路上**一个点**接入（例如 U2 侧 BGA via 或串联电阻后的 via），不要沿主路走一段再回来；删除所有同网共线重复段。
  - 不能只删掉整根 `track[112]`/`track[111]`，它们同时负责把 R19/R18 的 10k 上拉接到 NAND 网络；要保留“R19/R18 → 单点 T 接”的连通。
- 在 `v6_make_audit.py` 加拓扑检查：对同网全部线段做交点拆分、重合段合并，要求每个点对点信号网的 `cycle rank = 0`、无同网共线重叠、没有多余度 >2 的意外汇合（明确的 T 接除外）。
- 改完走完整链：重布 → 重新铺 L15/L16 → 客户端 DRC → 重新导出 Gerber → 重算审计/哈希。**不要在当前 Gerber 上手工改线，也不要继续使用当前 `v6_final_audit.json` 的结论。**
- 修改后重新计算 `control_lens_mil` 和总走线长度；当前数字包含重复铜。

---

## 1. 其他必须先修的问题（P0）

### 1.1 固件：命令/地址阶段数据总线从未切为输出 —— 当前固件无法完成任何 NAND 读写

- `nand_init()` 把 8 个 D 脚设成 `GPIO_IN`（`nand.c:69-79`）。
- `bus_output()` 全文件只在 `nand_program_page_raw()` 的数据阶段出现一次（`nand.c:139`）。`cmd()` / `addr()` 调用的 `latch()` 只 `gpio_put()` 写 SIO 输出锁存，**不会改变 GPIO 方向**。
- 因此 `reset(FFh)`、`ID(90h)`、`read(00h→30h)`、`status(70h)`、`erase(60h→D0h)` 的命令/地址从未真正驱动到总线上；`program` 的 `80h` 和地址同样没有驱动。RP2040 SDK 的 `gpio_put()` 只改输出值，方向寄存器由 `gpio_set_dir()` 单独控制，这不是推测。
- **为什么 24/24 没发现**：`host_test.c:59-72` 的模拟器 `gpio_put()` 完全忽略 `gdir`，`busval()` 也只看 `glevel`；输入态被当成了驱动成功。我把模拟器改成仅 `GPIO_OUT` 才驱动焊盘后，ID 读回 `FF FF FF FF FF`、DIAG `flags=0x84`，24 项中 7–8 项失败；在 6 个 NAND 入口补 `bus_output()` 后恢复 24/24。
- 随包 UF2 是这个有缺陷的源码编出来的（用 Arm GNU 15.3 + pico-sdk 2.3.1 重建后，与随包 `nand_reader_v6_pico.uf2` 只差固件日期 1 字节）。
- **修法**：在 `cmd()`（或所有命令入口）先 `bus_output()`；`addr()` 也要输出；读数据 / 读 status 前切回 `bus_input()`，并且 `0x30h` 发出后不要继续驱动 D 脚。与此同时让 host test 严格判断方向，增加“命令/地址只在 OUT 态产生”的断言。修完再重新编译两个 UF2。
- 这不是“真 NAND 尚未测”的普通遗留，而是按源码在真芯片上 ID 都读不出来的**确定性阻断**；必须先修掉 24/24 的假阳性。

### 1.2 上位机 `restore` 不校验输入文件长度 —— 截断文件会先擦好块，然后返回成功

- `nandtool.py:207-221` 的 `restore()` 在擦除任何块前不检查文件大小；`f.read(page_raw)` 在 EOF 时返回 `b''` 或短页，仍发 `CMD_PROGRAM`（长度 `len(data)`）。
- 固件对 `CMD_PROGRAM` 只查 `len > dlen`，允许 `len == dlen == 0`，`nand_program_page_raw()` 会发 80h→地址→0 字节→10h。
- 我在 FakeNAND 上复现：给 `restore()` 一个 100 B 文件，它擦掉好块、写前 100 B、其余页变 FF，然后 `restore` 返回 `True` 并打印 `100%`。空文件会擦光所有好块并成功。
- **修法**：在任何 erase 前用 `os.stat` 校验 `blocks × ppb × page_raw` 必须精确相等；每块读取必须恰好 2176 B，短读立即中止且不擦除；固件 `CMD_PROGRAM` 拒绝 `len==0` 或 `len!=dlen`；结束报告真实擦/写/跳过数量。
- 相关但较轻：`verify()` 不检查文件尾部多余字节（加 21 B 垃圾仍返回 `VERIFY OK`）；`dump/verify` 要检查每页响应长度与总大小；`restore` 不会自动 verify，写后 WP 也不会自动关闭。

### 1.3 v6 包里的接线表还是旧 v3/v5 映射 —— 照正文接会错线

- `PICO_TEST.md:72-90` 的“B 档：把 NAND 接到 Pico”表格仍是 `GP0→I/O0 … GP14→WP`；v6 实际是 `GP0=WP_CTL, GP1=ALE, GP2=RE_N, GP3=D0 … GP14=D7`（`nand.h:26-33`）。虽顶部有“v6 请勿照此接线”提醒，但**没有 v6 的替代表**，读者照正文操作就会接错。
- `05_固件_firmware/README.md:31-42` 的引脚表同样仍是旧映射；`protocol.md:47` 的 `CMD_LOOP` 说明、`:80` 的“拉 GPIO14”也是旧映射；`protocol.md:74` 还把 Zero 的 WS2812 写成 GP25（应为 GP16）。
- `CMD_LOOP` 仍硬编码“驱动 GP0..6、读 GP8..14”。在 v6 上 GP0..6 分别是 WP/ALE/RE/D0/D1/D2/CLE，GP8..14 是 CE/D4/WE/D5/D6/RYBY/D7，不能当 NAND 回环；若已焊 U2，按旧说明飞线还可能把 GP0 与 GP8、GP2 与 GP10 同时对驱。**v6 应禁用 `CMD_LOOP`，另写 v6 专用测试或至少把接线表换掉。**
- 结论：本包目前**没有一份可直接照做的 v6 真机接线/上电步骤**；这是首次上板前必须先补的文档。

---

## 2. 高优先级问题（P1）

### 2.1 写保护检查是“假阳性”，且坏块判定不符合手册

- `nand_wp_get()`（`nand.c:149-150`）读的是固件自己驱动的 GP0，不是 NAND 的 WP#。JP1 未插时 `wp on` 仍把 GP0 拉高，`CMD_ERASE`/`CMD_PROGRAM` 会通过软件的 `ST_PROTECTED` 检查；实际 WP# 仍被 R22 拉低，芯片不执行写，但 `rdy && !(s & 0x01)` 可能得出 `ST_OK`。**软件层写保护存在假阳性**。
  - 修：program/erase 后读 70h 状态必须检查 `I/O8`（bit7）=1“Not Protected”，否则回 `ST_PROTECTED`；`CMD_WP on` 后同样读状态确认，不能拿 GP0 电平代替 NAND WP#。
- `nandtool.py:161-167` 把 `spare[0] != 0xFF` 当坏块。手册 Application Note 13（p.60）写的是：坏块标记位于整页 spare 的某一列，读出的该列**为 0x00**才是坏块。原机 OOB 里常存 BCH8 ECC/FTL 元数据，合法非 FF 值会被误判为坏块；实测全好块 `spare[0]=0x5A` 时 `bad_blocks()` 返回全部 8 块、`restore()` 跳过全部块却仍返回 True。
  - 修：按手册用 `==0x00` 判断，最好结合同一坏块多页/原始 dump 坏块表；`erase` 不允许擦坏块；`restore` 报告实际跳过数量，全跳过应报错。
- `CMD_ERASE` 没有坏块保护（`main.c:241-250`）；`erase 3` 在 FakeNAND 上把坏块标记擦成 FF。坏块标记应始终保留。
- 写操作前没有强制 ID 验证或确认：`NandTool.__init__` 只查 INFO；伪造 ID 全 00 后 `restore` 仍执行；无 NAND 时 INFO 仍成功（固件常量），`dump` 可“成功”读出一堆浮空值。写前应强制 `id == 98 DA 90 15 76`、INFO 符合预期、显式 `--yes`/目标摘要。
- 现有测试只覆盖 happy path：`--blocks -1` 可得到空文件并报成功；`--blocks 0` 反而变全片；`wp` 只要不是精确 `"on"` 就发 0（`wp ON` 会关闭 WP）。这些参数校验应补。

### 2.2 首次制板的信号完整性风险（不是已证实失效，但应改）

- 层序是 `L1 Top → L15 GND → L16 3V3 → L2 Bottom`。**L2 的相邻参考面是 L16 的 3V3，而不是 GND**；L16 又被 D3/D5/D6/D7 四条内层线切出三块大槽（孔面积约 41.0 / 21.0 / 24.2 mm²）。独立采样复算：L2 总长 15710.3 mil 中约 **10.0%** 直接跨在大槽上；`NAND_RYBY_N` 约 43.6%、`NAND_D2` 26.4%、`NAND_RE_N` 11.8%。`NAND_RYBY_N` 是开漏 + 10k 上拉，上升沿本就慢；跨槽再加上拉偏弱，首板应示波器确认边沿/抖动。
  - 建议：补回原计划里的 bottom GND 铺铜（原 `v6_plan.md` 有、最终被删），或在槽附近加 GND↔3V3 缝合过孔/局部去耦，至少把 RYBY 和 D2 的长跨槽段改走安全层；投板前做 SI 评估。
- **去耦离 U2 太远**：C1–C5 全在 x≈2050；最近 3V3 via 到 H5 约 251 mil（6.4mm），最近电容到 H5 约 294 mil（7.5mm），U2 的两个 VCC 球旁没有 100nF。建议在 U2 两个 VCC 球旁各放 1×100nF（可放 L2 底面），另在 3V3 附近补 1×10µF；现有 5 个留作 bulk。当前 10µF 为 6.3V X5R，3.3V 直流偏压会掉容，建议换 10V 档。
- **33Ω 串联电阻不再“紧靠” U1**：`MCU_*` 每根直线 308.84 mil（7.85mm），到 R1–R15 才转 `NAND_*`；README 说“仍是 100mil”只是 y 行距，不是水平长度。为保留 5.84mm 手焊间距，可把 R1–R15 尽量左移（在满足手焊间距前提下），把源端段缩到 100–200mil；否则接受并测边沿。
- `R16` 为 `NAND_RYBY_N` 的 10k 上拉；在 50pF、10k 下上升沿约亚微秒量级。手册应用曲线建议约 1k–4.7k，可评估 **2.2k–4.7k** 并实测 Ready 判定裕量；R17–R22 的 10k 合理。
- L2 通过 77 个 via 上下层转换，但没有专门的 GND 缝合/回流过孔；与上面的 3V3 参考面问题合并处理。

### 2.3 审计数字/复现链有错或过期

- **铺铜面积被高估约 0.8pp**：`v6_pour_area.py:28` 把角度又 `math.radians(ang)/10`（180°圆弧只采 2 点），孔面积被低估。按修正的圆弧采样重算：GND **约 2734 mm² / 93.4%**、3V3 **约 2653 mm² / 90.6%**（不是 2756.3/94.2%、2673.4/91.4%）；定性结论（L15 1 fill 无信号、L16 1 fill 仅 4 条数据线）仍成立。请改脚本、改 `v6_final_audit.json` 和所有引用处。
- **编号目录的文档路径整体不匹配**：文档按旧 delivery zip 的 `hardware/`、`manufacturing_v6/`、`firmware/`、`pc_tool/`、`v6_shots/` 写；实际目录是 01–06 编号。文档里的 26 个路径 token 在编号目录下 0/26 存在，按旧布局解压则大多存在。所有脚本（`v6_make_audit.py:11`、`v6_postpour_state.py:8`、`v6_render_layers.py:8-9` 等）在编号目录直接 `FileNotFoundError`。**最快做法：以父目录 `NAND_RAW_READER_v6_delivery.zip` 的解压根作为正式交付根**（实测 `python3 hardware/v6_make_audit.py` 可逐字节复现原 `v6_final_audit.json`），或者在编号目录加映射并批量改 8 篇 MD 和所有脚本相对路径。
- **最终布线脚本不在交付包**：HANDOFF:92 指 `/tmp/v6_opt_route.py`、`/tmp/v6_opt_finish.py`；两者硬编码 `/Users/.../hardware`、读 `/tmp/v6_noL15_default_2116.json`，仍是右移前 1960 宽版本。交付的 `v6_router.py` 是旧 v4 路由（1960 宽，CLEAR=6，仍会画 3V3/GND 走线树），`route_astar.py` 还把 layer15/16 的 3V3/GND 语义写反。可复现的只有“审计数字”，**无法从包内从 geometry 重生成最终 2160 宽布线**。应补最终路由脚本与中间输入，或明确声明不可复现。
- **“所有文件 sha256”不实**：`v6_final_audit.json` 只有 19 条（61 个交付文件中的 42 个没纳入），且键名混用相对 `hardware/` 的裸名和带前缀名；19 条本身内容都对。编号目录里还新出现过 `.DS_Store`/`__pycache__`（审查时我清掉了自己生成的缓存，不代表原包干净）。
- **旧计划稿仍混在正式包**：`v6_plan.md` 和 `03_预览图_preview/v6_plan.png` 写的是 GND 89.1%/3V3 78.5%、D0–D7 等长 1100.0mil、旧层叠 L2/L3/L4；和最终状态（93.4/90.6、986.6–1036.0、L15/L16）冲突。虽 `v6_plan.md:3` 有“以 notes/audit 为准”，但图最容易被当成现状。建议删除或改名 `ARCHIVE`。
- **3W 的统计口径要写清**：<18mil 只剩 21 对是 **track–track** 口径；NAND track↔via 还有约 20 对 11.3mil，track↔pad 约 21 对 11.4mil，via↔pad 约 20 对 6.39mil（均高于 5mil DRC 规则，不是违例）。不能写成“所有铜间距都只剩 21 对”。
- 手焊间距 5.75/6.49mm 数字口径不清：按铜焊盘边是 **5.84mm(229.96mil)/6.58mm(259.11mil)**；按阻焊开窗约 5.74/6.53mm。请注明“焊盘铜边”还是“开窗边”，并统一引用值。
- `v6_notes.md` 的“2099 个 45° 拐角”只按 40–50° 窗口统计；复算为 2113 个拐点中 2099 个 45°±1°、另 13 个微折，最大转向 46.1°，**0 个 ≥90°**。结论对，但“全部 45°”措辞不严谨。

### 2.4 制造 / BOM / DFM 问题

- **没有可直接配套 `CPL_smt.csv` 的 33 位号 SMT BOM**。唯一采购表 `ORDER_BOM.csv` 有 13 行、Qty 合计 37：包含 `JP1-CAP`（不是 PCB 位号）、JP1、U1、U2；R1–R15 等还是区间写法，且没有 Footprint 列。直接上传会出现 BOM↔CPL 位号不匹配（多 4 行）。应为 JLC 另出**展开的 33 行 SMT BOM**（含 Value/Footprint/LCSC，位号逐个列出），把 U1/U2/JP1 单独列手焊清单。
- 6 个“EDA 导出 CSV”实际多为 **Tab 分隔**（`BOM_eda.csv`、`BOM_utf8.csv`、`CPL_*`）；`ORDER_BOM.csv` 才是真逗号 CSV。若按 .csv 交给 JLC，可能解析失败。建议改真 CSV 或扩展名 `.tsv`；并去掉内容重复的 `_eda/_utf8` 副本或注明用途。
- **U1 没有 pin 1/方向丝印**：U1 footprint 只有 40 pads + 轮廓，没有顶层丝印；`U1` designator 还倒置在底边。2×20 手焊时板面无法判向。建议在 U1 加明显 pin1 三角/“1”丝印，并和外框对应。
- LED 阴极丝印竖线落在 pad2 的阻焊开窗内，JLC 丝印避让可能裁掉阴极标记；另外 LCSC 的 XL-1608 规格书是 pin2=+、pin1=−，本设计 symbol 定义 pin1=A、pin2=K，**物理连接正确但按规格书脚号核对容易误判反接**。建议按“阴极丝印/实物缺角”核对，MOQ 不贴反。
- R16–R19 的位号丝印超板框约 0.282mm，会被裁掉顶部；建议挪回板内。
- U2 BGA 的 paste 是 **0.4mm 1:1**（0.8mm pitch、67 个开窗），JLC 需确认 0.12mm 钢网能否稳定；可考虑缩到 0.30–0.35mm。另 `Drill_PTH_Through.DRL` 已含 77 个 via，`Drill_PTH_Through_Via.DRL` 又重复 77 个，按文件简单相加是 156 孔；请在 Gerber 预览确认 CAM 去重。
- `FlyingProbeTesting.json` 把 `NAND_RYBY_N` 导成 `NET_1`、JP1 两个 pin 各重复两条（177 vs 175）；不影响 Gerber，但不要用于 BOM/点数，建议重导。
- 无安装孔/NPTH、无复位键/BOOT/SWD 测试点；USB-C 本体按参考板数据可能伸出模块约 0.9mm，而载板底边到模块仅约 0.22mm，插头可能顶板，请用实物核对或底边再让 1–2mm。建议至少留 RUN/3V3/GND/WP/RYBY 测试焊盘。
- `U1` 合宙核心板 pinout 无法在包内独立外证（只有自述 user-provided iBOM）；使用前请以实物和官方 iBOM 再核一遍 U1 pin1 方向与 3V3 输出能力。载板 U1.37(3V3_EN)/39/40 等按参考板资料 NC 合理。

### 2.5 固件/协议的其余健壮性问题

- **tWB 无显式等待**：手册 p.5 `tWB max 100ns`（WE↑→Busy）。`nand.c` 在 `0x30h/0xD0h/0x10h/0xFFh` 后立即轮询 RY/BY。当前 125MHz -O3 的随包构建反汇编显示第一次读之前已有约 300ns 指令，**发布 UF2 大概率侥幸满足**；但这是编译器巧合，不是设计保证。应显式 `d_ns(150)`（或先等 busy→ready）。`nand_wait_ready(uint32_t timeout_us)` 的单位是微秒：`5000000`/`1000000` 分别为 5 s / 1 s，实际余量很大（原注释误写成 5 ms / 1 ms，此处已更正）。`nand_reset` 丢弃 wait 返回值，`CMD_RESET` 永远回 OK；erase/program 超时也回 ST_ERR 而不是 ST_TIMEOUT。
- **初始化毛刺**：`nand_init()` 先 `gpio_init`（输出锁存清零）再 `gpio_set_dir(OUT)`，CE#/WE#/RE# 会短暂被拉低，之后才拉高。应 `gpio_init → gpio_put(安全电平) → gpio_set_dir(OUT)`。
- **协议状态机无帧超时/重同步**：`main.c:295-325` 在字节超时后只继续，不清 `state/argpos/datapos`；arglen>16/dlen>4096 或残缺帧会把下一次合法帧吞掉（实测 `A5 01 00` 后接 PING，0 响应）。建议字节/帧空闲超时复位状态、断 USB 复位、非法长度回 BADPARAM、主机侧 flush/重同步。
- **主机串口无重同步/总超时/长度校验**：坏头/迟到响应可能被下一请求当作当前响应，`request()` 不按 `5A cmd` 搜帧，`_read()` 是每次 5s 而非总 deadline，未校验 payload 长度符合命令预期。建议加 seq 或 generation、stale 输入 flush、按命令校验长度。
- 上位机 `--blocks` 无范围校验，`--blocks -1` 会得到空 dump 并成功；`readpage LEN=0` 被 `length or page_raw` 变成读整页；`wp` 参数不严格。要补参数校验。
- ECC 仍是已知空白（每 512B 要 BCH8）：`dump --double`/`verify` 只能证明两次读取一致，不能纠正/发现稳定 bit error；改明文后必须根据原机 ECC/OOB 布局重算，当前工具不能做。继续只做 raw 原样备份/恢复，写前要明确。

---

## 3. 已核实正常 / 不用改的部分

- **电气网表与关键引脚**：36 parts / 175 pads / 115 connected / 39 nets；U2 BGA67 的 I/O1–I/O8 对应 D0–D7、ALE/CE/CLE/RE/WE/WP/RYBY、G7/H5=VCC、B4/J2/J7=VSS 与数据手册一致（非镜像）；U1 的 GP0–GP14 与 `nand.h`、README、协议表一致；GP16/17/18 接绿/黄/红 LED；33Ω 串联、R16–R19 上拉、R20/R21 下拉、R15→JP1→WP#+R22 下拉都正确。
- **物理连通**：把 pads/vias/tracks/pours 并查集后，39 网各为单一铜岛；`NAND_WP_N` 与 `WP_SW` 的分岛正是 JP1 跳线正常断开，不是开路。无漏接的 U2 VCC/VSS，无跨网短路。
- **关键布线与等长**：D0–D7 长度 1036.0/986.6/1035.7/1036.0/1036.0/1036.0/1036.0/1036.0 mil，max−min=49.4；121 polylines/2234 段/77 vias，L1 99 / L2 18 / L16 4 / L15 0；**线-线** <18mil 的只有顶层 21 对 U2 dogbone 16.3mil；0 个 ≥90° 转角（最大转向 46.1°）。这些数字不受上面两处闭环以外的错误影响（D0–D7 无环）。
- **平面**：L15 GND 1 fill、0 信号；L16 3V3 1 fill、仅 D3/D5/D6/D7 4 条线；`keepIsland=false`；每层只有 1 fill。正确修正采样后覆盖率为约 93.4% / 90.6%，仍属“单块连续铜”。
- **制板文件与封装**：最终 EDA 的 2234 LINE/77 VIA 与 `v6_routed.json` 完全一致；Gerber 的 175 pad、77 via、2 个 1.016mm JP1 孔、板框 54.864×53.34mm、L1/L2/L16/G1/G2 段数都与 EDA 对上；CPL 36/33 位号、Mid X/Y/Rotation 与 EDA 一致，无旋转/面别错误；所有 11 个 LCSC 号/MPN 匹配；未发现电源/地平面遗漏或跨网短路。
- **普通自测**：原 `host_test/run.sh` 24/24 通过，`nandtool.py selftest` 通过，重建 pico 固件 0 warning —— 但这些只证明“现有模拟器里的逻辑”，**不证明 NAND 总线方向、tWB 或真机**，见 §1.1/§2.5。

---

## 4. 建议的修复顺序

1. **先改布线**：重路由 RE_N / WE_N 上拉支路；清理同网重复铜；加拓扑 cycle/overlap 检查；重铺、重 DRC、重导出、重审计。当前 Gerber 不要发板。
2. **修固件**：数据总线命令/地址阶段 `bus_output()`；补 tWB；让 host test 校验方向；重建两个 UF2；在有逻辑分析仪/真 NAND 之前不要相信 “24/24”。
3. **修上位机恢复安全**：强制文件长度/几何/ID 预检、写前确认、禁止 0 长度 program，写后自动 verify 并报告；不改坏块标记。
4. **修 WP 和坏块逻辑**：读 status bit7，按手册用 0x00 判坏块，erase 保护坏块。
5. **修文档/可复现性**：补 v6 专用接线和 bring-up 表；编号目录路径统一；把最终路由脚本和输入纳入包；修 `v6_pour_area.py`、面积数字、5.84/6.58mm 口径；归档旧 plan/旧图。
6. **优化 SI/DFM**：L2 参考面/底部 GND 铺铜、局部去耦、R16 阻值、串联电阻位置、U1 pin1/LED 丝印、BOM 展开与 TSV。
7. **真机验证**：先只读 → `id` → `diag` → `readpage` → `dump --double` → `verify` → 只在有备份和跳线帽条件下做写入测试。

---

## 5. 复核边界

- 没有重开 EasyEDA 客户端重跑 client DRC；`v6_client_drc.json`、`v6_sch_drc.json` 和 `v6_build_final.json` 是读取已有结果 + 独立几何复算；可能存在未暴露的规则设置问题。
- 没有真实 LuatOS 模块 datasheet、真实 NAND、真实示波器测量；L2 参考面、去耦、tWB 均按“风险/需验证”标注，不是已证实失效。`U1` 的 3V3 输出电流、RUN 上拉、USB 机械外伸仍需实物确认。
- 未做 JLC CAM 的钻孔去重/钢网/丝印避让最终确认；上述 DFM 项请以 JLC 预览为准。
- 我未修改任何设计/固件/源文件；只在 `/tmp` 做复现。审查生成的 `.DS_Store`/`__pycache__` 已清理，审查报告和标注图放在项目父目录。
