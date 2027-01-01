# round11 · eSM 从哪来、谁决定预览 46 / 录制 42、以及「0.4% vs 7.6–10%」的口径核验（离线）

> 2026-12-17｜**纯离线**：只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，capstone 5.0.7）、`work/round11/pdmulti_*.txt`、`work/round11/*.md`、`analysis/678/680/682/684/686/756/792e/811`；**未连相机、未跑 QEMU/Unicorn、未改其它文件、未写 NAND**；临时解析只在 `/tmp/esm_rows/`。只写本文件 `work/round11/offline_esm_rows_20261217.md`。
> 地址口径：**file** = app 镜像文件偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`（项目记法 `0x4_…`）。正文未注明时写 **file**。
> 证据级：**◆ 证实**（逐指令 / 逐字节 / 今日或旧轮直读 / 算术）｜**◇ 强推断**（控制流 + 读数自洽，未单点动态证实）｜**○ 待证**（现有读数不足，给读法）。

---

## 0. 一页纸结论（先看这 15 条）

**A. eSM 来源 / 谁决定 46 vs 42**

1. ◆ **eSM 不是运行时算出来的量，是行表 list1 的一条字段**。list1 = file `0x209FA70`，113 行 × 0x18 B，`{key, f4, eSM, fps, param(u64), flag}`。18 容器 516 行全表复核：**eSM=46 只有 list1[109]/[110]**（f4=14 MP4，fps=60/30，共用 param `0x1EAD38F8`）；**FULL 1080p59.94 的 eSM=42 只有 row66/67（f4=13 MOV，60p）与 row94/95（f4=12 平台，60p）**（eSM42 全表共 46 行，另 42 条是 VFR/S&Q）；eSM=34 是 30p 行（MOV 68/69 等）。（◆ file 直读；`analysis/792e` §〇-二）
2. ◆ **行 → sDriveInfo 是原子的**：`0x83B440(handle,out)` 从同一行取 `+0=f4、+0x1C=eSM、+0x20=fps、+0x24=flag、+0x28=param`。**不存在「MP4 文件行带 eSM42」的请求**；eSM 与 f4/fps/param 同源。`0x83B280` 读 row+8=eSM；全镜像只有 **4 个 eSM 消费点**：`0x83B440`（填 sDriveInfo）、`0x83E7D0`（写 eSensorModeRequest）、`0x83EA80`（行身份谓词）、`0x83EB20`（commit Request→Next→Current）。（◆ `row109_audit` §1.2/2.1；本报告复核 `0x83EA80`）
3. ◆ **「行身份函数」= `0x83EA80(handle)`**（本报告逐指令复核）：`w20=eSM=0x83B280(handle)`；`0x83E780(handle, sp+0x28)` 填 **24 B 行记录 `{+0=f4, +4=fps, +8=flags(1B), +0x10=param}`**；先比较 `eSM == *[0x116E602C0]`（eSensorModeCurrent 的 eSM），相等再 `memcmp(24B, *[0x10FA5E608], 0x18)==0`。**两个都相等才返回 1**。callers `0x837164/0x837198`（模式切换/一致性门）。⇒ 行身份不是「只看 eSM」；只改 eSM 不改 f4/param 会让谓词永远不成立（route A 的暗伤之一）。（◆ 反汇编；`row109_audit` §2.1 第 3 行）
4. ◆ **eSM 进消费/产数有三条不同的「携带者」，不要混**：
   - **产数请求**：`request+0x20` → drive_info（eSM 在 +0x1C）。A/B 构造器（0x4EBDA0/0x4EC180，录制/fill）写 `req+0x20 = movieCtx+0x78`；C/D（0x84C470 预览 / 0x84E1A0 文件）写 `req+0x20 = snapshot+0x78`（snapshot = `0x1_111F2BD30`，eSM 在 +0x94）。
   - **C 槽（cam+0x17C8，eSM=+0x17E4）**：AF 运行期用的「drive_info 副本」，由 `0x939A10`（经 `0x939B20`）从 `0x4E09D0` 的 0x30-B temp 整块拷入（**不是** request 的那个对象；写者另见 §1.7）。只被 `0x34D870`/6F0、`0x364350` cmd9 分支、`0x3768F0` 等 AF 侧读。
   - **eSensorMode 三槽**：`0x16E602C0(Current)/C4(Next)/C8(Request)` + 记录 `0x0FA5E608/620/638`，由 `0x83EB20` 提交、`0x83E7D0` 写 Request。
5. ◆ **T0 映射**：`0x83CCF0(drive)`：`eSM=u32[drive+0x1C] → T0[eSM]`（T0 = file `0x209E810`，96×u32；stock **T0[34]=1、T0[42]=18、T0[46]=7**；361 只把 **T0[46] 7→10**）。`0x83EC90` 再用 24 项 SDM 表（`0x1_1EAFA320`）把 T0 值解析成 SDM body。**T0 在 app 内无写者**（只读链接期常量，补丁来自 EL3/服务模式，掉电回原）。（◆ `686` §1.1/1.2；`0x83CCF0` 指令）
6. ◆ **`0x34D870` = `SDM[T0[C.eSM]]+0x8E`**：`0x34D870 → 0x83EC90(cam+0x17C8) → 0x83CCF0`（eSM=cam+0x17E4）→ SDM → `0x983630` 拷 +0x8A..+0x8E → 返回 `+0x8E`；**唯一 BL caller `0x3775A0`（写 6F0），另有 `0x37947C` 尾调（pathB）**。**它不产 PD**，只影响 6F0/状态机/pathB。6F0=2 还要 `0x34D870!=0 || cam+D64∈{5,6}` 且 `(0x38A000()==0 || ctx+706.bit2)` 且前置门；今天 6F0 的分布（§1.8）与其完全对上。（◆）
7. ◆ **`f0c` 是「产数门」而不是 eSM 的别名**：`g_write 0x89B560`：`ctx+0x1B0`→SDM；`+0x8E` 走 `0x89B744`；`0x1D3AE300` 产 out1/out2；**f0c=u16[SDM+0xA2]**、**f28=u16[SDM+0xB0]**；f0c==0 或 f28==0 ⇒ layerA=0 → flags 清 0 → 走 0x80B、无产品。`pblm_pas 0x7F1B60` 的次序：`0x7F1BB4` +0x8E → `0x7F1BF8` f0c → `0x7F1C00` +0xA4 → `0x7F1C08` f28 → `0x7F1C10` +0xB2 → `0x7F1C18` f0c==f28 且 +0xA4==+0xB2。**SDM18 stock 的 f0c/f28/out1[3]/out2[3] 全 0**；即使打 `SDM18+0x8E=1` 也过不了 f0c ⇒ 无产品。**SDM10 经 T0/A0 后 4/4/1/1（+A0 area 6064/334/334）** ⇒ 只有 eSM46/SDM10 产 PD。（◆ `h1v3_final_scope` §1.2；`678`；`0x7F1B60` 指令）
8. ◆ **今天终于测到「预览 46 → 录制 42」的时间线，且 stock 一样**：`pdmulti_60p_obs5`（28 列、50 ms）：预览 mode=0 n=1856 **eSM46=1856（100%）**；录制 mode=2 n=312 **eSM42=311、eSM46=1（0.32%，恰在收尾 58.598 s 的 1 个样本，随后 mode 回 0）**；mode=4（过渡）32 样本 eSM=0。`pdmulti_60p_stock`（未打任何栈）同样 **预览 46 / 录制 42**；`pdmulti_60p_stack1/incr/sfields*/sfields4` 全部同形。**⇒ 46↔42 不是补丁造就的，是菜单/状态/活动行使然。**（◆ 今日 9 个 pdmulti 文件，见 §1.8 表）
9. ◆ **新：30p stock 录制时 C.eSM=34**（`pdmulti_30p_stock` mode=2：eSM34 475、eSM46 3；预览 46）。**这是 30p 运行期 eSM 的第一次在飞直读**（旧 `30p_vs_60p` 标 ○）：30p 录制 = eSM34 → T0[34]=1 → **SDM1（h1v1）** → 原生 7-wide 每帧 PD；与静态 `792e` 的 MOV 30p row68/69 完全一致。（◆ 新读数；待同 probe 复核）
10. ◇ **谁「决定」预览 46 / 录制 42**：不是某个 eSM 开关，而是**活动行切换**：`0x837B40`(当前 mode) → `0x838CC0` → `0x83BA00(mode)` 取活动行 handle → `0x83B180` 按 key 扫行（返回 `container|index`）→ `0x83B280` 读 eSM。eSM46 只能来自 row109/110、60p 的 eSM42 只能来自 row66/67 或 94/95，**故 46→42 只能等于活动行从 109/110 族切到 66/67 或 94/95 族**。**但「fill 行」的第二个 selector 静态未定位（○，`792e` §六）**；`0x939B70`（当前行）vs `0x939C10`（[cam+0xC98] 轮换）谁是最后写者也未定（§1.7）。今日只采了 eSM/fps 类字段，没采 C 的 f4/param，**不能区分 record 是 row66/67 还是 row94/95**（看 §5 的 48 B 一枪）。

**B. 0.4% vs 7.6–10%**

11. ◆ **主因是「量的不是一个东西」，不是旧读数错**：旧 7.6–10% 是 **请求/派发计数**（`0x89F368` request eSM 或 `0x89B740` g_write 的 SDM h1v3，30 s 窗、3.7k–4.4k 次）；今天的 0.4% 是 **C 槽 `cam+0x17E4` 的时间点采样**（50 ms × 312 个录制样本，1 个落在收尾切换）。**同时同窗的直接反例**：684 的「预览」窗（同为预览）请求流 eSM46 只有 34.8%、eSM42=0、其它 65%，而今天 C 槽预览 eSM46=100%。两者从来不是同一个量。（◆）
12. ◆ **0.4% = 1/312 是边界样本，不是稳态比例**：今天录制窗稳态（去掉收尾那一拍）eSM46 = **0/311**；而其它 60p 轮在 mode=2 里也都有 **2 个** eSM46（起始/收尾切换各 1 个），占比 0.4–0.6%。旧 7.6–10% 是 30 s 的 3.7k–4.4k 次计数，**分子是逐请求的 eSM46（文件/编码/预览/显示请求）**，分母含 A/B/C/D 全部请求族与 live（eSM0）。**采样分辨率 50 ms 根本看不见 60 fps 的请求流**。（◆）
13. ◆ **旧 7.6–10% 的三条出处能对齐**：684 录制 Δ `337/(2069+337+2002)=7.64%`；682 录制 `333/(2069+333+1346)=8.9%`；680 `410/4155=9.87%`。**「预览 34.8%」= 684 预览 Δ `1286/(1286+2392)=35.0%`**。另 `prov FE 35.0%` 是 f_entry 过门占比（883/2521，分母完全不同）、`PB 8.3%` 是 playback entry（897/10743）。（◆ 逐文件复核）
14. ◇ **旧文「10% 帧 → 4.6–6 Hz」的换算本身有问题**：680 的 4155（30 s）≈138.5 次/s、682 的 3750≈125 次/s、684 的 4408≈147 次/s，**是 60 fps 的 2.1–2.5 倍** ⇒ 这些 hook 是「每帧多次的请求/调用」而非「帧」。**「帧占比」应改读「请求占比」**；eSM46 请求率约 11–14 次/s（不是 4.6–6/s）。是否等于 PD 更新率还要看 f_entry/新 payload（prov FE 与 V-H 是不同配置/口径，不能互算）。（◇ 需同 hook 复测确认调用语义）
15. ✗ **排除：「配置/状态差」「半按/AF」不是主因**：① stock 60p 与完整栈同样「预览46 / 录制42」；ex60-noA1 也读到 42；② `sfields4` 录制中途多次半按（ST 1..8 动过），mode=2 的 eSM 仍是 42（470）对 46（2，边界）；③ 补丁只动 SDM/T0/A0/NOP/AF 环，均不写行表 eSM。**所以「今天 0.4%」与「旧 7.6–10%」的差 = 变量/分母/采样差，不是相机状态变了。**（◆/◇）

---

## 1. eSM 来源与行表机制

### 1.1 一图流（file 地址）

```
菜单/状态（当前 mode）
  0x837B40()                      ; 当前 mode（0x11 或 0x8495e0()&0xff）
   └ 0x838CC0(mode,&out)
        └ 0x83BA00(mode)          ; 活动行 handle（0x83B600 取配置 → 0x83A6E0 组装 → 0x83B180 按 key 扫行）
   └ 0x83B180(handle/key)         ; key 扫描，返回 container|rowindex；低 16 位=行下标
   └ 0x83B280(handle)             ; row=arr+(handle&0xffff)*0x18 → ldr w0,[row+8] = eSM
        ├ 0x83B440(handle,out)     ; sDriveInfo: +0=f4, +0x1C=eSM, +0x20=fps, +0x24=flag, +0x28=param
        ├ 0x83E7D0(handle)         ; eSensorModeRequest eSM=0x16E602C8, 记录=0x0FA5E638
        ├ 0x83EA80(handle)         ; 「行身份谓词」：eSM==Current eSM 且 24B记录==Current 记录
        └ 0x83EB20(mode)           ; 0x83BA00→0x83B280→0x83E7D0 → Request→Next 记录→Current 记录
                                     ; eSM 写 0x16E602C4(Next)/0x16E602C0(Current)

