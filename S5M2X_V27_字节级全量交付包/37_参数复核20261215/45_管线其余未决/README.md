# 45 · 管线其余 23 条 WF06 未决深挖（task-43 / pipe2）

> 对象：LUMIX DC-S5M2X V2.7（MC8223X）主表 `全量逐项复核.csv` 中 **总体结论='未决'** 且前缀属于
> `GMYB/MCS/NC2/PIPE/B2/DRCP/ELFB/IPUW/LTC/MCD/MODE/ORDER/PS/R2YIQ/R2YTAB/SHARP` 的条目。
> 实际筛选结果 **23 条**（与任务点名一致），逐条见 `rid.csv`。
> 性质：**本地离线只读**。未联网、未运行/连接模拟器或相机、未改任何原件；只写本目录四个文件。
> 复跑：`.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/45_管线其余未决/recalc.py`；核对加 `--check`。

## 0. 结果先行

| 结论 | 条数 | 说明 |
|---|---:|---|
| **吻合** | **1** | 原“缺证”条件已被静态证据补齐（旧版 GMYB setter 同构） |
| **限定** | **13** | 结构/地址/静态值或负结果已复核，剩余运行期或表→寄存器绑定边界已写明 |
| **未决** | **9** | 仍缺运行期快照、断点、trace 或硬件文档；每条均写明具体缺口 |
| **差异** | 0 | 未发现必须改判为“原行冲突”的条目；若干地址/前提更正以“限定 + 更正说明”记入 `detail` |

**相对 `32_未决WF06`**：该目录将 23 条全部保留为未决；本轮补齐 14 条（1 吻合 + 13 限定），9 条维持未决并进一步钉死缺口。

## 1. 主要新证据与更正

### 1.1 bigcfg 24×0x530 是 RTOS 镜像内静态模板（MODE-0017 / PIPE-0011 / PIPE-0028）

- 旧结论“bigcfg 为 DRAM 运行时块，静态 file 无内容”**不成立**：`0x1_0FA680B0` 落在 RTOS 镜像
  `0x1_0F926000..0x1_0FACBA00` 之内，`rtos.bin` file **0x1420B0..0x149D30** 就是 24×0x530 的静态内容；
  与 app 24 条模式描述符 `+0x10`（file `0x20C44B0+slot*0x28`）逐一相等（`0x1_0FA680B0+slot*0x530`）。
- 24 槽仅 **36 B** 变化：ch0/ch1 两组 `H_total` u16（+0x0A/+0x2A、+0x4A/+0x6A；取 6104/4184/2036/3052）、
  +0x204..+0x210 的 0/0xF 标志、+0x262..+0x277 的 22 B 小整数列表、+0x524/0x525（仅 slot23 为 0101）。
- SLVS-EC init `0x1010FF0` 读取的 `+0x00/+0x20+ch*0x40`（0/1）、`+0x16/+0x36`、`+0x1B0`、`+0x2AC`、
  `+0x2E8`、`+0x42C` 在 24 槽全同 ⇒ **lane 数不是逐模式可变字段**；但该静态字段的语义/lane 实际值、
  以及运行期是否覆盖 bigcfg 仍未闭合。`PIPE-0011/0028` 中仍未在这些可变字段里找到显式 pipe 计数。
- 仍待运行期：package builder 写序或 live bigcfg 读回；`+0x262` 列表与 73 项 prefab 名表的对应也未证。

### 1.2 GMYB-0056：旧版 setter 同构已补（唯一“吻合”）

在 **V1.1.2 / V1.2.3** 明文 app 中均找到 GMYBX/Y/R 三个写循环（+0xB00/+0xB20/+0xB40），与 V2.7 GMYBX
file `0x10A7888..0x10A78AC` 逐指令同构（`ubfiz #0x11` → `add #imm` → `str w2,[x5,x0,lsl #2]`，25 次循环；
附近含 `0x16300000` 基址字面量）。

