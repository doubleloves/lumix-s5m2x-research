# 443-deep-data / 01-boot — WF01/WF02/WF16 深挖交付

> 对象：Panasonic DC-S5M2X（MC8223X）V2.7；**纯离线只读**：未连相机、未跑 QEMU、未访问网络、未写 NAND、未改任何包/镜像。
> 只写本目录；不改 `analysis/443-S5M2X_V27_交付包`、`analysis/443-data`、INDEX/TODO 等共享文件。

## 1. 产物

| 文件 | 说明 |
|---|---|
| `section.md` | 正文：WF01 容器逐字段/58 记录/两种 TOC/边界；WF02 三条启动线/冷热/quickboot 写读全表/EL3 SMC；WF16 盲刷条件/prop 机制/写路径/error codes/恢复边界；未决与对 443 的增补勘误 |
| `rows.csv` | 136 行 × 18 列（严格 `schema.md`）；WF01=52 / WF02=42 / WF16=42；**◆129 / ◇5 / ○2（◆94.9%）** |
| `relations.csv` | 23 条“写者→读者→条件”关系（新增产物，列：`rid,subject,writer,reader,condition,evidence,confidence`） |
| `graph.json` | WF01/WF02/WF16 三张工作流骨架图（节点数 11/20/18，含 rows 关联） |
| `evidence/` | `upd_program_crosscheck.json`（容器/记录/T1/切片/布局）、`prop_registry.json`（prop→MMIO 位）、`dis_boot_chain.txt`（1758 行逐指令摘录）、`a64.py`（反汇编工具）、`parse_upd_program.py` / `prop_decode.py` / `gen_dis_excerpts.py` / `build_rows.py`（生成器）、`sha256.txt` |
| `qa.py` | QA：18 列/schema 枚举/rid 唯一/必填/地址格式/◆ 占比/relations 交叉/graph 结构/evidence SHA；**已通过** |

## 2. 本轮新增事实数量（相对 443 §2/§3/§9）

- **闭环 443 未决 3 项**：
  1. `prop(0x89)`——不是 EEPROM 属性，而是 `!bit5(0xD151034)`（misc_top 状态位）；普通模式真机值=1；
     普通模式下否决盲刷的是 `prop(0x43)=bit7(0xD15101C)=1`（BOOT-0128/0129/0131/0132）。
  2. **warm boot**——状态块 `PA 0x4_00080100/+0x104/+0x108` 的写者（loader1 0x0820222C/64/74）、读者（RTOS loader 0x1_0F958070/7C/C0）、
     三道门与入口跳转全部定位（DEEP-01-0066/BOOT-0081/BOOT-0082）。
  3. **T1 alt 语义**——热启动增量重载段：只重载 rtos `[0x5FF,0xD2E)` 到 `PA+0xBFC00`（DEEP-01-0044/0065）。
- **勘误 2 项**：
  4. loader1 **只载 T1[0]+compress_pr**，不 DMA 8 镜像（BOOT-0084，推翻 443 §2.3/09d §3.3 表述）。
  5. 443 §5“prop(0x89) 物理含义决定盲刷可达性”的提问方向修正（见上）。
- **新增机制/事实**：
  6. UPD TOC 双形态：`data_align>0x1FF`→92 B 记录，否则 24 B 紧凑记录；紧凑+enc=0+全局开关非 0 被拒（BOOT-0107/0108）。
  7. UPD 头未记录字段 `+0x38=0x200`、`+0x30` 必须 0、`+0x44..0x1FF` 全 0、TOC 尾 0x3C B 填充（DEEP-01-0012/DEEP-01-0022/BOOT-0109）。
  8. 记录边界：空记录 offset 重叠、4 组重名/54 唯一、引擎按 index 不按名（DEEP-01-0025/DEEP-01-0026）。
  9. NAND 写基址常量 `0x80000` + 逐记录 `(logical-base)>>9`（BOOT-0116/0117）。
  10. quickboot 魔数对的 3 写者/2 清者/2 读者（EL3 park 0x0820BF80、app 0x131F40/0x131F90、app 0x132170、loader1 0x08201D48、core3 0x08200248）。
  11. EL3 SMC 分发（file 0xBE34；功能号 3 → core3 交接 0x08201D84）+ `0xD154244` 双值（6/8）跨域事实。
  12. 128 KiB 块共享量化恢复边界：T1 与 rtos 头同块 4；rtos 尾与 U-Boot 头同块 17；U-Boot 尾与 kernel 头同块 19。
  13. 盲刷条件1/2 的 prop 位映射 + 真机页值；拨盘档 3 = ADC `[0xBE3,0xDA1]`。
  14. 引擎校验顺序/错误码/compact 边界；eep_fix keep-alive 4 段目的地址；AES key 缓冲位置（不记值）。