sDriveInfo 传播（0x4E09D0 填 temp）:
 0x4E09D0: mode→行→0x83B440→temp{+0=f4,+0x1C=eSM,+0x20=fps,+0x24=flag,+0x28=param; +0x10=T5+4;+0x14=T6+4;+0x18=3}
 0x4E47B0: 6 个目标各调 0x4E09D0：E78(0x15D28E78)、movieCtx+0x78(0x15D28F58)、
          E48(0x15D28E48)、movieCtx+0xA8、EA8(0x15D28EA8)、movieCtx+0xD8
 0x4E6150: 世代轮换 E48/E78/EA8 ↔ movieCtx+0x78/+0xA8/+0xD8（0x4E0C30 填 E78）
 0x956850: memcpy(snapshot=0x1_111F2BD30, movieCtx=0x1_15D28EE0, 0x168)   ; eSM 在 +0x94
 0x956820: memcpy(snapshot, [x0+0x10], 0x168)                            ; 事件 payload 刷新

request+0x20（producer 的 drive_info）：
 A/B（0x4EBDA0/0x4EC180，录制/fill）: 0x4EBA20 @0x4EBA98/9C → x20+0x78 = movieCtx+0x78
 C/D（0x84C470 预览 / 0x84E1A0 文件）: snapshot+0x78（0x1_111F2BDA8）
 → dispatcher 0x89F2A0@0x89F364/0x89F368：T0[eSM] → ctx+0x1B0 = SDM
 → g_write 0x89B560：ctx+0x1B0 → f0c/f28 门 → layerA → 0x89E8DC f_entry → PAS/PD_CTX
 → 0x34D870 = SDM[T0[C.eSM]]+0x8E（C 槽=cam+0x17C8；另 0x939A10/0x939B20 写入）
 → 0x3775A0 → 6F0=2；0x37947C → pathB；0x364350 → cmd9 分支；0x3768F0 前置门
