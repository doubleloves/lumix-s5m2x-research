# 47 · ORDER-0036：RTOS 127 任务表等待/通知边（task-45 / order2）

> 对象：LUMIX DC-S5M2X V2.7（MC8223X）`work/unpacked/rtos/rtos.bin`（1,726,976 B，基址 `0x1_0F926000`）、
> `work/compress_pr_app.bin`（36,160,000 B，基址 `0x1_1CA36000`）。
> 性质：**本地离线只读**。未联网、未运行/连接模拟器或相机、未改任何原件；只写本目录。
> 时间盒：task-45，先落盘初版再收口。

## 0. 一句话结论

127 条任务表（`rtos 0xA9B00`，0x68×127）确实没有等待/通知目标字段；但 **127→78 个唯一任务入口函数（78/78 已反汇编）的等待侧可静态建立**：
任务入口直接调用 `RCV_MBX`、`WAI_FLG`、`WAI_SEM` 等 T-Kernel 同步原语等待对象；**通知侧在入口函数内仅见 `SEN_VD` 的 `SET_FLG` 与 `IPCUR` 的 `SIG_SEM`**，29 个 M 类任务入口没有直接 `SND_MBX`。
由于对象 ID 均经运行期全局指针读取（如 `0x11D42D248→0x1178B1130`，后者在 app 镜像之外），且发送侧位于间接分发/RTOS/中断路径，
**“任务→同步对象”的等待边可证，“发送者任务→接收任务”的任务间通知边静态不可判定**；对 ORDER-0036 的 ISP 链序不提供额外先后关系，仍不能替代 iefw 连接串。

## 1. 任务表与入口

- `0xA9B00` 起 `0x68×127` 记录，名字池 `0xACEF8`（127×8 B）；字段与 `51-task-map` 一致：`+0x00 entry`、`+0x08 itskpri`、`+0x10 stack`、`+0x40 name`、`+0x48 TID`、`+0x60 状态位`，**无等待/通知目标字段**。
- 127 条任务只有 **78 个唯一入口**（如 IPCUS0–23 共用 `0xAB6900`，IPCUR0–23 共用 `0xAB67D0`，TDNRI0/1 共用 `0xAB4400`，IDLE0/1 共用 `0xBADB90`）。
- 入口函数指令区取自 `10_反编译/函数清单.csv`（78/78 命中，全部“已还原”），并用 capstone 重反汇编核对调用点。

## 2. 直接 T-Kernel 调用抽取（按入口函数的 `bl` → PLT 桩 → RTOS 目标）

完整分类由 `notify_edges.py` 生成，统计见 `summary.json`：

| 原语（本机 1.00.01 复核） | SVC 码（字面量） | RTOS 包装器 | 入口数 | 任务数 | 备注 |
|---|---|---|---:|---:|---|
| `RCV_MBX` | `0x803A0300`（fn 0x3A，3 参数） | `0x10F93D0A0` → `0x10F959AA0` | 29 | 53 | 24×IPCUS + 29×M 类入口；timeout=-1，循环收消息 |
| `WAI_FLG`（timeout=-1） | `0x80300500`（fn 0x30，5 参数） | `0x10F93CFA0` | 4 | 27 | AUD_IN/AUD_OUT/SEN_VD/IPCUR 等 |
| `WAI_FLG`（调用者 timeout） | `0x80300500` | `0x10F93CFD0` | 43 | 67 | 多数 I/VD/HD 类任务与 M 类入口 |
| `CLR_FLG` | `0x802F0200`（fn 0x2F，2 参数） | `0x10F93CF80` | 46 | 70 | 等待返回后清标志 |
| `SET_FLG` | `0x802E0200`（fn 0x2E，2 参数） | `0x10F93CF60` | 1 | 1 | 仅 `SEN_VD` 入口内直接调用 |
| `WAI_SEM` | `0x80250300`（fn 0x25，3 参数） | `0x10F93CE90` | 1 | 24 | IPCUR 共用入口 |
| `SIG_SEM` | `0x80240200`（fn 0x24，2 参数） | `0x10F93CE60` | 1 | 24 | IPCUR 共用入口（cnt=1） |
| `EXT_TSK` | `0x80040000` | `0x10F93CDA0` | 63 | 65 | 任务退出 |
| `RAS_TEX` | `0x801B0100` | `0x10F93CDF0` | 1 | 1 | UART_RX |
| `GET_TID` | `0x800D0000` | `0x10F93D1A0` | 2 | 48 | IPCUS/IPCUR |
| `GET_MPF` | `0x80520100` | `0x10F93CE10` | 2 | 2 | UART_RX、KEY（另有同步轮询） |

> 另有 `log_emit`（`0x10F94ED80`，73 入口用于错误打印）、`sev`/`irq_disable`/`wfe_spin`（仅 UART_RX）等非 T-Kernel 调用，已排除出通知边。

## 3. 关键结构：M 类任务共享 mailbox，等待对象在运行期

29 个 M 类入口都从全局指针取 mailbox id 并调用 `RCV_MBX`；扫描出的指针值如下（`global → pointer`，均在 app 镜像外）：