| 版本 | +0xB00 (GMYBX) | +0xB20 (GMYBY) | +0xB40 (GMYBR) |
|---|---:|---:|---:|
| V2.7 app | `0x10A7888` 循环体 | 0x10A7920 函数内 | 0x10A7D40 函数内 |
| V1.1.2 app | `0x13F6AF4` | `0x13F6F14` | `0x13F71AC` |
| V1.2.3 app（容器 file） | `0x142C148` | `0x142C568` | `0x142C800` |

V1.2.3 容器提取基址 `0x172B4`（与 V1.1.2 相同），对应 app 偏移 `0x1414E94/0x14152B4/0x141554C`。
另 V1.3.0 容器 `0x10720F8` 亦命中 +0xB00 同构循环。

### 1.3 MCS-0028：MCK 读数伪影更正

- `mc_000.bin` / `mc_108.bin` 的 MCK 区间 `0x46..0x8B5` 是 **1080×u16**；两槽均为 **360 个 0x400 + 720 个 0**
  （完整单位阵）。原“600×u16 / 200 非零”是只读 600 项的取样伪影。
- 冲突随之锐化：活动槽 #0 的 MCB（16×u16）与 PhotoStyle `+0x44` 逐项一致，默认槽 #0x108 的 16 项全 0；
  两槽 MCYC 均为 BT.601、MCK 均为单位阵 ⇒ 简单的“风格表 vs eep 备用”二分不能同时解释 MCB 与 MCK。
- 仍需运行期：#0x108 默认槽构建断点/实际输入源记录（本轮禁止运行模拟器/真机）。

### 1.4 NC2-0048：Linux 用户态全量扫描负结果

- `work/unpacked/rootfs0/tree` + `rootfs1/tree` 共 **707 个文件、61,759,178 B** 全量扫描。
- 7 值序列 `{0,178,203,228,76,25,3}`、`{0,64,192,306,592,788,910}` 均 **0 命中**；u32 `0x17D22` **0**；
  u64 eep 基址 `0x10F870000` **0**。
- u32 `0x17D30` 有 5 处、4 个文件：`libisccfg.so.144.0.0`(1)、`libisc.so.189.1.0`(1)、`librtmp.so`(2)、
  `libfdisk.so.1.1.0`(1)，均为 ISC/RTP/fdisk 库，未见 LTM/曲线消费代码 ⇒ 判为无关命中。
- 结论：Linux 用户态未发现直接消费者；消费者候选只剩 app 数据驱动路径/其它组件或运行期。

### 1.5 其余地址/载体更正

- **IPUW-0030**：`0xADE40` 起实际是错误串 `iefw:[addrconv]IPU port selection(%d) is unmatched with ipu_remap…`；
  5×u32 表在其前 `0xADE28` = `{0x1388,0x15F9,0x186A,0x2710,0x1D4C}` = `{5000,5625,6250,10000,7500}`。值/位置已证，单位与消费代码仍缺。
- **PS-0039**：`0x20F15B0/0x20F15D8` 是名字串（`ce_imgpipe_r2y_prepare_iq_default` / `set_iq`），不是函数体；
  EG/NR/CLPF 静态载体为 eep `0x12C40–0x14B94` 的 49 张 R2Y 增益表（A/B/C 描述符 `0x1E90C88/D48/CD8`，ISO 轴）；
  DRC 不进 style DB，由帧级 `0x49A2E0` + 配置块 `0x1_15CA5BD0` 处理。49 表→各寄存器组绑定仍 ○。
- **SHARP-0204**：sharpness/EG 值同样落在 eep 49 表区（区域级已定位）；app `.rodata` 确无 `(offset,value)` 常量表；
  49 表中哪些对应 EG H/M/L、运行时如何选择仍缺。
- **R2YIQ-0049**：`0x1_0F870000` 是 eep_fix 的 128 KiB RAM 副本（MEM_MAP row 29；与 `18_eep_fix.bin` 同偏移），
  其静态内容可直接读取；app/rtos 无该字面量（0 命中）。拷贝者属 loader/RTOS 的 eep 装载链，具体代码未定位。