```

### 1.2 行表 list1（◆ file 直读，本报告复核）

容器头 file `0x209EBB8`：18 组 ×16 B `{u64 arr,u32 count,u32 pad}`；**list1** = 容器 1：`arr VA 0x1_1EAD5A70`（file `0x209FA70`），count=113，行 0x18 B。本报告直接读 file 复核：

| 行 | key | f4 | eSM | fps | param | T0[eSM]→SDM | T1[eSM] |
|---|---:|---:|---:|---:|---|---|---|
| list1[66] | 0 | 13 MOV | **42** | 60 | `0x1_1EAD3B78` | 18→SDM18(h2v2) | `0x40000005` video |
| list1[67] | 1 | 13 MOV | **42** | 60 | `0x1_1EAD3BA0` | 18→SDM18 | video |
| list1[68]/[69] | 2/3 | 13 MOV | **34** | 30 | 同 66/67 | 1→SDM1(h1v1) | `0x4000000A` |
| list1[94] | 118 | 12 平台 | **42** | 60 | `0x1_1EAD3DA8` | 18→SDM18 | video |
| list1[95] | 119 | 12 平台 | **42** | 60 | `0x1_1EAD3DD0` | 18→SDM18 | video |
| **list1[109]** | 114 | **14 MP4** | **46** | 60 | `0x1_1EAD38F8` | 7(stock)/**10(361)**→SDM7/SDM10 | `0x1000000E` live |
| **list1[110]** | 115 | 14 MP4 | **46** | 30 | 同 109 | 7/10→SDM7/SDM10 | `0x1000000E` live |
| list1[112] | 117 | 14 MP4 | 48 | 48 | `0x1_1EAD3920` | — | — |

- **eSM46 全表只有 list1[109]/[110]**（本报告复核，含所有 18 容器：46 只在 list1 两行）；**60p FULL 行的 eSM42 只在 66/67/94/95**（eSM42 全表 46 行，另 42 条是 VFR/S&Q，见 792e §〇）。f4：13=MOV、14=MP4、15=ProRes、12=平台档。
- 行结构（`row109_audit` ◆ + 本报告复核）：`+0 key, +4 f4, +8 eSM, +0xC fps, +0x10 param`, 0x18 B。
- **T0[46]=7 stock**：stock 60p 的 eSM46 只到 SDM7(h2v2)（无 PD）；361 的 SDM10 body + T0 4 u16 + A0 3 u16 才把 eSM46 变成 h1v3 PD 源。
- **30p**：MOV 30p=68/69（eSM34→T0[34]=1→SDM1 h1v1）；MP4 30p=row110（eSM46→T0[46]=7/10→SDM7/10）。**今天 30p stock 录制读到 C.eSM=34** ⇒ 今天 30p 是 MOV 族（34/SDM1），**不是** row110。

### 1.3 行身份函数（0x83EA80）——本报告逐指令复核（◆）

`0x83EA80(handle)`（file）：**返回 1 当且仅当 row 的 eSM + 24 B 记录 都等于「当前 eSensorMode 身份」**：

```asm
0x83EA8C  bl 0x83B280            ; w20 = 行 eSM
0x83EA94  add x1,sp,#0x28
0x83EA98  mov x0,x19
0x83EA9C  bl 0x83E780            ; 填 24B 记录到 sp+0x28:
                                 ;   [0]=f4(0x83B2D0), [4]=fps(0x83B220), [8]=flags(0x83B380), [0x10]=param(0x83B320)
0x83EAA0  bl 0x19fc              ; 临界区 token
0x83EAA8  adrp/ldr x0,0x83EB10   ; x0 = 0x1_16E602C0 = eSensorModeCurrent.eSM
0x83EAB0  ldr w0,[x0]
0x83EAB4  cmp w0,w20
0x83EAB8  b.eq 0x83EAD8         ; eSM 不等 → 返回 0
0x83EAD8  x1 = *0x83EB18 = 0x1_0FA5E608 ; eSensorModeCurrent 记录(24B)
0x83EAE4  x0 = sp+0x28
0x83EAE8  bl 0xd24               ; memcmp(record, current_record, 0x18)
0x83EAEC  cmp w0,#0 ; cset w20,eq
```

- 记录布局（`0x83E780`）：`+0=f4、+4=fps、+8=flags、+0x10=param`（0x18 B）。
- `0x83E7D0`：`eSM=0x83B280(handle)`；`cmp w19,#0x60; csel w19,w19,wzr,ne`（**eSM==0x60 哨兵→0**）；写 `0x1_16E602C8`(Request eSM) 与 `0x1_0FA5E638`(Request 记录)。
- `0x83EB20`：`0x83BA00(mode)`→`0x83B280`→`0x83E7D0`；把 `0x0FA5E638` 24 B 拷到 `0x0FA5E620`(Next 记录) 与 `0x0FA5E608`(Current 记录)；eSM 写 `0x16E602C4`(Next)/`0x16E602C0`(Current)。callers `0x84CA50/0x84CA9C/0x94950C`。
- **意义**：`0x83EA80` 的 callers `0x837164/0x837198` 在模式切换状态机里当「当前 mode 是否已经是该行」的短路条件；**eSM 相同但 f4/param 不同的两行（如 row66/67 与 row109）不会被误判为同一行**。⇒ 「行身份」= `(eSM, f4, fps, flags, param)`，不是单 eSM。
- 读 `0x83EA80` 的 4 个 pointer 已核对：`0x83EB10=0x1_16E602C0`、`0x83EB18=0x1_0FA5E608`、`0x83E858=0x1_16E602C8`、`0x83E860=0x1_0FA5E638`（本报告读 file 字面量）。

### 1.4 T0 / SDM 映射与 0x34D870（◆）

- `0x83CCF0(drive)`：`w1 = drive ? u32[drive+0x1C] : 0`；`x0 = *0x83CD10`（T0，`0x1_1EAD4810`）= file `0x209E810`；`w0 = u32[T0+4*w1]`。**T0 是 96×u32**；`0x83CCF0` 的 caller 包括 `0x83EC90`(SDM 解析)、`0x83ECB0`(plan)、`0x4DFAA0`(VdOut 一致性) 等 18 处。
- `0x83EC90(drive,&out)`：`T0[eSM] -> 0x982930`（24 项 SDM 表 `0x1_1EAFA320`，key 0..23）→ SDM body 指针。`0x83ECB0` 取 SDM 描述符的 +0xC0/C4/C8 等给 `0x939A10` 填 C 头。
- **`0x34D870`**：`0x34D878` 取 `cam+0x17C8`（C 内嵌 sDriveInfo，`0x1_172BDBA8`）→ `0x83EC90` → `0x983630` 拷 `SDM+0x8A..+0x8E` 到栈 → `ldrb w0,[sp,#0x17]` = **`SDM+0x8E`**。
  - callers：`0x3775A0`（6F0 判定；`0x34D870!=0 || cam+D64∈{5,6}` 且 `0x38A000()==0 || 706.bit2` 且前置门）与 `0x37947C`（`0x379430` pathB 尾调）。**不产 PD**。
  - 今天 `pdmulti_60p_obs5` 的 **6F0 vs eSM** 正好走这条链：mode=4 eSM0→T0[0]=5→SDM5（+0x8E=0）→ **6F0=1**（32/32）；mode=0 eSM46→T0[46]=10→SDM10（+0x8E=1）→ **6F0=2**（1856/1856）；mode=2 eSM42→T0[42]=18→SDM18（**+0x8E=1 补丁**）→ **6F0=2**（312/312）。§1.8。**这是「SDM18+0x8E=1 是状态机开关」的在飞直证。**
- 与 T0 并列的 eSM 表（只列差异）：`T1[42]=0x40000005`(video) vs `T1[46]=0x1000000E`(live)；T2 同 0xFFFF、T3=5994、T4=60、T5=(2,1)、T6=(1,3) 42/46 同值（`row109_audit` §1.3；`lens_chain_esm` §3.1）。
  - **T1 类差是 route A 失败的关键**：把 row66/67 的 eSM 42→46、f4=13 不变 ⇒ 行记录仍是 video 类行，但 eSM46 的 T1 是 live 类；`0x4EA8F0`/`4DFAA0`/VdOut 一致性会看到混合 class。

### 1.5 f0c / f28：产数门（◆；引 `h1v3_final_scope` §1.2 + `678`）

```
g_write 0x89B560:
  0x89B73C  ldr x25,[ctx+0x1B0]        ; 当前 SDM
  0x89B744  bl 0x983630                ; SDM+0x8A..0x8E → stack；+0x8E→param[0]
  0x89B768  bl 0x1D3AE300              ; out1=SDM+0x9E..0xAC, out2=SDM+0xAC..0xBA
  f0c = u16[sp+0x124] = u16[SDM+0xA2]
  f28 = u16[sp+0x1D4] = u16[SDM+0xB0]
  f0c==0 || f28==0 ⇒ layerA=0（参数块 [0xC]=f0c/[0x28]=f28 被清零）→ flags 清 → 0x80B，无产品
pblm_pas 0x7F1B60:
  0x7F1BB4  +0x8E==0 → return（SDM18 stock 在这里就挂）
  0x7F1BF8  f0c==0 → log 0xAF return
  0x7F1C00  +0xA4==0 → return
  0x7F1C08  f28==0 → return
  0x7F1C10  +0xB2==0 → return
  0x7F1C18  f0c==f28 且 +0xA4==+0xB2 → 过（0x7F1C54）/ 否则 log 0xB7
```