| mailbox 指针 | 共用的任务 |
|---|---|
| `0x1178B1130` | B2B0M、B2B1M（各自全局 `0x11D42D248`/`0x11D42D4A0`） |
| `0x1178B1138` | B2R0M、B2R1M |
| `0x1178B1140` | CNOFLM0–3 |
| `0x1178B1150` | CNOTFM |
| `0x1178B1158` | HDRM |
| `0x1178B1160` | IPUM0–3 |
| `0x1178B1170` | LTM0M、LTM1M |
| `0x1178B1178` | LTMMA0M、LTMMA1M |
| `0x1178B1180` | LTMRB0M、LTMRB1M |
| `0x1178B1188` | R2Y0M、R2Y1M |
| `0x1178B1190` | RSZMAIN |
| `0x1178B1194` | SEN_M |
| `0x1178B1198` | SRO0M、SRO1M |
| `0x1178B11A0` | TDNRM0、TDNRM1 |
| `0x1178B1718` | IPCUS0–23 |

- 这证明 **同组 M 任务在同一 mailbox 上共同等待**（等待边是“任务→对象”），但**无法确定谁向该 mailbox 发送**。
- app 的 414 个 PLT 桩中**没有指向 `SND_MBX` 包装器的桩**；`SND_MBX` 的 SVC 入口是 `0x10F959B40`（literal `0x803B0200`，fn 0x3B），RTOS 内调用点为 `0x10F9889BC`，发送者从 `[x20+0x9d8]` 取 mailbox id，不在任务表入口的调用链上。
- 同理，`WAI_FLG`/`CLR_FLG`、`WAI_SEM`/`SIG_SEM` 的 flag/sem ID 来自全局或运行期指针（如 IPCUR 的 `*pxVar7`/`*pxVar8`），不是常量 TID；入口内没有 `tk_wup_tsk`/`tk_sig_tev` 这类按 TID 唤醒的调用。

## 4. 对 ORDER-0036 的裁定

- **原“表无等待/通知目标字段”成立**；本轮补齐了函数级等待/通知原语与计数。
- **等待边（任务→同步对象）静态可证**；**任务间通知边（发送者任务→接收任务）静态不可判定**：
  1. 对象 ID 在 app 镜像外，静态 file 为 0/指针，实际值由启动/初始化期写入；
  2. app 入口只做等待/清标志，发送侧不在这 78 个入口的直接调用图里；
  3. 分发存在大量 `blr` 间接调用与运行期回调表；`SND_MBX` 在 app 无 PLT 桩。
- 因此本轮结果对 ORDER-0036 维持**限定**：不提供新的 ISP 流水级先后证据；原链序结论仍只由 iefw 路由串、`ce_imgpipe_mem` 连接判据与块基址/PD 支撑。

## 5. 语义复核更正（T-Kernel 1.00.01 vs 2.0）

`work/tkernel_census/tk_wrapper_names.csv` 及报告 426 按 T-Kernel 2.0 函数号命名，但本机为 T-Kernel 1.00.01，部分功能号不同。本轮按 SVC 字面量 + handler 参数检查 + 调用点错误串复核得到：

| SVC 码 | 本机语义 | 依据 |
|---|---|---|
| `0x80300500` | `WAI_FLG`（5 参数） | handler `0x10F96B7A0` 检查 waitptn/waitmode/timeout；调用点错误串 `wai_flg error`/`twai_flg error` |
| `0x802E0200` | `SET_FLG` | `0x10F93CF60` 调用点错误串 `set_flg error` |
| `0x802F0200` | `CLR_FLG` | `0x10F93CF80` 调用点错误串 `clr_flg error` |
| `0x80240200` | `SIG_SEM` | `0x10F93CE60` 调用点错误串 `sig_sem error`；handler 对象表步长 0x38 |
| `0x80250300` | `WAI_SEM` | handler `0x10F967340` 检查 cnt/timeout；与 `SIG_SEM` 成对 |
| `0x803A0300` | `RCV_MBX`（3 参数，timeout） | handler `0x10F96F790` 检查 timeout 并阻塞；调用点循环直至返回≥1 |
| `0x803B0200` | `SND_MBX`（2 参数） | handler `0x10F96FD00` 入队 |
| `0x80040000` | `EXT_TSK` | 入口退出路径 |
| `0x80220100` | 创建任务类（非 `WUP_TSK`） | 调用点传结构体指针并接收正返回 TID |

> 426 的“函数号与 2.0 一致”仅对部分 API 成立；涉及本任务结论的等待/通知原语以本节复核为准。

## 6. 产物与复跑

| 文件 | 说明 |
|---|---|
| `rid.csv` | 五列 `rid,test,result,detail,source`，仅 ORDER-0036，结果：限定 |
| `targets.csv` | `rid,module,offset,topic`，任务表、关键入口、包装器/ SVC thunk、mailbox 全局 |
| `notify_edges.py` | 唯一复算脚本：重解任务表、反汇编 78 入口、映射 PLT→RTOS 包装器、解析 M 任务 mailbox 全局、生成三表 |
| `summary.json` | 脚本统计（原语→任务、mailbox 指针分组） |
| `README.md` | 本说明 |

复跑：`.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/47_任务通知边/notify_edges.py`

边界：纯静态只读；未运行模拟器或相机；运行期对象 ID 绑定、发送者 trace、回调表初始化均未取；不修改 443 原表与任何既有报告。