- **MCD-0026**：槽区 `0x1_10C83000` 落在 `MEM_MAP` hole_B 保留区（`0x1_0FACBA00..0x1_1464EE20`），不属任何加载镜像；
  RTOS 页表 stub（33_未决系统 HW-9031）覆盖 VA 4–16 GiB 线性映射；清零/预置执行者仍未定位。
- **ELFB-0021**：ELFRWNR（`0x16200818`，param `dest+0x918`）三处写点全 0、无 BFI/BFXIL、仅 3 条 UBFX 用于选路；
  值=0 已证，位义与消费端仍缺。
- **NC2-0046**：eep `0x17D22/0x17D30` 实为 7×u16 且被 app `0x804C80/0x804B90/0x805650` 直接读；`0x805650`
  的 `0x805CB4..0x805D30` 是 12 项缓冲展开循环（3×12 值），前 7 项来自 eep 曲线；不是显式算术重采样。
  后 5 项来源、12 项缓冲初始化、apply 消费仍未证。
- **PIPE-0025**：73 项 prefab 名的 18 个 1PIPE/2PIPE 项全在 SRO/B2B/TDNR 前段，无 LTM/R2Y/RSZ/DISP/MONI 的 2PIPE 项；
  “录制+监看双流”无直接证据，仍不能排除 pipe0 供 HDMI/監看。

## 2. 23 条裁定总表

| RID | 主题 | 本轮 | 关键依据 / 剩余边界 |
|---|---|---|---|
| B2-0102 | LUTL/LUTE/LUTT 20 B 元组 | 未决 | 记录已核；无 0x11499C8 xref、无 DISP+0xA80 live |
| DRCP-0013 | DRC 配置块 +0/+4 初值 | 未决 | 配置块在 app 镜像外；app 仅 0x3C7278 持指针 |
| ELFB-0021 | ELFRWNR 位义 | 限定 | ELFRWNR 恒 0、无位拼装；位义/消费缺 RTOS 或 live |
| GMYB-0054 | GMCTL bit12=0 硬件分发 | 未决 | 固件 bit12 路径已证；GMAL→Yb 路由需 live 读回 |
| GMYB-0056 | 旧版 GMYB setter 同构 | **吻合** | V1.1.2/V1.2.3 三写循环与 V2.7 逐指令同构 |
| IPUW-0030 | NoC bridge id / ipu_remap | 限定 | 5×u32 表在 0xADE28；0xADE40 是错误串；单位/消费缺 |
| LTC-0091 | LTM bank w1 语义 | 未决 | w1=0..3、CE 用 0/2；双缓冲 vs 模式 bank 需 live/写序 |
| MCD-0026 | MC 槽区 mapper | 限定 | 槽区在 hole_B；24 静态全局；清零者未定位 |
| MCS-0027 | MCK bit1 / 默认槽路径 | 未决 | 风格/备用路径与 bit1 语义需默认槽断点/读槽 |
| MCS-0028 | MCK 默认槽冲突 | 限定 | MCK 实为 1080×u16 全单位阵；MCB 冲突仍在，需断点 |
| MODE-0017 | slvs_ec_lane_count | 限定 | bigcfg 静态存在；lane 非逐模式可变；语义/覆盖缺 |
| NC2-0046 | LTM 7→12 节点算式 | 限定 | 7 值读取与 12 项循环已证；后 5 项/初始化缺 |
| NC2-0047 | LTM CG 4→7/8 映射 | 未决 | 0x17D22 是 7 值；无 4→7 转换函数；需 CG 上游/live |
| NC2-0048 | LTM Linux 用户态消费者 | 限定 | 707 文件/61.76 MB 扫描；直接消费者 0 命中 |
| ORDER-0036 | ISP 任务通知边 | 未决 | 127 任务表无通知字段；未做函数级 tk_* 图/trace |
| PIPE-0011 | 1PIPE/2PIPE 选路 | 限定 | bigcfg 静态模板已解；显式 pipe 字段未见；选档仍运行期 |
| PIPE-0025 | 2PIPE 双流用途 | 限定 | 2PIPE prefab 全在前段；无双流证据；HDMI/監看待运行期 |
| PIPE-0028 | 24 模式 pipe 分配 | 限定 | 描述符无 pipe 字段；bigcfg 可变字节无显式 pipe |
| PIPE-0029 | 模式→prefab 索引 | 未决 | 无静态选择表；bigcfg+0x262 候选列表未证；需 trace |
| PS-0039 | PhotoStyle EG/DRC/NR 载体 | 限定 | EG/NR 在 eep 49 表；DRC 帧级；表→寄存器绑定缺 |
| R2YIQ-0049 | R2Y IQ 全局设置块写者 | 限定 | 0x1_0F870000=eep_fix RAM 副本；拷贝代码未定位 |
| R2YTAB-0067 | R2Y map_B 另一调用者 | 未决 | A/C 载入已证；B 槽 0x81F658 无定位调用者 |
| SHARP-0204 | 锐度参数表静态位置 | 限定 | 载体=eep 49 表区；表→EG H/M/L 映射与运行选择缺 |