| 字段 | SDM18（file `0x20C3960`） | SDM10 stock（`0x20C3F60`） | SDM10 361 (运行期) | 得到 |
|---|---:|---:|---:|---|
| `+0x8A..+0x8F` | `00 00 01 01 00 00` | `00 00 00 00 00 00` | `01 00 00 01 01 00` | 361 改 +8A/+8D/+8E |
| `+0x8E` | 0（A 补丁→1） | 0 | **1** | 状态机门与 pblm 门 |
| `+0xA2` f0c | **0** | 0 | **4**（T0 08→04） | f0c 门 |
| `+0xA4` out1[3] | **0** | 0 | **1**（T0 04→01） | pblm 门 |
| `+0xA8` out1[5] | 0 | 0 | **0x17B0=6064**（A0） | 几何容量 |
| `+0xAA` out1[6] | 0 | 0 | **0x014E=334**（A0） | |
| `+0xB0` f28 | **0** | 0 | **4**（T0 0D→04） | f28 门 |
| `+0xB2` out2[3] | **0** | 0 | **1**（T0 08→01） | |
| `+0xB8` out2[6] | 0 | 0 | **0x014E=334**（A0） | |

- **eSM42/SDM18 即使 `+0x8E=1`（A 配置）仍在 `0x7F1BF8`(f0c=0) 或 `0x7F1C00`(+0xA4=0) 失败** ⇒ 无 plan/f_entry，不产 PD（◆ 门指令 + ◇ 运行期未逐帧打标）。
- **eSM46/SDM10 经 T0 4/1/4/1 + A0 6064/334/334 后 f0c=4/f28=4/out1[3]=1/out2[3]=1** ⇒ 过门产 PD（E4：fentry 611/product 611；151/410 级）。
- 注意：`f0c` 不是一个全局「相位值」或 eSM 属性，是 **SDM 的 plan 阈值/分母**（`u16[SDM+0xA2]`）；它随 SDM 走，eSM 只是选 SDM。

### 1.6 `cam+0x17E4`（C 槽） vs `f_entry` 链：确实是两个源（◆/◇）

| | cam+0x17E4（C sDriveInfo eSM） | f_entry 链（产数） |
|---|---|---|
| 位置/对象 | `cam+0x17A8` 描述的 +0x20 内嵌 sDriveInfo；eSM 在 `cam+0x17E4` | request+0x20 → drive_info（+0x1C）→ dispatcher T0 → SDM → `g_write` → `f_entry 0x89E8DC` |
| 谁写 | `0x939A10`（经 `0x939B20`）从 `0x4E09D0` 的 temp 拷 0x30 B 到 `cam+0x17C8`；`0x939B70`(当前行) 或 `0x939C10`(轮换 A←B←C，源 `[cam+0xC98]`) | `0x4E09D0`→E78/movieCtx/snapshot；A/B 用 movieCtx+0x78，C/D 用 snapshot+0x78 |
| 谁读 | `0x34D870`（→6F0/pathB）、`0x364350` cmd9 分支、`0x3768F0` 等 AF 侧 | dispatcher `0x89F364/68`、`g_write 0x89B73C`、`pblm_pas`、`f_entry` |
| 今天/旧轮读数 | 今天预览 46→录制 42（obs5）；旧 ex60/ex60-noA1 末拍 42 | prov 无 A1 轮：FE `eSM=46`、SDM10=883/2521、SDM18=0 |
| 对 PD 数据 | **不产 PD**；只经 6F0 影响状态机 | **唯一的 PD 产数入口**（h1v3/SDM10） |

- **「eSM=42 来自 cam+0x17E4、eSM=46 来自 f_entry 链，不同源」**（`30p_vs_60p` §0-14 / `u157`）是本项目最早的口径警告；本报告把它精确到对象：**C 槽是 AF 运行期副本；request drive_info 才是产数源**，两者不是同一个内存，也没有直接写入关系（`0x4E09D0` 族不写 cam；`0x939A10` 只写 cam 的 A/B/C 描述符）。
- 所以「今天 C=42」并不等于「今天录制帧的产数 eSM=42」；旧 V-J/682 的「录制窗请求流 eSM46 7.6–10%」**仍然是有效读数**（它量的是 request+0x20 的 eSM/SDM h1v3，不是 C 槽）。这就是 0.4% vs 7.6–10% 的核心。

### 1.7 C 槽的两个写者（◆ 静态；谁是最后 ○）

`0x939A10(x0=temp, x1=&sp30, x2=SDM, x3=cam+0x17A8)`：写 C 描述符头 + `cam+0x17C8..+0x17F7` 的 0x30 B（`+0x17E4 = temp+0x1C = eSM`；`+0x17E8=fps`、`+0x17EC=flag`、`+0x17F0=param`、`+0x17E0=3`、`+0x17D8=T5+4`、`+0x17DC=T6+4`）。

| 写者 | 上游 | 来源 | 调用 |
|---|---|---|---|
| `0x939B70` | `0x939E50`←`0x93C320`←`0x955EC4` | `0x4E09D0(temp)` = **当前 mode→行** | 只填 C，不动 A/B |
| `0x939C10` | `0x939E90`←`0x4A6E8C` | `memcpy A←B, B←C` 后 **`u64[cam+0xC98]` 对象**→`0x939B20`→C 头 | 轮换 A/B/C，三重 |

- 今天 eSM 在 `mode=0`（预览）为 46、`mode=2`（录制）为 42、`mode=4` 为 0（或 sfields4 的 10），**与「当前行/当前 mode」同拍切换**（mode 4→2 后立刻 42；2→0 后立刻 46），滞后 ≤1 个 50 ms 样本。⇒ C 槽是**当前活动行的镜像**。（◇ 结合静态）
- `[cam+0xC98]` 对象 +0x1C 的 eSM 今日未采；`0x939B70/0x939C10` 谁最后执行也未计。**不能离线判「record 42 是当前行 66/67（0x939B70）还是 [cam+0xC98] 的旧对象（0x939C10）」**（○）。上机最低成本是读 `[cam+0xC98]+0x1C` 或加 1 个入口计数（§5 V1）。
- `mode=4` 时 eSM=10 的出现（`sfields4`：10×27）**不是 record 行**：list1 没有 eSM10；eSM10 只在 **list0[4]（key=10, f4=0, eSM=10, fps=30）**（全表 18 容器 census 可核）。⇒ 再次说明 C 槽跟「当前行/当前 mode」；mode4 是 live/转场行（eSM0 或 10）。

### 1.8 今日 9 个 pdmulti 文件的 eSM × mode 全表（◆ 本报告重算）

50 ms 采样；`mode` = `ctx+0x149F0`（0 预览 / 2 录制 / 4 过渡）；`eSM` = `cam+0x17E4`。

本报告用到的 obs5 列（按 `#f` 地址对回结构体；S=`0x415C893D8`、ctx=`0x415C0C1E0`、cam=`0x4172BC3E0`、D=`0x415C89050`）：

| col | 地址 | 字段 |
|---:|---|---|
| 0 | `0x415C88FE8` | ST（0..8；日报的「state 机动/恒0」） |
| 8/9/10 | `0x415C89450/448/44C` | S+0x78 / S+0x70 / S+0x74 |
| 11 | `0x415C89488` | S+0xB0 |
| 12/13/14 | `0x415C89470/3F4/3FC` | S+0x98 / S+0x1C / S+0x24 |
| **15** | `0x4172BDBC4` | **eSM = cam+0x17E4** |
| **16** | `0x415C0C8D0` | **ctx+0x6F0** |
| **17** | `0x415C20BD0` | **mode（0/2/4）** |
| 18 | `0x415BE5CA1` | state_cam（18/4/6；与 ST 不是同一个量） |
| 19 | `0x415C89410` | S+0x38 |
| 20/21 | `0x415C890A6/A8` | D+0x56 / D+0x58 |
| 22 | `0x4172BCE80` | cam+0xAA0（5） |
| 23 | `0x4172BD17C` | cam+0xD9C（0） |
| 24 | `0x415C209A6` | rate（60） |
| 25 | `0x415C893D4` | S−4（0/1/256；日报的 D4 那段） |
| 26 | `0x4172BCDDC` | cam+0x9FC（0x7fff7fff；日报写作「9EC」） |
| 27 | `0x415C0C8D8` | ctx+0x6F8 |