## 3. 复跑

```bash
cd <workspace>
PY=.venv-mac/bin/python3
$PY analysis/443-deep-data/01-boot/evidence/parse_upd_program.py   # 容器/58 记录/T1/布局
$PY analysis/443-deep-data/01-boot/evidence/prop_decode.py         # prop→MMIO 位 + 真机页
$PY analysis/443-deep-data/01-boot/evidence/gen_dis_excerpts.py    # 逐指令摘录
$PY analysis/443-deep-data/01-boot/evidence/build_rows.py          # rows.csv + relations.csv
$PY analysis/443-deep-data/01-boot/qa.py                           # QA（应输出 QA PASS）
# 任意地址反汇编
$PY analysis/443-deep-data/01-boot/evidence/a64.py app 0x7D12C0:0x120
$PY analysis/443-deep-data/01-boot/evidence/a64.py boot 0x21F8:0x30
$PY analysis/443-deep-data/01-boot/evidence/a64.py rtos 0x32060:0x80
```

QA 当前结果（2026-12-29 增补后）：`rows=157 relations=27 graphs=3 ◆=147 ◇=8 ○=2 ◆占比=93.6%`（新增 BOOT-0137–BOOT-0157，见 `section.md §9`）。注：既有 DEEP-01-* 78 行 RID 沿用原生成器格式，`qa.py` 的 `BOOT-####` 校验会报这 78 行为 FAIL（2026-12-29 增补前即如此，本次未改旧行）。

## 4. 边界

- 所有事实可回 `file/VA/PA/反汇编/字节`；`rows.csv` 的 evidence 列给出 JSON 键或 `dis_boot_chain.txt` 地址段；`evidence/sha256.txt` 固化输入/产物 SHA。
- 只引旧报告而未本轮直读的项（如 bootargs 全属性、U-Boot 字段语义、booti 真机日志、init 脚本、FTL 几何常量值、写后回读缺失的反证）
  在 rows.csv 标 ◇/○，并在 `section.md` 注明；绝不把“未验证”写成验证。
- 未闭环项见 `section.md` §5（12 项）；其中“拨盘档 3 物理位置”“image7 消费者”“T1[1..7] 消费者”“EL3 SMC 功能号全表”
  需真机/原理图/下一域继续。

## 5. 与其他域的接口/潜在冲突

- **WF04（hw/PMIC/复位）**：`0xD154244=6/8`、`0xD154024=0x80000`、`0xD15101C/0xD151030/0xD151034` 状态位、
  `0x08201550` 的 `[x+0x2200..0x220C]` 读块——本册给出写者/读者与真机值，位语义留给 WF04。
- **WF12（存储/FTL）**：分区表 `dev+0x60` 4×12 B、FTL 几何字段 `+0x0C/+0x10/+0x14/+0x18/+0x1C`、写链
  `0x7E4DF0/0x7E4E40→0x1003140→0x1101590→0x1100380→0x10FFD60`；本册只证代码结构，几何数值引 R290（◇）。
- **WF17（EL3/服务模式）**：SMC 分发表 file 0xBE34、park 分支 0x0820BF80、`0x0820B3D0` 通用交接——可直接复用。
- **WF13（USB/PTP）**：无关。
- 与 728a/738a 的“证据分级/原始字节优先”方法一致；两文聚焦 FULL60/PD，不含 WF01/02/16 结论，本册未与其结论冲突。

## 6. 合规

- 不写 AES 密钥本体/ECDSA/IV 原始字节/机身序列号/公网 IP/口令；AES 仅记 “RTOS VA 0x1_0F9E6B90 的 16 B → ctx+0x60” 的位置关系。
- 全部产物留在本地、不上传、不发布。