## 3. 维持未决的 9 条：运行期缺口

1. **B2-0102**：DISP `ch+0xA80` 20 B 只读或 `0x11499C8` 消费者 xref/断点。
2. **DRCP-0013**：`0x1_15CA5BD0+0/+4` 的初始化者；需 RTOS/共享 BSS 初始化分析或 live 只读。
3. **GMYB-0054**：GMCTL bit12=0 时 GMAL→Yb 的硬件路由；需 live 同帧读 GMYB/GMAL/GMCTL。
4. **LTC-0091**：w1 四槽（0..3）语义；需 CE 调用序列快照或 RTOS 写序。
5. **MCS-0027**：`0x823DF0` bit1 语义与 #0x108 默认槽实际路径；需断点/完整读槽。
6. **NC2-0047**：CG 4→7/8 映射；需 CG setter 上游数据流或运行快照。
7. **ORDER-0036**：127 任务的通知/等待边；需逐任务反汇编（tk_* 调用图）或运行 trace。
8. **PIPE-0029**：模式→prefab/usecase 选择；需 setContainer 的 usecase_num 来源或 trace，或验证 bigcfg+0x262 列表与 prefab 名表对应。
9. **R2YTAB-0067**：B 槽 `0x81F658` 的另一调用者；需更全 xref（非仅 `ldr/ldp #0x658`）或运行期观察。

## 4. 文件与自检

| 文件 | 说明 |
|---|---|
| `rid.csv` | 五列 `rid,test,result,detail,source`，23 个唯一 RID 全覆盖；结果：吻合 1、限定 13、未决 9 |
| `targets.csv` | `rid,module,offset,topic`，77 行，覆盖全部 23 RID；含 app/rtos/v11_app/v12_app/eep/realread/memmap/rootfs 锚点 |
| `recalc.py` | 唯一复算脚本：输入指纹、bigcfg/描述符、rootfs 扫描、MC 读数、旧版 setter 同构、RTOS 表、R2Y 槽、eep 7 值等断言；生成两表并支持 `--check` |
| `README.md` | 本说明 |

- 自检：`wrote 23 rid rows, 77 target rows`；`results: {'未决': 9, '限定': 13, '吻合': 1}`；`SELF-CHECK OK`；`--check` → `CHECK OK`。
- 输入指纹（SHA-256 前 16）：app `75a4946f2b762f0b`、rtos `d5560d157761dd32`、eep `43a58802a3a37536`。
- 输出 SHA-256 前 16：`rid.csv bed6ebd396df40fd`、`targets.csv db85af1f9ca2e3a4`、`recalc.py 9550a35646870fd6`。
- 边界：静态代码/表只证位置、字段与取值，不等于运行使能或画面效果；所有需要 live/模拟器/真机的结论均已显式保留为未决或限定。本轮未修改原表、原件或其它专题目录。