| 文件（今天） | 说明 | mode 0（预览） | mode 2（录制） | mode 4（过渡） |
|---|---|---|---|---|
| `pdmulti_60p_stock` | stock 60p，无栈 | **46×1753** | **42×301**, 46×2 | 0×142, 46×1 |
| `pdmulti_60p_stack1` | 热装栈 60p | **46×571** | **42×321**, 46×2 | 0×1305 |
| `pdmulti_60p_incr` | 分步装完整栈 | **46×1816** | **42×381**, 46×2 | — |
| `pdmulti_60p_sfields` | 同上 | **46×1816** | **42×381**, 46×2 | — |
| `pdmulti_60p_sfields2` | 数据栈 only | —（mode0 无样本） | **42×489**, 0×5 | 0×1706 |
| `pdmulti_60p_sfields3` | 完整栈，不半按 | — | **42×398**, 0×6 | 0×1796 |
| `pdmulti_60p_sfields4` | 完整栈，**多次半按** | **46×1234** | **42×470**, 46×2 | 0×467, **10×27** |
| `pdmulti_60p_obs5` | 预览 vs 录制并排（28 列） | **46×1856** | **42×311**, 46×1 | 0×32 |
| `pdmulti_30p_stock` | **stock 30p** | **46×1681** | **34×475**, 46×3 | 0×40 |

- **60p 无论 stock/完整栈/半按：预览=46，录制=42**；46↔42 切换与 mode 严格同拍。
- **30p stock：预览=46，录制=34** ⇒ 30p 录制的 C.eSM=34（旧文档从未在飞读到，○→◆）；与 `eSM34→T0[34]=1→SDM1(h1v1)` 静态一致。
- `pdmulti_60p_obs5` 的 `state` 有两套，别混：**ST=`0x415c88fe8`**（0..8；预览 active 236：2/6/8/1/5/4；录制恒 0）；**state_cam=`0x415be5ca1`**（18/4；录制 18×310/6×2）。日报 §2.5 的「state 机动/恒 0」是 **ST**。`6F0` 与 eSM 的对应见 §1.4。
- `obs5` 的 0.4% = **1/312**：该唯一 eSM46 在第 58.598 s，mode 仍 2、s78=2，下一 50 ms 样本（58.648 s）mode 回 0。**稳态 311/311=42**。

---

## 2. 「eSM46 只有 0.4% vs 旧 7.6–10%」的解释（假设排序）

### 2.1 旧读数逐条还原（◆ 算术）

| 旧读数 | 文件 | 窗口 | 计数点/对象 | 分子/分母 | 值 |
|---|---|---|---|---:|---:|
| 录制 eSM46 7.6% | `684`（V-J） | 60p 录制 Δ（30 s） | `0x89F368` request eSM | 337/(2069+337+2002) | **7.64%** |
| 录制 eSM46 8.9% | `682`（V-I） | 60p 录制 30 s | 同上 | 333/(333+2069+1346) | **8.9%** |
| 录制 h1v3 9.9% | `680`（V-H） | 60p 录制 30 s | `0x89B740` g_write 的 SDM h1v3 | 410/4155 | **9.87%** |
| 预览 eSM46 34.8% | `684`（V-J） | 60p 预览 Δ（15 s） | `0x89F368` request eSM | 1286/(1286+2392)（eSM42=0） | **35.0%**（旧写 34.8） |
| prov FE 35.0% | `prov_read_60p` | 60p 10 s | **f_entry 过门者** | 883/2521（SDM18=0） | 35.0% |
| prov PB 8.3% | `prov_read_60p` | 60p 10 s | **playback entry** | 897/10743 | 8.3% |

- 684 原文（◆）：`预览窗口新增 eSM46 +1286、other +2392，eSM42 增量 0` / `录制窗口新增 eSM42 +2069、eSM46 +337、other +2002`。（`analysis/684` §一）
- 682 原文：`eSM42=2069 == SDM h2v2`，`eSM46=333 == SDM h1v3`（`analysis/682` §二）。
- 680 原文：`total 4155 / h1v3 410`；`410 次 a2/b0 非 0 与 h1v3 精确对应`、`151 次 f_entry`。
- **分母含「所有请求族」**：684 明说录制窗 eSM42 53% / eSM46 7.6% / other 37%；`other` 就是 eSM0→SDM5 的 live/fallback 请求，以及 C/D 的预览/文件请求。它不是「录制帧的 eSM 分布」，而是「录制窗内 request 流的 eSM 分布」。

### 2.2 今天 0.4% 是什么（◆）

- 变量：**`cam+0x17E4`（C 槽 / AF 运行期 drive_info 副本）**，50 ms 采样一次，全程 2200 点（110.4 s）。录制段 312 点（15.67 s）= 1 个 eSM46（收尾切换）+ 311 个 eSM42（稳态）→ **0.32%**（日报写 0.4%）。
- 它**不是** request 流：一个 50 ms 样本只能看到「此刻 C 槽的值」。60 fps 下 50 ms 内约 3 帧、~7 个 request；**即使某帧的 C/D 请求是 eSM46，C 槽也可能仍是 42**（C 槽只在 `0x939B70/0x939C10` 更新时变）。
- 直接反例：**684 的预览窗口** request 流 eSM46 34.8% / eSM42=0 / other 65%，而今天的 C 槽预览 46=100%。同一「预览」，两个变量，差 3 倍。旧 34.8% **不能**拿来和今天 100% 对齐，今天 0.4% 也**不能**拿来反驳旧 7.6–10%。

### 2.3 假设排序

| 排序 | 假设 | 证据 | 判定 |
|---|---|---|---|
| **H1** | **量的对象不同：旧=请求流 eSM/SDM（产数侧）；今天=C 槽 eSM（AF 运行期副本）** | 旧 684 预览=35% vs 今天 C 预览=100%；旧 684 录制 eSM46=7.6% 且同时 42=53%/other 37%，今天 C 录制 42=99.7%；ex60 C=42 vs prov f_entry=46。§1.6/2.1/2.2 | **◆ 成立，主因** |
| **H2** | **采样分辨率/窗口不同：50 ms 点采样（312 点、15.7 s）vs 30 s 逐请求（3.7k–4.4k 次）** | 今天唯一 46 是 58.598 s 收尾样本；其余 60p 轮 mode2 里也都只有 2 个 46（起/止边界）。0.4% ≈ 1/312；旧 7.6–10% 是 30 s 全窗 | **◆ 成立，叠加** |
| **H3** | **分母口径：旧「帧占比」其实是「请求占比」（≈2.1–2.5 次/帧）** | 680 4155/30 s=138.5/s、682 3750/30=125/s、684 4408/30=147/s；vs 59.94 fps。旧式「10%×60fps→4.6–6 Hz」是错的；eSM46 请求率 ≈11–14/s | **◇ 成立（需同 hook 复核）** |
| H4 | 配置/状态差（旧轮无 SDM18+8E / NOP / A1，今天完整栈） | 今天 **stock 60p** 也「预览 46/录制 42」；ex60-noA1 也 42；补丁不写行表 eSM | **✗ 排除** |
| H5 | AF 是否半按 / 状态机 state 差 | `sfields4` 录中多次半按，mode2 仍 42×470 vs 46×2；ST 1..8 动过不改变 eSM；预览半按也是 46 | **✗ 排除** |
| H6 | 30p/60p 档位差 | 30p stock：预览 46/录制 34；60p：预览 46/录制 42。**预览都 46，录制跟格式变**；今天 60p 档位与旧 60p 相同 | **✗ 排除（但 34 这条是新证据）** |

### 2.4 为什么「0.4%」不能当成「录制帧的 eSM46 占比」

- 如果按旧口径（request 流）在**今天这个录制窗**重测，预期仍是 eSM46 ≈7–10%（因为预览/文件/编码请求还在跑，C/D 读 snapshot/movieCtx）。今天没测这个量。
- 「录制帧走 eSM46」这句话本身要拆：**录制/fill 请求（A/B，读 movieCtx）是 eSM42；文件/编码/预览/显示请求（C/D，读 snapshot）是 eSM46**。旧 7.6–10% = 后者在全部请求里的份额，不是「录制/fill 用 eSM46」的份额。
- 更新率：旧文「7.6–10%×60fps=4.6–6 Hz」不再建议引用；**请求率 ~11–14/s** 是 680/682/684 的算术。**PD 产品/更新率必须用 f_entry/product 与 PA/AC 新鲜度单独量**（prov FE=88/s、PA=1595/10 s 等是另一配置/另一口径，不能与 680 直接比）。——◇ 口径修正。

### 2.5 结论（一句话）

**旧 7.6–10% 与今天 0.4% 不矛盾：前者是「录制窗 request 流里 eSM46/SDM10（文件/编码/预览请求）的占比」，后者是「AF 运行期 C 槽 `cam+0x17E4` 在 50 ms 采样里的占比」；两者对象、分母、采样率都不同，且 0.4% 的唯一样本就是 REC 收尾的边界点。要判旧读数是否仍成立，必须在同 boot/同窗同时测（a）dispatcher request eSM/SDM 直方图 与（b）C 槽时间线。**

---

## 3. eSM46 出现的条件（清单）

**(A) 必要条件（行/表层）**

1. **活动行 ∈ {list1[109], list1[110]}**：f4=14 MP4 族、eSM=46、fps=60/30、param=`0x1EAD38F8`。全表其余行无 eSM46（◆）。
2. 该行被 `0x83B280`/`0x83B440` 解析到；行身份 `(eSM46, f4=14, fps, flags, param)` 要能通过 `0x83EA80`（=eSensorModeCurrent 的 eSM 与 24B 记录）才视为「已应用行」（◇；`0x83EA80` 也用于模式切换一致性）。
3. **T0[46]=10**（361 补丁；stock 7）：否则 eSM46→SDM7(h2v2)，即使 eSM46 也不产 PD（◆）。
4. **SDM10 body 是 361 的 h1v3**（+0x8A=1/+0x8C=0/+0x8D=1/+0x8E=1），并经 **T0 4 u16→4/1/4/1**、**A0 3 u16→6064/334/334**，使 f0c=4/f28=4/out1[3]=1/out2[3]=1 → 过 `pblm_pas` f0c/f28 门、产 `f_entry`/PD_CTX（◆ 门 + E4/prov）。
5. `+0x8E=1`（SDM10 自带，361）才能过 `0x7F1BB4` 的第一道门（SDM18 的 +0x8E=1 是补丁，只救状态机不救数据）。

**(B) 上下文条件（谁在用 eSM46）**

6. **预览/待机/显示/编码（C/D，snapshot 链）**：今天 60p 与 30p 的预览 C 槽都是 46（§1.8）；旧 684 预览窗 request eSM46=34.8%（eSM42=0，其它为 live/eSM0）。
7. **文件/编码请求（D 构造器 0x84E1A0，snapshot+0x78）**：旧 321/443 的 MP4 文件 = row109/eSM46→SDM10（361 下 1920×1080）。
8. **录制窗里的并发文件/编码/预览/显示请求（C/D）**：这就是旧「7.6–10%」；它们与 fill/record 请求（A/B，eSM42→SDM18）同时在跑（`792e`「两行同时活」）。
9. **30p MP4 行 row110**：若用户选 MP4 30p，则活动行 110（eSM46→T0 7/10→SDM7/10）；**但今天 30p stock 录制 C.eSM=34** ⇒ 今天是 MOV 30p（row68/69→SDM1），不是 row110。
10. **`mode=4` 不出现 46**：今天 mode4 是 eSM0（或 sfields4 的 10 = list0[4] live 行）；eSM46 只在 mode0（预览）/短暂切换。
11. **不出现 46 的典型场景**：录制/fill（A/B 读 movieCtx，row66/67=42；30p 是 row68/69=34）；过渡/live 行（eSM0/10）；静置 idle（C 槽 0，且服务模式读会复位；07:40 静置 48B 读 eSM=0）。

---

## 4. 「不改 T0[42] 让录制帧走 eSM46」的可行路径评估

> 约束：不写 T0[42]（保持 18→SDM18）；只能在 app/DRAM 层做**数据/少量代码**改动。目标：让录制/fill 的帧用 eSM46→T0[46]=10→SDM10 h1v3。

### 4.1 已试/已知路线（✗ 或高风险）

| 路线 | 做法 | 是否动 T0[42] | 历史结果（真机） | 判读 |
|---|---|---:|---|---|
| **B / T0[42]=10** | T0[42] 18→10 | 动（不允许） | 604/608：录制报错/fatal；B1 单变量致命 | ✗ 已有前科，不在本约束内 |
| **A / route A** | rows 66/67/94/95 eSM 42→46（4 行，f4=13/12 不变） | 不动 | 812/815/`evf_lefthalf_fix`：**取景左半、录制左半、1 s 报错** | ✗ 已失败。行身份 `f4=13,MOV/video` 与 eSM46 的 T1=live/SDM10 混配；fill/CE 几何仍 SDM10 h1v3；`0x83EA80` 记录对不上 |
| **C / eSM63 别名** | rows 66/67→eSM63 + T0[63]=10（+元数据/T1/T3/T4/T6） | 不动 | 空元数据→**录制挂死**；补元数据→取景/录制花屏+1 s fatal（有窗口 body）；无窗口版→取景左半/录制左半/报错（无 fatal） | ✗ 已失败；`792e` 判「新 eSM 只改 row66/67 的消费者，仍受 fill/CE 几何约束」 |
| **D / clone SDM18→h1v3** | 改 SDM18 body 为 h1v3（T0[42] 仍 18） | 不动 | clone18 整块 192 B：取景左半→录制左半→1 s 报错；字段级 clone 未做 | ✗ 高概率同 A（等价于让 SDM18 提供 h1v3 几何）；字段级可算低优先级备选 |
| **用户菜单改 MP4/30p** | 不动任何表，靠菜单/格式切换 | 不动 | 684/756/792e：MP4 下 fill 仍解析 row66/67 eSM42；30p MP4 row110 是 eSM46 但 30p 不是目标 | ✗ 不改变 fill 行 |
| **A2b / eSM52 新别名** | T0/T1/T3/T4/T6[52] + rows→52 | 不动 | 未上机；与 eSM63 同构；A2a 与 A0 不兼容 | ○ 同 C 类，预测同墙；不优先 |
| **B′ + 361 双链 h1v3** | T0[42]=14 + SDM14 h1v3 | 动（T0[42]） | 12-14 提，未上机 | 在约束外 |

### 4.2 唯一「字面上满足约束」且未试的方向：请求级 eSM46 注入（request-level）

**思路**：不动 T0[42]、不动行表，只让**录制/fill 的 request 的 drive_info eSM** 变 46（或让 A/B 请求读到一个 eSM46 的 drive_info）。最小的代码落点（离线）：

- `0x4E09D0` 填 temp（0x30 B sDriveInfo）时，`0x4E0A04 ldr w20,[sp,#0x3c]` 从 `0x838CC0` 的结果取 eSM；`0x4E0A3C str w20,[x19,#0x1c]` 写 `+0x1C`；之后 `0x4E6150`/`0x4E47B0` 把 temp 轮换进 `movieCtx+0x78`（A/B 请求的 `req+0x20`）和 E78/E48/EA8，`0x956850` 再刷 snapshot。
- **4 B 级试验**：把 `0x4E0A04` 的 `ldr w20,[sp,#0x3c]`（`f4 3f 40 b9`）改成 `mov w20,#46`（需汇编校验；本报告不建议直接抄编码）⇒ 所有 0x4E09D0 产物 eSM=46（**所有格式都变 46，不限 60p**，仅作诊断）。
- 或者更「保留行身份」的做法：把 A/B 请求的 `req+0x20` 从 `movieCtx+0x78` 重定向到带 eSM46 的 drive_info（如 snapshot+0x78 的 `0x1_111F2BDA8`）—— 需要额外指针/槽，改动更大（`0x4EBA98 add x0,x20,#0x78; 0x4EBA9C str x0,[x19,#0x20]` 的 x20 是 event 对象，不是任意指针，不能只改 offset）。

**为什么它可能也不成（预期风险）**：

1. **产数侧（唯一正面预测）**：A/B request 的 drive_info → eSM46 → T0[46]=10 → SDM10；`g_write` f0c/f28 应能过 → `f_entry` 可能出产品（可测）。
2. **但 eSensorMode 不一定跟着变**：`eSensorModeCurrent/Next/Request`（`0x16E602C0/C4/C8`）由 `0x83EB20` 从**行** eSM 提交，行仍是 42；`0x4E09D0` 只填 sDriveInfo（`0x4E47B0/0x4E6150`→movieCtx / `0x956850`→snapshot），**不写 eSensorMode**。⇒ sensor/TG 很可能仍 SDM18 **h2v2**（相位在片内合并），而 producer 却拿 SDM10 参数去解 h2v2 数据 → 即使 f0c 过、出 `f_entry`，也**不是真 h1v3 相位**（最多是无效/错位产品）。**要真正让 sensor 切 h1v3，必须让 eSensorMode 变 46 ⇒ 活动行/身份变 46 ⇒ 回到 route A 的墙。** 这一条是「请求级注入」更根本的失败点。
3. **原子配对破坏**：只强制 eSM=46 而 f4=13/param B78 不变，`0x83EA80` 的「eSM+f4+param」身份不再等于任何行；mode 一致性门可能反复重配（churn）/报错。更「干净」的变体是**让 fill 行整体换成 row109 身份**（f4=14/eSM46/param38F8/T1 live/SDM10），但这就等于把 fill 换到 MP4 文件行；「两行同时活」的 fill selector 来源静态未定位（`792e` §六 ○），改动面与风险更大。
4. **如果 E 仍失败**：就说明墙不在 eSM/T0/行，而在 **fill/CE/显示/编码消费者对 SDM10 几何的接受度**（756 的 P3/P6 结论：eSM46/编码链与 fill 链对 SDM 的兼容性不同）。此时只能走「改 fill/CE/显示消费者」或「原生 16:9 h1v3 模式（S9/S1M2E 式整机）/SDM24 类」的大改，超出单变量数据补丁。

**判断**：**在「不改 T0[42]」的约束下，没有已验证可行的低风险路径。** 唯一未试的是请求级 eSM46 注入（上面的 0x4E0A04 诊断或 fill→row109 身份重定向）；它的价值主要是**确诊「墙在行/T0 还是 fill/CE 几何」**，而不是直接交付。若它真能在不左半/不报错的情况下让 f_entry 出 h1v3 产品，才值得继续；否则应停「eSM 字段贴补丁」路线，转 fill/CE 几何或原生模式。

### 4.3 结论表（一句话）

- 想让录制走 eSM46，**必须让录制/fill 的 SDM 变成 SDM10(h1v3)**；这在结构上等价于「fill 也吃 16:9 h1v3 几何」。
- 历史所有让 fill 吃 SDM10 的尝试（route A/eSM63/clone18/T0[42]）**都在 fill/CE/显示这一层撞墙**（左半/1 s 报错/fatal）。
- 改 C 槽 `cam+0x17E4` 单独变 46 **没有用**（它不喂 producer，只喂 0x34D870/6F0；旧 ex60 C=42 时 producer 仍 eSM46 就是证据）。
- 请求级 eSM46 是唯一未试分支，建议只做**诊断性单变量**，预期不高：它改不了 `eSensorMode`（仍随行=42），最可能只是「SDM10 参数 × h2v2 数据」的假产品；若连它也失败，**不要**再叠 eSM 补丁，转 fill/CE 几何或原生模式。

---

## 5. 最小验证实验（只读优先；一次一个变量）

> 目的：把「行身份」「0.4% vs 7.6–10%」「请求级 eSM46 是否可行」三件事各一枪钉死。所有读点都要在**在飞（预览+录制）**时读；静置/服务模式 C=0 不代表。

### V1（0 变量，只读，最优先）：48 B C 描述符 + 48 B 行上下文，判当前行身份

在 `cam+0x17C8..0x17F7` 每 50 ms 采 48 B（或按段读）（`0x4_172BDBA8..`）：
`+0 kind(f4)、+0x1C eSM、+0x20 fps、+0x24 flag、+0x28 param`。
- **预期（在读）**：
  - 预览：`kind=14, eSM=46, fps=60, param=0x1EAD38F8` ⇒ **row109**（MP4 60p）。
  - 录制：`eSM=42, fps=60`；若 `kind=13, param=0x1EAD3B78/BA0` ⇒ **row66/67**；若 `kind=12, param=0x1EAD3DA8/DD0` ⇒ **row94/95**。
  - 过渡：`eSM=0`（或 `eSM=10, kind=0` = list0[4] live 行）。
- **一枪定**：record 到底跟 row66/67 还是 row94/95 → 直接决定「活动行切换」是 MOV 族还是平台族；同时读 `A/B/C eSM`（`cam+0x1744/1794/17E4`）与 `*[cam+0xC98]+0x1C`：若 `[cam+0xC98]+0x1C=42` 且 `0x939C10` 有调用 → C 来自轮换对象；若仅 0x939B70 → 当前行。
- 另读 `0x1_16E602C0/C4/C8` 与 `0x0FA5E608/620/638` 的 eSM/记录：确认 `0x83EA80` 身份一致。

### V2（0 变量，只读，同 boot 同窗）：把「0.4%」与「7.6–10%」放同一张图

在**同一 boot、同一 10 s 预览+10 s 录制**里同时采：
- (a) 50 ms 的 `cam+0x17E4`（C 槽）——今天已有；
- (b) **request/dispatcher 侧**的 eSM/SDM 直方图：`0x89F368`（request+0x20 eSM）或 `0x89B740`（`ctx+0x1B0` SDM h1v3）——用旧探针 v95exit/v95pd4 类，或用 console 可做的轻量环缓冲；
- (c) 可选 `snapshot+0x94`（`0x4_11F2BDC4`）与 `movieCtx+0x94`（`0x4_15D28F74`）的 50 ms 采样。
- **预期**：录制窗 (a) eSM46≈0.4%（边界）/稳态 0；**(b) eSM46≈7–10%**、eSM42≈53%、other≈37%；预览 (a) 46=100%、(b) 46≈35%/other 65%。**若 (b) 也≈0 → 旧读数确被状态改变推翻（届时再讨论）；若 (b) 仍是 7–10% → H1/H2 闭环。**
- 顺带确认 680/682/684 的计数率（138/125/147 per s vs 60 fps）：在 hook 内记录 call 序号 vs 帧/时间，钉死「请求 vs 帧」的口径（H3）。

### V3（0 变量，只读）：30p 复核（可选，1 个 boot 的副产物）

今日 `pdmulti_30p_stock` 已给 **C.eSM=34**（record）；建议同 boot 读 `T0[34]=1` / `SDM1` 字段 / `6F0` 以及 `0x34D870` 返回（应=1），把「30p 录制=eSM34→SDM1」从「C 槽直读」升到「整链直读」。同时记录菜单是 MOV 还是 MP4（若为 MP4 应 row110/eSM46，不应是 34）。

### V4（1 变量；高风险、建议最后）：请求级 eSM46 注入诊断

- **改动**：`0x4E0A04`（file；VA `0x1_1CF16A04`；PA `0x4_1CF16A04`）把 `ldr w20,[sp,#0x3c]` 改成常数 `w20=46`（4 B，汇编后自检）；或等价的「把 0x4E09D0 产物 eSM 强制 46」。**不动 T0[42]、不动行表、不动 T0[46]=10**；`T0/A0/361/SDM18+8E/NOP` 保持今天配置。
- **判据**（同 boot，先读后写、写后回读）：
  1. `0x4E09D0` 产物/`cam+0x17E4`/`movieCtx+0x94` 是否都变 46？（触发证明）
  2. producer：`f_entry`/`product` 是否升（h1v3 产品是否出现）？（生效证明）
  3. 录制 10 s：**是否出现左半/花屏/1 s 报错/fatal**？（墙的位置：若出现 ⇒ 墙在 fill/CE/显示几何，非 T0/行）
  4. 若录制仍 1920×1080 正常且 f_entry/PD 出 h1v3 → 进入下一轮「是否真 PDAF/行为」；
- **回滚**：写回原 4 B（或冷启动/拔电池）。**注意**：0x4E09D0 是所有格式共用；只有 60p 单测时用，30p 会被迫 46→SDM10（不要在同一 boot 测 30p）。该改动破坏 f4/eSM 原子配对（f4 仍 13，eSM46），若出现 `0x83EA80` 身份不匹配/循环，立即回滚并改用「fill 整行→row109 身份」的重定向（更大，另案）。

### V5（条件触发）：若 V4 证明是 fill/CE 几何墙

- 不再改 eSM/T0/行；转读 **fill 描述符/CE**（`0x8CEAA0` 等）与显示链 `movCtx+0x3C`/表 `0x20A2370`/`W=Hact·h` 的匹配；或评估 **原生 16:9 h1v3 模式**（S9 SDM24 式 / S1M2E mode29）——属「改消费者」或整机模式级工程，超出本轮离线单变量范围。
- 若 V4 在无报错下还产 PD：先做行为验收（F1.8/F22 光圈门、30p 正对照、MF/AF-S 阴性），确认是真 PDAF 而非旧 payload。

---

## 6. 引用与证据索引

**今日读数（第一手）**
- `work/round11/pdmulti_60p_obs5.txt`：28 列、2200 行、50 ms、110.4 s；`cam+0x17E4`=eSM(`0x4172bdbc4`)、`ctx+0x149F0`=mode、`ctx+0x6F0`=6F0(`0x415c0c8d0`)、`S+0x78`/`0x70/0x74`、ST=`0x415c88fe8`、`0x415be5ca1`=state_cam。本报告 §1.8/2.2 数字即由此重算。
- `work/round11/pdmulti_60p_stock.txt`、`pdmulti_60p_stack1.txt`、`pdmulti_60p_incr.txt`、`pdmulti_60p_sfields{,2,3,4}.txt`、`pdmulti_30p_stock.txt`：§1.8 表。
- `work/round11/daily_20261217_console_noprobe.md` §2.5（obs5 表）、§2.6（sfields4 半按）、§2.7（PD_CTX[6]）、§3（未明清单）、§4（eSM 差异线索）。
- `work/round11/pdmulti_60p_sfields4.txt`：mode2 中 eSM42=470 / eSM46=2（半按不改变 eSM）。

**静态（本报告复核）**
- `work/compress_pr_app.bin`：list1 `file 0x209FA70`（113 行×0x18）、T0 `0x209E810`、T1 `0x209E990`；`0x83B280`（读 eSM）、`0x83B440`、`0x83E780`、`0x83E7D0`、`0x83EA80`、`0x83EB20`、`0x83CCF0`、`0x34D870`、`0x89B73C/0x89B744`、`0x89E8DC`(f_entry)、`0x4E09D0`、`0x4E0A04/0x4E0A3C`、`0x4EBA98/9C`、`0x939A10/0x939B20/0x939B70/0x939C10`。复核手段：capstone 5.0.7 反汇编 + file 直读（`/tmp/esm_rows/`）；本报告新增的 `0x83EA80` 24 B 记录比较与 `0x83E780` 记录布局为逐指令所得。
- SDM18 `file 0x20C3960`、SDM10 `file 0x20C3F60`；T0[42]=18/T0[46]=7(stock)/10(361)、T1[42]=0x40000005/T1[46]=0x1000000E；`SDM18+0x8E`=0 stock→A 补丁 1；SDM18 f0c/f28/out1[3]/out2[3]=0；SDM10 361/T0/A0 后 4/4/1/1、6064/334/334。引 `h1v3_final_scope.md` §1.2 表（lines 64–104）与 §6.1（lines 435–469）。

**既有报告（按相关度）**
- `work/round11/30p_vs_60p.md`：§0-9（line 24）、§0-14（line 91）、§2.3 表（lines 155–164）、§4.1（lines 228–236）、§5、§6。eSM/T0/SDM 运行时缺口（30p ○）、7.6–10%/34.8%、C.eSM vs f_entry 不同源。
- `work/round11/h1v3_final_scope.md`：§0-1..8（lines 11–22）、§1.2 产数链（lines 36–104）、§1.3 `0x34D870`（106–120）、§1.5 占比矛盾（164–178）、§2.6 E 路线（271–280）、§6.1 地址（435–469）、§6.3 口径（486–）。
- `work/round11/af_flow_full.md`：§2.8 环 8（lines 318–345）、§1.2 总表（line 102）、§0-13（line 25）。
- `work/round11/chain_master_20261216.md`：环 11（line 125）、§2.11（line 123 附近）、地址/边界。
- `work/round11/lens_chain_esm.md`（u175）：§2.1–2.4（lines 188–315）、§0-10..13（lines 20–30）。cam+0x17E4 写者 0x939A10/0x939B20、A/B/C 布局、`[cam+0xC98]`、`0x939B70/0x939C10`、eSM 来源候选。
- `work/round11/row109_audit.md`（u164）：§1.2 行/选行（lines 33–86）、§1.3 T0/T1（lines 88–100）、§2.1 四消费点（101–112）、§2.2 链（113–134）、§4.2（216–220）。
- `work/round11/decompile_deep.md`：§1.3–1.5（lines 13–16、97）；`cam+0x17E4` 无静态写者（后由 u175 修正）。
- `work/round11/6f0_cause_or_effect.md`：§3.4（lines 30–37、139–144、155–165）、`0x34D870`=SDM[T0[C.eSM]]+0x8E、6F0 条件；`0x3768F0`。
- `work/round11/af_random_60p.md`：§8（line 23）、§4（lines 198–213）、口径提醒（35% vs 7.6–10%）。
- `analysis/792e-eSM行语义-20261214.md`：§〇-1..8（lines 10–17）、§二 目标 6 行（lines ~46–60）、§三 两条真实消费链 + 4 消费点、§四 V-K1 重解释、§六「两行同时活 + 第二个 selector ○」（line 122）。
- `analysis/686-录制行eSM42精确映射-20261213.md`：§〇-1..5（lines 10–15）、§一 T0 表（lines ~40–60）、T0 无写者、eSM42→movieCtx 链、list1 行（lines 55–59）、line 109（eSM46 喂编码/预览、eSM42 喂 PD/fill）。
- `analysis/684-VJ结果-预览eSM46录制eSM42-20261213.md`：§一 增量表（lines 8–16）、§二 解释。7.6% / 34.8% 原始出处。
- `analysis/682-VI结果-eSM42才是h2v2主路径-20261213.md`：§一–二（lines 8–22）eSM42 2069 == h2v2、eSM46 333 == h1v3。
- `analysis/680-VH结果-90%非h1v3-20261213.md`：§一（lines 8–14）total 4155 / h1v3 410；§二。
- `analysis/678-f0c根因-SDM选择错误-20261213.md`：f0c/f28 路径、`0x1D3AE300`、461 非零证据。
- `analysis/811-最终结论与剩余实验计划-20261214.md`：附录 D.1（lines 419–430）U7（快照 eSM 42≈53%/0≈37%/46≈7.6–10%，预览 34.8%）、U14；§6.4。
- `analysis/756-P3-T024单模式fatal-20261213.md`：四组真机表（lines 11–21），eSM46/编码链 vs eSM63/fill 链的 SDM 兼容墙。
- `analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md`：§119.9.2（PD f_entry 来自 eSM46/SDM10）、§119.45.3（eSM/T0/SDM 表）、§119.11.2（T0[42] 致命面）。
- 其他：`work/round11/h1v3_final_scope.md` §2.4–2.6（alias/clone/route A 历史）；`analysis/815` 台账 L21–L28；`work/round11/evf_lefthalf_fix.md`（预览 row109/T0[46] 与录制/fill 分叉、route A 结果）。

---

### 边界与诚实声明

- 本报告**未连相机**；所有「今日」数据来自 `work/round11/pdmulti_*.txt`（另一会话 2026-12-17 采集），仅做离线重算；所有「旧」数据来自既有报告。
- 未做运行期验证：**record 的 C 描述符 f4/param 未采 → 不能区分 row66/67 vs row94/95**（○）；`0x939B70` vs `0x939C10` 最后写者未定（○）；「fill selector」第二个 selector 静态未定位（○，792e §六）；`0x83EA80` 的 callers 状态机语义只按指令/文档（◇）。
- 「30p C.eSM=34 新读数」是单轮 stock 读数（◆ 数据点，◇ 归因）；「0.4% vs 7.6–10%」的主结论不依赖它。
- 0.4% 的「1/312」是唯一 eSM46 样本；其它 60p 轮 mode2 也有 2 个边界 46 样本；这是**边界切换**而非稳态。
- 请求级 eSM46 注入（§4.2/V4）**仅为诊断提案，未上机**；具体 patch 编码必须由汇编器生成并做静态自检、保留回滚；本报告不给出可直接照抄的 machine code。
- 历史 route A/T0[42]/alias/clone18 的失败原文见 `812/815/756/792e/evf_lefthalf_fix`；本报告只做离线归并，不重新上机。
- 阈值/地址引用以 file 为准；PA = VA+0x3_00000000；本报告未修改除本文件外的任何文件，未写 NAND，未改镜像。
