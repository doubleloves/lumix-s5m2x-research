# round11 · row109.eSM 4B 候选（46→42）审计与上机前只读判据（u164）

> 2026-12-16｜**全程离线**：未连相机、未跑 stage/apply、未写 NAND/DRAM；只读 `work/compress_pr_app.bin`（V2.7，sha256 `75a4946f…`，capstone 5.0.7）、`work/round11/*`、`work/el3warm/*`、`analysis/321/322/443/686/704/816/819` 等。
> 地址口径：**file** = `work/compress_pr_app.bin` 文件偏移；`VA = 0x1_1CA36000 + file`；`PA = 0x4_00000000 + 32 位偏移`（项目记法 `0x4_…`）。本文指令地址写 **file**（如 `0x83B280`）；表/补丁地址写 PA。
> 证据等级：**◆证实**（逐指令/逐字节/现有真机日志直读）｜**◇强推断**（控制流+多源读数自洽，未在当前 run 单点动态证实）｜**○待证**（离线不能唯一确定，给读点/判据）。
> 交付边界：只写本文件与 `work/round11/read_pre_evf.py`（只读脚本）；未改其它文档/包。

---

## 0. 一页纸结论（10 条）

1. **地址/值/语义（◆）**：`0x4_1EAD64B0` 是 **list1[109] 行（row109）的 eSM 字段**，file `0x20A04B0`，当前 `2E 00 00 00`（46）。`2E→2A` = **eSM46→42**。row109 所在行基址 file `0x20A04A8` / PA `0x4_1EAD64A8`；整行 24 B = `{key=114, f4=14(MP4), eSM=46, fps=60, param=0x1_1EAD38F8}`。它不是“eSM 映射行”，而是**菜单/录制行**；eSM 经 T0/T1/T2..T6 间接映射到 SDM。
2. **谁读 row109.eSM（◆）**：全镜像只有 **4 个消费点**读 `row+8`（`0x83B280`）：`0x83B440`（填 sDriveInfo+0x1C）、`0x83E7D0`（写 eSensorModeRequest）、`0x83EA80`（行身份谓词）、`0x83EB20`（commit Request→Next→Current）。**预览/显示、文件/录制、AF/PD 全部经这 4 个点或经 T0/T1 表间接受影响**，不存在“只给预览读的 row109 副本”。
3. **row109 是活动录制/文件行（◆ 321 真机）**：321 在 60p 录制后读到 5 个独立对象全 46：VdOut 快照 `+0x94`=`0x4_11F2BDC4`=46、movieCtx `+0x94`=`0x4_15D28F74`=46、独立 sDriveInfo `0x4_15D28E94`=46、传感器侧 sDriveInfo `0x4_16E60234`=46、eSensorMode `0x4_16E602C0/C4/C8`=46/46/46；且 VdOutInfo=(14,60)、param 指针=`0x1_1EAD38F8` 与 row109 完全对齐。321 结论原话：**“快照是按当前行刷新的”**。
4. **改 row109.eSM 会连带改变（◆/◇）**：驱动链（snapshot/movieCtx/E78/E48/EA8/传感器侧 sDriveInfo）的 eSM 与 eSensorMode Current/Next/Request 全跟到 42（VdOutInfo 记录只含 f4/fps/flags/param，不含 eSM，不变）；T0 表不改，活动行解析槽从 `T0[46]=10` 换到 `T0[42]=18`（SDM10→SDM18）；T1 表不改，解析槽从 `T1[46]=0x1000000E(live)` 换到 `T1[42]=0x40000005(video)`；T2/T3/T4/T5/T6 的 42/46 值相同（不变）；VdOut[10]→VdOut[18]、SDM10→SDM18 链整体切换。**`0x4_11F2BDC4`（snapshot eSM）会跟着写**（静态链 0x4E09D0→E78/movieCtx→0x4E6150/0x956850→snapshot；321 实测快照随行）。
5. **B0 不是“只改预览行”**：D（文件构造器 `0x84E1A0`，opcode 0x68）与 C（预览 `0x84C470`）都读 snapshot+0x78 的 drive_info；A/B（录制/fill）读 movieCtx+0x78。321 已证 row109 是录制/文件行；322 的 P1（Option S + 仅 row109 4 B）直接让**取景**从满幅变半幅（P1 当时 SDM18 被 Option S 改成 h1v3，故取景半幅）；322 §6.3 的机制解释指出 row109 改 42 后录制路由会改走 `T0[42]=18→SDM18`（P1 录制本身未测，322 明说）。**因此不能假设 D/1080 文件链/PD 会保留。**
6. **预期效果（◇，需只读+行为证实）**：当前基线（361+T0[46]=10+A0+SDM18 原厂 h2v2+0x8E 诊断字节+NOP-1/2；无 A1）下，row109→42 使所有 60p 请求/活动行落到 eSM42→T0[42]=18→**SDM18 h2v2**；显示/发布几何预期从 `h/v=1/3, H=3408` 变 `2/2, H=3416`（W 仍 `Hact·h=6064`）。若源仍是 h2v2 3042（frame_desc w=3042/H3′），config 与源匹配 → **取景预期满幅**；若仍左半，则 3042 在源/生产者或显示下游（H3/H3′ 未解决）。
7. **最大风险 = 文件 1080 与 PD/AF（◇→强，历史+机制）**：当前 A 配置的 h1v3 产品只来自 eSM46→T0[46]=10→SDM10 的帧（prov：SDM10=883/2521，SDM18=0；`H1V3_ONLY_FRESH`）。row109→42 后 60p 无活动 eSM46 行（list1 仅 row109/110 为 46，row110=30p），`T0[46]=10` 悬空；D 文件链落 SDM18→VdOut[18]=3042/1718，**1080 文件链大概率丢失/异常**；PD 的 h1v3 源消失，60p PDAF 很可能失效；`T1` 类 live→video、eSensorMode 42 还会改 AF/PD 归属。历史 `T0[42]=10` 致命是“eSM42 video 类 + SDM10 h1v3”错配；B0 是“eSM42 video 类 + SDM18 h2v2”（原厂 MOV 形态），**fatal 概率低于 T0[42]=10，但 MP4 f4=14 + video 类是新组合，仍必须回归**。
8. **替代/更精确杠杆**：
   - 若只读显示 `snapshot_follows_row109=true` 且 row109→42 后 snapshot/movieCtx 也 42 → **B0 不可作为交付**（拿预览换 1080/PD）；应转 **B3 生产者/LDIV/h-mix/frame_desc** 或 **显示 flag=0/显示表** 路线；SDM23 路线（345/u156）为高风险诊断。
   - **A2b（eSM52）** 同样会改 row109（→52），若 snapshot 随行则 D 也被拖到 T0[52]=18→SDM18；风险不低于 B0，且 A2a 与 A0 不兼容。不要只投 A2a 不碰 row（u158 已判大概率仍左半）。
   - `T0[46]=7` 诊断（PA `0x4_1EAD48C8` `0A→07`）历史上已验证“取景满+录屏正常、失 h1v3/PD/1080”，可作为 B0 的机制对照而不动 row 身份。
   - 若只想验证“config 侧 3042 还是源侧 3042”：先跑 `read_pre_evf.py`（0 变量）+ evf2（C/D/A/B/DISP/MON）；**不要用无守卫 MMIO/frame_desc 探针**。
9. **“64/68”连带**：`T0[64]=0xFFFF`（未用）；list1[64]/[65]（row64/65，key 535/536，f4=14，eSM=68，fps 48）与 eSM68 族不受 row109 4 B 影响；row109 改 eSM 不动 key/f4/fps/param，也不动 eSM68/T0[68]。若指 row66/67→46（route A），那是另一条历史 fatal/花屏路线，不在 B0 内。
10. **下一步**：先按 §5 跑 `read_pre_evf.py`（baseline，最好在 60p 预览+录制后 warm boot 读）→ 判 `snapshot_follows_row`、`config_matches_row`、`frame_desc_source`；只有确认 **snapshot 不随行** 或 **接受失 1080/PD** 才考虑 B0 4 B；否则转生产者/显示路线。**回滚**：写回 `2E 00 00 00`（PA `0x4_1EAD64B0`）或冷启动；异常即拔电池。

---

## 1. 地址、当前值、结构与语义

### 1.1 row109 在哪张表（◆ file 直读）

- 菜单/录制行容器：**18 组，每组 16 B `{u64 arr, u32 count, u32 pad}`**，表头 file `0x209EBB8`（PA `0x4_1EAD4BB8`）。
- 容器 1（list1，键 0x209EBC8）：`arr = 0x1_1EAD5A70`（file `0x209FA70`），`count = 113`；行步长 **0x18（24 B）**。
- row109 = list1[109]：`0x1EAD5A70 + 109×0x18 = 0x1EAD64A8`（file `0x20A04A8` / PA `0x4_1EAD64A8`）。row110 = `0x4_1EAD64C0`。

**row109 原始字节（◆ file 0x20A04A8）**：

```
72 00 00 00  0e 00 00 00  2e 00 00 00  3c 00 00 00  f8 38 ad 1e 01 00 00 00
key=114       f4=14(MP4)   eSM=46       fps=60        param=0x1_1EAD38F8
```

**行结构（◆ 由 0x83B180/0x83B220/0x83B280/0x83B2D0/0x83B320 逐字段读取证实）**：

| 行偏移 | 字段 | row109 | 读取函数（file） | 说明 |
|---:|---|---:|---|---|
| `+0x00` | key | 114 (`0x72`) | `0x83B180`（按 key 扫行） | 菜单项 key；row110=115 |
| `+0x04` | f4 | 14 (`0x0E`) | `0x83B2D0`（`ldr w0,[row+4]`） | 13=MOV、14=MP4、15=ProRes、12=平台档 |
| **`+0x08`** | **eSM** | **46 (`0x2E`)** | **`0x83B280`（`ldr w0,[row+8]`）** | **本候选字段；`2E→2A`=46→42** |
| `+0x0C` | fps | 60 (`0x3C`) | `0x83B220`（`ldr w0,[row+0xC]`） | row110=30 |
| `+0x10` | param | `0x1_1EAD38F8` | `0x83B320`（`ldr x0,[row+0x10]`） | RCP/质量参数指针；row110 共用 |

邻近行对照（◆ file 直读）：

| 行 | file / PA | key | f4 | eSM | fps | param |
|---|---|---:|---:|---:|---:|---|
| list1[66] | `0x20A00A0` / `0x4_1EAD60A0` | 0 | 13 | 42 | 60 | `0x1_1EAD3B78` |
| list1[67] | `0x20A00B8` / `0x4_1EAD60B8` | 1 | 13 | 42 | 60 | `0x1_1EAD3BA0` |
| list1[94] | `0x20A0340` / `0x4_1EAD6340` | 118 | 12 | 42 | 60 | `0x1_1EAD3DA8` |
| list1[95] | `0x20A0358` / `0x4_1EAD6358` | 119 | 12 | 42 | 60 | `0x1_1EAD3DD0` |
| **list1[109]** | **`0x20A04A8` / `0x4_1EAD64A8`** | **114** | **14** | **46** | **60** | **`0x1_1EAD38F8`** |
| list1[110] | `0x20A04C0` / `0x4_1EAD64C0` | 115 | 14 | 46 | 30 | `0x1_1EAD38F8` |
| list1[64] | `0x20A0070` / `0x4_1EAD6070` | 535 | 14 | 68 | 48 | `0x1_1EAD3FD8` |

> 注：list1[64] 按基址算为 `0x1EAD5A70+64×0x18=0x1EAD6070`，file `0x20A0070` → PA `0x4_1EAD6070`；与 row66 邻近但无关。**row109 改 eSM 不触碰 row64/65 或 eSM68 族**（§4.4）。

### 1.2 row 如何被“选中”并读出 eSM（◆ 指令）

```
菜单/状态 → 0x83BA00(mode)                      ; 返回当前活动行 handle（内部 0x83B600 取配置、0x83A6E0 组装 {u64 handle,u32 key}、0x83B180 按 key 扫行）
  └ 0x83B280(handle)                            ; 0x83D7F0 按 handle 高位选 18 个容器之一；row = arr + (handle&0xffff)*0x18
        ├ 0x83B290 bl 0x83D7F0                  ; 容器选择（18 个 header 字面量在 0x83DA08..0x83DA90；容器1=list1@0x83DA38）
        ├ 0x83B2AC and w19,w19,#0xffff           ; 行号 = handle 低 16 位
        ├ 0x83B2C0 umaddl x19,w19,#0x18,x2       ; row = arr + idx*24
        └ 0x83B2C4 ldr w0,[x19,#8]               ; ★ 读 row+8 = eSM
```

- **handle 高位→容器**（`0x83D7F0`）：list1=容器1 对应 handle top nibble∈{1(bit27=0),2,4} 且 bits32-35∉{1,2}；容器 0/2..17 依 `0x83D7F0` 分支与 `0x83DA08..0x83DA90` 字面量映射。低 16 位是**行下标**（row109→0x6D），不是 key 114。`0x83B180` 的 key 扫描把 `{handle 模板,key}` 解析成 `handle|index`。
- **只有 4 处**调用 `0x83B280` 读 eSM（◆ 全镜像 BL 扫描）：`0x83B468`（在 `0x83B440` 内）、`0x83E7DC`（在 `0x83E7D0` 内）、`0x83EA8C`（在 `0x83EA80` 内）、`0x83EB34`（在 `0x83EB20` 内）。**不存在第 5 个 row.eSM 消费者**；所有 row109 影响都从这 4 点或 T0/T1 表发散。

### 1.3 per-eSM 表：42 与 46 的差异（◆ file 直读）

| 表 | 基址 file / PA | 42 值 | 46 值 | 52 值 | 说明 |
|---|---|---:|---:|---:|---|
| **T0** | `0x209E810` / `0x4_1EAD4810` | **18** | **7(stock) / 10(361+T0)** | `0xFFFF` | eSM→SDM；getter `0x83CCF0`（`ldr w1,[drive+0x1C]; T0[w1]`；T0 字面量 file `0x83CD10`→`0x1_1EAD4810`） |
| **T1** | `0x209E990` / `0x4_1EAD4990` | **`0x40000005`(video)** | **`0x1000000E`(live)** | `0xFFFF` | aux/TG class；getter `0x83CD20`（T1 字面量 file `0x83CD40`→`0x1_1EAD4990`），唯一读点 `0x4EA964`（函数 `0x4EA8F0` 内） |
| T2 | `0x20A1DB0` / `0x4_1EAD7DB0` | `0xFFFFFFFF` | `0xFFFFFFFF` | `0xFFFFFFFF` | 标志；同值 |
| T3 | `0x20A2050` / `0x4_1EAD8050` | 5994 | 5994 | `0xFFFF` | fps×100；同值 |
| T4 | `0x20A2130` / `0x4_1EAD8130` | 60 | 60 | `0xFFFF` | fps；同值 |
| T5 | `0x209E210` / `0x4_1EAD4210` | (2,1) | (2,1) | (2,1) | `0x4E09D0` 读 +4→drive+0x10；同值 |
| T6 | `0x209E510` / `0x4_1EAD4510` | (1,3) | (1,3) | (0,0) | `0x4E09D0` 读 +4→drive+0x14；同值 |

- **42/46 的完整注册差异 = 行字段（f4/key/param）+ T0 + T1 + T0/T1 解析后的 SDM 链（SDM 结构/slot/TG/VdOut/map）**（704 §一 ◆；本审计复核 T2–T6 同值）。因此 row109.eSM 46→42 的**表级变化只有 T0、T1**（加上 SDM 链）。
- **T0[64]=0xFFFF**（未用）；本候选不动 T0[64]/T0[68]。

---

## 2. 谁读 row109 / eSM：全链与连带面

### 2.1 四个直接消费点（◆ 指令）

| # | 消费者（file） | 做什么 | 下游 |
|---|---|---|---|
| 1 | `0x83B440(handle, out)`（`0x83B45C/468`） | 填 0x30 B sDriveInfo：`+0=f4`、`+0x1C=eSM`、`+0x20=fps`、`+0x24=flags`、`+0x28=param` | `0x4E09D0`（movie-apply 结构）→ `E78/E48/EA8` / `movieCtx+0x78/+0xA8/+0xD8`；对 C/D 的 snapshot 见下 |
| 2 | `0x83E7D0(handle)` | `eSM=0x83B280(handle)`；`cmp w19,#0x60; csel w19,w19,wzr,ne`（0x60 哨兵）；写 **eSensorModeRequest `0x1_16E602C8`** + 填 Request 记录 `0x1_0FA5E638`（0x18 B：+0=f4,+4=fps,+8=flags,+0x10=param） | 传感器模式状态机；`0x83E900`、`0x83EB20` |
| 3 | `0x83EA80(handle)` | 读 row eSM 与 0x18 B 记录，与 `eSensorModeCurrent`（`0x1_16E602C0`）及 Current 记录 `0x1_0FA5E608` 比较；返回是否“当前模式就是该行” | callers `0x837164/0x837198`（模式切换/一致性门） |
| 4 | `0x83EB20(mode)` | `0x83BA00(mode)`→`0x83B280`→`0x83E7D0`，然后 Request 记录→Next/Current 记录，eSM 写 **`0x1_16E602C4`(Next)/`0x1_16E602C0`(Current)** | callers `0x84CA50/0x84CA9C/0x94950C`（模式应用/提交） |

> `0x83E7D0` 的调用者：`0x83EA70`（thunk，被 `0x837450` 调）与 `0x83EB40`（`0x83EB20` 内）。`0x83B280` 的 4 个调用点即上表 1–4，无遗漏。

### 2.2 从 row109 到 movieCtx/snapshot/D/C（◆/◇）

```
0x4E09D0(out_struct)                          ; movie-apply 0x30 B 结构
  0x4E09E8 bl 0x837B40  → 当前 mode（0x11 或 0x27F5E0 分支；◆ 指令见 0x837B40）
  0x4E09F0 bl 0x838CC0  → 0x83BA00(mode)→活动行 handle → 0x83B5D0→0x83B440(handle, sp+0x20)（◆）
  0x4E0A3C str w20,[x19,#0x1c]                ; out+0x1C = eSM（w20 = sp+0x3C = sDriveInfo+0x1C）
  0x4E0A2C/30: T5[eSM]+4 → out+0x10；0x4E0A48/4C: T6[eSM]+4 → out+0x14；+0x18=3；0x4E0A5C.. +0x20=fps/+0x24=flag/+0x28=param
        │
        ├ 0x4E47B0: 对 E78 / movieCtx / movieCtx+0x78 / E48 / movieCtx+0xA8 / EA8 / movieCtx+0xD8 逐个调 0x4E09D0（◆）
        └ 0x4E6150: 世代轮换 E78→E48→EA8；E78→movieCtx+0x78；旧E78→movieCtx+0xA8；旧E48→movieCtx+0xD8（◆ 指令 0x4E61A0..0x4E6378）
              │
              ├ 0x956850()  : memcpy(snapshot 0x1_11F2BD30, movieCtx 0x1_15D28EE0, 0x168)  ; callers 0x8CA8FC/0x8CAB3C（显示提交回调首项）
              ├ 0x956820(x0) : memcpy(snapshot, [x0+0x10], 0x168)                         ; callers 0x4ECA3C/7C/CC48/CD08/0x84C7A4（事件/预览）
              └ 321 真机（12-04）：录制后 snapshot+0x94=46、movieCtx+0x94=46、E78+0x1C=46、传感器侧+0x1C=46、eSensorMode=46/46/46；
                    VdOutInfo=(14,60)、param=0x1EAD38F8 与 row109 对齐 ⇒ “快照是按当前行刷新的”。
```

- **C（预览）**：`0x84C470`（opcode 0x65/0x64）由 `0x84C790`（state0/2）调用；`0x84C790` 先 `0x956820(event_struct)` 刷新 snapshot，再 `0x9568B0`（返回 snapshot 基址）读 `+0x94` eSM 做计数；C 的 `req+0x20` 为 snapshot+0x78（字面量 `0x84C760`→`0x1_11F2BDA8`）。
- **D（文件）**：`0x84E1A0`（opcode 0x68）由 `0x84E4E0` state1（0x84E5F0）调用；`req+0x20` 同样为 snapshot+0x78（字面量 `0x84E450`→`0x1_11F2BDA8`）。
- **A/B（录制/fill）**：`0x4EBDA0`/`0x4EC180`（event 0/1/2）`req+0x20=movieCtx+0x78`（`0x4EBA9C`；`0x4EBA20` 写 req 三指针）。
- **321 与 686/792e 的口径差异（诚实注）**：321（12-04）在 60p 录制后直接读到 row109=录制行、5 对象全 46、VdOutInfo=(14,60)；后续 686/792e（12-13/14）在 60p 录制窗用 V-J/V-I 采样看到 eSM42（row66/67，录制/fill）与 eSM46（row109/110，文件/编码/预览）两族并存（eSM42≈53%、eSM46≈8–10%）。两种情形下 **row109 都是 eSM46 文件/预览链的一支、且 snapshot 由当前行/事件刷新（321）**；B0 改 row109→42 仍会把这一支拖到 42，故“snapshot/D 是否随行”必须以 `read_pre_evf.py` 实读（`snapshot+0x94`、`movieCtx+0x94`、`E78`）为准，不能只按 321 的单轮值外推。
- **A1 的历史含义**：A1 只把 C 的 `req+0x10/+0x18/+0x20` 从 snapshot 三元组改到 movieCtx 三元组；A/B 未变、D 未变、**row109 未变**，所以显示/发布几何的宽度仍 `W=Hact·h=6064`，左半不修（u158 §1.3）。这**不能**推出“改 row109 也无效”——row109 改的是活动行身份，会同时改 C/D/A/B 的 drive eSM 与 T0/T1；P1（322）正是 4 B 改 row109 就改变了取景。

### 2.3 显示/发布链（◆ 指令）

```
A/B/C/D → 0x8402F0 → 0x89F2A0 dispatcher
  ├ req+0x10/+0x18/+0x20 → ctx+0xB8/+0xC0/+0xC8（0x89F538/48/50）
  ├ monitor 0x89C0E0：0x89E31C 读 ctx+0xC0/+0xC8，调 0x83D770(1/2) 比较（0x89E358 cmp; 0x89E360 b.eq 0x89E464）
  └ 0x89C34C g_write 0x89B560 → 0x89B5B0 读 ctx+0xC8(drive_info)
        → 0x89B644 0x8AE420(flag=1) → 0x8AE654 → 0x83ECB0/0x83EC90 → 0x83CCF0(T0[eSM]) → 0x978230(SDM)
        → 0x8AE474..80: W=SDM+0x3E(Hact)*SDM+0x24(h); H=SDM+0x40(Vact)*SDM+0x26(v)
  独立发布入口 0x956970 → 0x8AE9D0 → 0x8AEAE8..B14 写 0x1_17053F18(W=Hact*h)/1C(H)/20(h)/24(v)；0x8AEA00/0C 同用 drive_info→T0→SDM
  显示表 0x1_1EAD8370（flag=0 分支 0x8AE444→0x84D420/0x84D510→SDM0/1）——改 0/1→10 历史无效（442）
```

- **0x8AE420/0x8AE9D0 的宽度恒为 `Hact·h`**：SDM10(361) `Hact=6064,h=1`→6064；SDM18 `Hact=3032,h=2`→6064；SDM7 同 6064；SDM23 6064。**B0 改的是 h/v 与 H（3408→3416）和 T0 指向，不改变 `Hact·h`**；它能修“左半”的原因是让 config（h2v2）与源（h2v2 3042）同代，而不是把 `Hact·h` 变大。
- **`0x89E31C` 一致性**只比较 ctx+0xC0/+0xC8；B0 后 C/D/A/B 的 drive 都同代 eSM42，理论上更一致（不再 42/46 混写），但仍需回归。

### 2.4 AF / PD / meta 面（◆/◇）

- **eSensorMode**：`0x4E0E80/0x4E0E88/0x4E0E8C/0x4E0E94/0x4E0F74/0x4E14B0` 等读 Current/Next/Request 及记录；`0x83EA80` 行身份谓词。改 row109→42 后 Current/Next/Request 预期 42/42/42，行记录仍 `{key=114,f4=14,fps=60,param=0x1EAD38F8}`（**f4/fps/param 不变**）。
- **T0/T1 消费**：
  - T0[eSM]：`0x34D870`（AF 状态机：`SDM[T0[eSM]]+0x8E`）、`0x89F364`/`0x4DFAF8`/`0x89BB94`/`0x8AE66C` 等；
  - T1[eSM]：`0x4EA964`（`0x83CD20`）在函数 `0x4EA8F0` 内读，结果存 `out+0`；该函数做模式/状态装配（语义未全解，◇）；`0x4EA8F0` 随后按值分支（0xE/0xC/0x5 等）处理。`T1[42]=0x40000005(video)` vs `T1[46]=0x1000000E(live)` 是 42/46 最大的类差异（历史 T0[42]=10 fatal 的最可疑点，443 §119.11.2）。
  - T5/T6：T5=(2,1)、T6=(1,3) 对 42/46 相同，不产生新差异；`0x4E09D0` 写入 drive+0x10/+0x14（实测 321：+0x88=1/+0x8C=3）。
- **PD 产品**：不是直接读 eSM，而是 `SDM[T0[eSM]]+0x8A/+0x8C/+0x8E` 决定 f0c/f28 与 44B 门；当前 A 下只有 eSM46→SDM10 h1v3 帧过门产 PD（prov：SDM10=883/2521，SDM18=0；`H1V3_ONLY_FRESH`）。B0 后 60p 活动行全是 eSM42→SDM18（`+8E` 即使=1，f0c/f28 仍 0），**h1v3 PD 源消失**，60p PDAF 很可能失效（◇→强；需 prov/exit + 行为回归）。
- **meta/身份**：未发现按 row109 索引的独立 meta 表；row109 的 key/f4/fps/param 随行不变。`0x83EA80` 的行身份同时比较 eSM 与 0x18 B 记录（f4/fps/flags/param）：row109 的记录（f4=14、param 0x1EAD38F8）与 row66/67（f4=13、param 0x1EAD3B78/BA0）不同，eSM 同 42 也不会误判为同一行；但任何“按 eSM 查 class”的消费者（T1/T0/VdOut 一致性/`0x4EA8F0`）会看到 42。
- **64/68 相关**：T0[64]=0xFFFF；eSM68 行（list1[64]/[65]，row64/65，key 535/536，f4=14，fps=48）及 T0[68] 不在 row109 链上，B0 不影响；若问题中的“64”指 row66/67→46（route A），属历史 T0/行冲突路线，不在 B0。

---

## 3. 预期效果推演（B0：row109.eSM 46→42，当前基线）

> 当前基线（按 u158/322 记录）：361 A/B（SDM10 h1v3 + T0[46]=10）+ A0 + SDM18 原厂 h2v2（仅 +0x8E=1）+ NOP-1/2；**无 A1**。若实际基线含 A1 或其它差异，以下读点仍适用，预期 h/v 以实读为准。

### 3.1 预期对象变化（◇，读脚本逐项验证）

| 对象 | 基线预期（row109=46） | B0 后预期（row109=42） | 依据 |
|---|---|---|---|
| row109.eSM | 46 (`2E`) | **42 (`2A`)** | file `0x20A04B0` 直读 |
| row110.eSM | 46 | 46（不动） | file `0x20A04C8` |
| T0[42]/T0[46]/T0[52] | 18 / 10 / `FFFF` | 18 / 10 / `FFFF`（不改表） | T0 只读、无 app 写者（686） |
| T1[42]/T1[46] | `0x40000005` / `0x1000000E` | 同（不改表；row 解析改用 42 槽） | T1 getter `0x83CD20` |
| snapshot+0x94 (`0x4_11F2BDC4`) | 46（录后 warm boot；idle 可能 0/旧值） | **预期 42**（若随行；321 快照随行 + 静态 0x4E09D0/0x4E6150/0x956850） | 321；`0x4E09D0`→`0x4E6150`→`0x956850`/`0x956820` |
| movieCtx+0x94 (`0x4_15D28F74`) | 46（或 42，视当前活动行/事件） | 预期 42 | 同上 |
| E78/E48/EA8 +0x1C | 46（ROW109 族） | 预期 42 | `0x4E09D0` |
| 传感器侧 sDriveInfo (`0x4_16E60234`) | 46 | 预期 42 | `0x83B440`→`0x4E09D0` |
| eSensorMode C/N/R (`0x4_16E602C0/C4/C8`) | 46/46/46 | 预期 42/42/42 | `0x83EB20` |
| VdOutInfo C/N/R 记录 (`0x4_0FA5E608/620/638`) | (14,60) | 仍 (14,60)（f4/fps 未变） | `0x83E780` |
| 发布几何 `0x4_17053F20/24/1C` | 1/3, H=3408（若 config 跟 SDM10） | **2/2, H=3416**（若 config 跟活动行→SDM18） | `0x8AE9D0`/`0x8AE420` |
| 发布 W | 6064 | 6064（不变） | `W=Hact·h` |
| frame_desc `+0x20/+0x24` | 3042/1718（H3′ 预期）或 6064/…（H3） | 不变（源侧未改） | 只读脚本 |
| SDM10/SDM18 | SDM10 h1v3(6084/1138,h1v3；+8A=1,+8C=0,+8D=1,+8E=1；+7C=0，sdm7c 已回滚)；SDM18 h2v2(3042/1718,h2v2；+8C=1,+8E=1 诊断字节；stock 8E=0) | 表未改，值不变；只是活动行/T0 指向 SDM18 | file + 361/819 |
| PD 产品（prov/exit） | h1v3 eSM46/SDM10 少数帧产 PD | 预期 0（或大幅下降） | u158/PD 报告 |

### 3.2 取景宽度：满幅还是仍左半？

- **若 H-merge 模型成立（◇）**：B0 让 config 变 SDM18 h2v2（`W=3032×2=6064`，`H=1708×2=3416`），与源 3042（h2v2）匹配 → **取景满幅**（3042 仍在源侧，但被 config 正确解释为 6064 宽，不再是 3042 进入 6064 画布的左半）。P1 的“半幅”是 Option S 把 SDM18 改成了 h1v3，不能否定当前原厂 SDM18 h2v2 的 B0。
- **若取景仍左半**：说明 3042 在**源/生产者（H3）或源窗口（H3′）**，row109 只改了 config；此时读 `frame_desc`：`+0x20=3042/3032` → H3′；`=6064` 且缓冲右半空 → H3。转 B3（LDIV/h-mix/生产者/显示源窗口），不要再在行/T0 上加码。
- **A1 的教训**：A1 改 C 三槽后仍左半，是因为 (a) 宽度 `Hact·h` 恒 6064，且 (b) 没有消除 42/46 混写（D/A/B 仍按原行）。B0 不同：它把**活动行身份**改掉，所有请求同代 42；P1（322）已证 4 B row 改动会改变取景。因此“A1 无效”不能推出“B0 无效”。

### 3.3 若 snapshot 不随行（替代情形）

若只读显示 row109=42 但 `snapshot+0x94`/`movieCtx+0x94` 仍 46（例如 snapshot 由独立事件 payload 刷新、未随行）：
- 则 D/文件仍走 eSM46→T0[46]=10→SDM10 h1v3（1080 文件可保留）；B0 可能只影响显示/eSensorMode/部分路径；
- 但 P1/321 证据提示“快照随当前行刷新”，此情形概率低；**以 `read_pre_evf.py` 的 `snapshot_follows_row109` 为准**。若出现，需再核 `eSensorMode`/`E78`/`publish` 谁跟着变，不能仅凭 row 字段判。

---

## 4. 风险 / 连带 / 替代

### 4.1 不可接受风险（建议先按“会连带”处理）

1. **1080 文件链丢失（◇→强）**：当前 1080 文件依赖 `eSM46→T0[46]=10→SDM10 h1v3`（361+T0+A0；688/h1v3_final_scope）。row109→42 后：
   - D 的 drive eSM=42 → `T0[42]=18` → SDM18 (3042×1718, h2v2) → VdOut[18]=3042；文件链不再走 SDM10 h1v3；
   - `T0[46]=10` 仍留在 DRAM，但 60p 活动行不再解析到 46（row110 是 30p MP4；切到 30p MP4 仍会走 SDM10 h1v3，反而形成不一致）；
   - 历史 T0[46]=7 诊断（等价于 config 回 h2v2）已观察到“文件失去 1080、PD 失 h1v3”；B0 若 snapshot 随行，预期同族结果（或 1072/报错，需实测）。
2. **PD/PDAF 源消失（◇→强）**：prov 证当前 PD 只来自 eSM46/SDM10 h1v3 帧（SDM10=883/2521，SDM18=0）；B0 后 60p 活动行全 42，h1v3 帧消失，PD 产品预期为 0 或骤降；60p 不合焦/失 PD 可能复现（与用户当前“60p 不合焦”叠加，无法区分 B0 影响，需 prov/exit 探针）。
3. **T1 类/行身份冲突（◇）**：`T1[46]=live`→`T1[42]=video`；row109 的 f4=14(MP4) 与 video 类组合是历史未测组合。T0[42]=10/route A 的 fatal 是“video 类 + h1v3 SDM10”错配；B0 是“video 类 + 原厂 SDM18 h2v2”（原厂 MOV 行都是此类），fatal 概率较低，但 `0x4EA8F0`、`0x4DFAA0`、VdOut/编码器一致性仍可能报错。
4. **AF/PD 归属变化**：eSensorMode Current 42、T0[42]/SDM18；`0x3830A0` 门/`f_entry` 归属可能从 eSM46 变 eSM42；`0x34D870` 对 eSM42 返回 SDM18+0x8E=1（若 SDM18+0x8E 仍=1），6F0 状态机可能变化；须做 AF/PD 回归。
5. **状态不一致**：row109 改 42 后，row110 仍 46、T0[46]=10 悬空；eSM52/A2 表项可能与 A0 冲突（若后续再叠加 A2b）。

### 4.2 能否“只改预览行”？

**不能**（在没有新解耦机制的前提下）：
- row109 是**活动录制/文件行**（321 真机 5 对象全 46、VdOutInfo=(14,60)、param 对齐 row109）；C 预览与 D 文件共用 snapshot+0x78 drive_info；A/B 用 movieCtx+0x78。改 row109.eSM 会同时改 D 与 C 的 drive。
- 行表里没有“预览专用 eSM 字段”；预览/文件/录制的区分来自**请求构造器/状态机**（C/D/A/B）与 `0x84E4E0` state0/1/2，不是 row 字段。`0x84C790`（C）与 `0x84E5F0`（D）都依赖同一个 snapshot/活动行。
- A2b（eSM52）是唯一“独立 eSM”设计：A2a 把 C 三槽改到 E78/E48/EA8（eSM52），并把 row109/110 改 52 让状态/显示注册；**但若 snapshot 随行，row→52 仍会把 D 拖到 T0[52]=18→SDM18**；若不让 snapshot 跟行，则 C 的 eSM52 与显示/config 可能脱节（u158 判“只投 A2a 不碰 row 大概率仍左半”）。A2a 与 A0 不兼容（README 明令）。**故 A2b 风险 ≥ B0，且更复杂。**

### 4.3 替代路线（排序）

| 路线 | 做什么 | 预期 | 代价/风险 | 定位 |
|---|---|---|---|---|
| **R0 只读先导** | 跑 `read_pre_evf.py` + 既有 evf2（C/D/A/B/DISP/MON） | 定 `snapshot_follows_row`、`config_matches_row`、`frame_desc_source`（H3/H3′） | 0 变量、只读 | **首选，先做** |
| **B3 生产者/源窗口** | 先 live 读 `begin_in+0xB34`、`begin_res+0x08/09`、CE pipe `+0x2CC/+0x430`、`0x16003000`（MMIO 需专门安全站/EL3，不在本脚本）、`frame_desc+0x20/+0x24`；若源仍 3042 → 修 LDIV/h-mix/显示源窗口 | 若源 3042→6084，可保 h1v3/PD/1080 且满幅 | 中高；MMIO 不能直接 stage；需 F1.8/F22/30p 对照 | 若 B0 被否，转此 |
| **显示 flag=0/显示表路线** | 读/试 `0x8AE444` 分支与显示表 `0x1_1EAD8370`/`movieCtx+0x3C`；历史改 0/1→10 未修 | 低（442 负；但 361 基线上可能需重测） | 低-中 | 仅诊断 |
| **A2b（eSM52）** | A2a + row109/110→52 | 若 snapshot 不随行，可隔离预览；若随行，D 也被拖 52 | 高；与 A0 不兼容；行/状态未注册 | 备选，风险高 |
| **T0[46]=7 诊断** | PA `0x4_1EAD48C8` `0A→07` | 已知：取景满+录屏正常；失 h1v3/PD/1080 | 低（4 B）；仅诊断 | 验证“config→h2v2 即满幅”的对照 |
| **SDM23 路线** | T0[46]=23 + u156 S1–S8 | 满宽但竖窗/颜色/PD 网格高风险 | 高；345 有花屏/fatal 史 | 不建议先做 |

### 4.4 64 / 68 / 其它字段连带

- **T0[64]=0xFFFF**、row64/65（eSM68，fps 48）及 eSM68 族：与 row109 无表级/行级耦合；B0 不改。
- **row109.key/f4/fps/param**：不改；VdOutInfo 记录仍 (14,60)；`0x83EA80` 行身份记录与 row66/67 不碰撞。
- **T2/T3/T4/T5/T6**：42/46 值相同；B0 不改表值，故无表外溢（与 T0[42]=10 改 46 行不同）。
- **T0[46]=10 悬空**：仅 row110（30p MP4）仍引用 eSM46；如果用户切 30p MP4，会走 SDM10 h1v3（当前基线已如此）；B0 后形成“30p 走 SDM10、60p 走 SDM18”的分裂，需回归 30p。
- **meta/编码器**：`0x4EA8F0` 的 T1 值、`0x4DFAA0` 一致性、`0x8CEAA0` fill 描述符、VdOut[10/18] 等都会随 T0/T1 变化；需 exit/prov/fill 读点回归。

---

## 5. 上机前 0 变量只读 + 单变量 A/B 判据 + 回滚

### 5.1 只读脚本 `work/round11/read_pre_evf.py`

**用法**（只读，0 变量；服务模式 04DA:2370；不依赖 probe）：

```bash
cd <workdir>
# 离线自测（不连相机；FakeCam 五组断言，应 PASS）
.venv-mac/bin/python work/round11/read_pre_evf.py --self-test

# 真机基线/单变量轮（建议 60p 预览+录制 10 s → 电源周期 → 服务模式后读）
.venv-mac/bin/python work/round11/read_pre_evf.py \
    --out work/round11/read_pre_evf_baseline.json \
    --log work/round11/read_pre_evf.log

# B0 轮（同样姿势）：
.venv-mac/bin/python work/round11/read_pre_evf.py \
    --out work/round11/read_pre_evf_b0.json
```

- 参数：`--out`（JSON）、`--log`/`--no-log`、`--cap48`（默认 160；标量约 33 次 0x48，块读走 0x5C）、`--self-test`、`--fake baseline|b0|decoupled`（离线演示）、`--no-human`。
- 安全：只调用 `Cam.read48/read_bytes`；所有 PA 经 36 位窗口校验；`frame_desc` 指针必须 high32∈{1,4}、low32∈[0x08000000,0x20000000) 且不在 MMIO 窗 `[0x16000000,0x17000000)`；空/越界/读失败一律 SKIP，不 fault；不写、不跑 stage/apply、不读 0x1600xxxx/0x1648xxxx LDIV/CE/DISP 寄存器；LDIV 仅读 `0x4_0F82xxxx`/`0x4_15D60Axx`/`0x4_160992Bx`（其中 shadow B8 是 819/af_read 已验证的 0x48 读点）。
- 已离线自测：`--self-test` **PASS**（baseline / B0 / 解耦 / 坏指针+MMIO 窗+cap48 / human+JSON；FakeCam 写调用=0）。

### 5.2 脚本读点与判读表

| 项 | PA / 读法 | 基线期望（当前 A：row109=46） | B0 后期望（row109=42） | 判读 |
|---|---|---|---|---|
| row109.eSM | `0x4_1EAD64B0`（u32）；`0x4_1EAD6490+0x60` 窗口（row108..111，含 row109 前后各 24 B） | 46 (`2E`) | **42 (`2A`)**（证明 B0 生效） | 与 row110=46、row66/67=42 对照 |
| T0[42/46/52] | `0x4_1EAD4810+4i`；T0/T1 块 | 18 / 10 / `FFFF` | 18 / 10 / `FFFF`（不改） | T0[46]=10 是 361+T0；stock=7 |
| T1[42/46/52] | `0x4_1EAD4990+4i` | `0x40000005` / `0x1000000E` / `FFFF` | 同 | live↔video 类差异 |
| T2/T3/T4/T5/T6 | 块读 | T2=`FFFF`；T3=5994；T4=60；T5=(2,1)；T6=(1,3) | 同 | 证明表外溢=0 |
| snapshot eSM | `0x4_11F2BDC4`；`0x4_11F2BD30+0x168` | 46（录后 warm boot；idle 可能 0） | 预期 42（随行） | **核心**：`snapshot_follows_row` |
| movieCtx eSM | `0x4_15D28F74`；`0x4_15D28EE0+0x168` | 46（或 42，若活动行不同） | 预期 42 | 与 snapshot 对照；`movie_ctx3c` |
| E78/E48/EA8 | `0x4_15D28E94/E64/EC4`；`0x4_15D28E48+0x98` | 46 | 预期 42 | 独立 sDriveInfo 世代 |
| 传感器侧 sDriveInfo | `0x4_16E60234`；`0x4_16E60200+0x100` | 46 | 预期 42 | 321 第 5 对象 |
| eSensorMode | `0x4_16E602C0/C4/C8` | 46/46/46 | 预期 42/42/42 | 传感器状态机；AF/PD 归属 |
| VdOutInfo | `0x4_0FA5E608/620/638` 记录 | (14,60) | (14,60)（不变） | 行身份仍 row109 |
| 发布几何 | `0x4_17053EF8..0x3F4F`（flag@3EFC） | `h/v=1/3, H=3408, W=6064`（若跟 SDM10）；off 按 SDM10 | 预期 `2/2, H=3416, W=6064` | `config_matches_row`；不明则查 config 跟随对象 |
| frame_desc | 表 `0x4_0FABD318` 4×u64 → 守卫解引用 `ptr+0x20/+0x24` | 3042/1718（H3′）或 6064/…（H3） | 不变 | `frame_desc_source`；决定 B3/显示路线 |
| LDIV/源字段 | `0x4_0F820B34/B38/B64/B65`、`0x4_15D60A54/55`、`0x4_160992B8/B9`（DRAM/SM shadow；后者是 819/af_read 既有 0x48 读点，不属 0x1600xxxx LDIV/CE 寄存器窗） | idle 值（服务模式可能复位；不能代表录制期） | 同 | 仅旁证；live 需专门安全读点 |
| SDM10/18 | `0x4_1EAF9F60+0xC0`、`0x4_1EAF9960+0xC0` | SDM10 h1v3（+8A=1,+8C=0,+8D=1,+8E=1；+7C=0，sdm7c 回滚）；SDM18 h2v2（+8C=1；+8E=1 为诊断字节，stock 0） | 表未改；值不变 | 361/A0/8E 基线核对 |
| 显示表 | `0x4_1EAD8370` 16×u32 | `[0,1,0,0,14,12,14,12,0…]` | 同 | 基线核对 |

**判读规则**（脚本 `verdict`）：
- `config_matches_row`：`publish(h/v,H)` 是否等于活动行 eSM 经 T0 的预期。`1/3 & H=3408` ↔ SDM10；`2/2 & H=3416` ↔ SDM18；`1/3 & H=4026` ↔ SDM23。
- `snapshot_follows_row109`：`snapshot+0x94 == row109.eSM`。true = 快照随行（B0 会拖 D）；false 且 snapshot=46/row=42 = 解耦（少见，需查 `movieCtx/E78` 谁跟）。
- `frame_desc_source`：`HALF_3042/3032` = 源窗口/描述符半幅（H3′）；`FULL_6064` = 写侧/生产者半幅（H3）。
- 若 `config_matches_row=true` 且取景满幅：B0 的“config 侧”机制成立；若仍左半：源/生产者/显示下游问题，转 B3。
- 若 `snapshot_follows_row=true` 且 row=42：D 文件链已切 eSM42/SDM18；必须同时判文件 1920×1080 与 PD/AF，**不可只看取景满幅就交付**。

### 5.3 单变量 A/B 上机判据（若决定试 B0）

**改动**：仅 PA `0x4_1EAD64B0` `2E 00 00 00 → 2A 00 00 00`（file `0x20A04B0`；4 B；DRAM-only；NAND 零写）。同轮只改这一个变量；不动 T0/SDM/A0/A1/NOP/row110。

| 判据 | 通过（可继续） | 失败/回滚 |
|---|---|---|
| 写入回读 | `0x4_1EAD64B0=2A`；row110/row66/67/T0/T1 未变 | 回读不符先查 stage/EL3 |
| 发布几何 | `2/2, H=3416, W=6064`（config 跟活动行→SDM18） | 仍 1/3,H=3408 → 显示不跟 row，B0 无意义 |
| 取景 | 满幅（宽~6064 或 3042 源被正确铺满）；不花屏/不震动 | 仍左半 → 源/生产者（H3/H3′），转 B3；黑屏/掉线立即拔电池 |
| 1080 文件 | 1920×1080 全幅、可播、不报“请关闭相机” | 3042/1072/花屏/报错 → **B0 不可交付**，回滚 |
| PD/AF | 60p 有 PD/对焦改善或至少不退；prov/exit `f_entry` eSM46/SDM10 仍 >0 或新归属明确 | PD=0/明显退化 → B0 失 PD，回滚（或仅作诊断） |
| 录制稳定性 | 10 s 无报错、无 fatal、可停 | 报错/fatal/掉线 → 回滚/拔电池 |
| 静照/30p | 静照正常；30p 正常（注意 row110 仍 eSM46→SDM10） | 异常 → 回滚 |

**明确的反例/证伪条件**：
- 若 `snapshot_follows_row=true`（即 row109→42 后 snapshot/movieCtx 42）且 1080/PD 坏 → B0 是“拿 1080/PD 换取景”，**不接受**；不应再叠 A2b（同源耦合）。
- 若取景仍左半而 `0x17053F20/24/1C` 已是 2/2/3416 → 3042 在源/源窗口/下游（H3/H3′），行/T0 不是根因；转 B3。
- 若 `0x17053F20/24` 仍 1/3/3408（row=42 但 config 未变）→ 显示/config 不跟活动行（或只跟另一对象），先查 publish 写者/evf2，不要继续。

**回滚**：写回旧值 `2E 00 00 00`（PA `0x4_1EAD64B0`，同一 EL3/DRAM 写通道）或**冷启动/拔电池**（row 改在 DRAM，掉电回原厂；T0 等其它补丁也回原厂，需按基线重建）；NAND 零写、无持久化风险；若异常（黑屏/掉线/震动/报错）立即拔电池，不反复重试。

### 5.4 只读轮（上机前必须）清单

1. 冷启动 → 基线（361 A/B + T0 + A0 + SDM18+0x8E + NOP-1/2；**无 A1**）→ 60p 预览 10 s（含/不含录制各一轮；最好含 10 s 录制）→ 电源周期 → 服务模式 → 跑 `read_pre_evf.py --out …baseline.json`。
2. 记录：`snapshot_follows_row109`、`config_matches_row`、`frame_desc_source`、publish h/v/H、SDM10 +0x7C/8C/8E、SDM18 +0x8E、eSensorMode、`movieCtx+0x94`、`E78`。
3. 若 `config_matches_row=true` 且 `snapshot_follows_row=true`：B0 预期 = “取景满 + D/PD 跟随 42”；先与负责人确认是否接受失 h1v3/PD/1080，再决定是否投 4 B。
4. 若 `config_matches_row=false` 或 `frame_desc_source=HALF` 且 publish 已 2/2：转 B3/显示路线，不投 B0。
5. 与既有 evf2（C/D/A/B/DISP/MON）联读：确认 C 是否逐帧运行、D 的 snapshot eSM、A/B 的 movieCtx eSM、monitor 一致性；evf2 未上机前不要把“C 未运行”当已证。

---

## 6. 证据等级与未决

| 结论 | 等级 | 依据 |
|---|---|---|
| `0x4_1EAD64B0` = list1[109] eSM，当前 46；行结构/字段 | ◆ | file `0x20A04A8..4C0` 直读；`0x83B280` 等指令 |
| `0x83B280` 仅 4 个 eSM 消费点；row→sDriveInfo/eSensorMode 链 | ◆ | BL/B 扫描 + 逐指令（`0x83B280/0x83B440/0x83E7D0/0x83EA80/0x83EB20/0x4E09D0/0x4E6150/0x956820/0x956850`） |
| T0/T1 42 vs 46 差异；T2–T6 同值 | ◆ | file 直读 + getter `0x83CCF0/0x83CD20` |
| 321 中 row109 是录制行；5 对象全 46；快照随行 | ◆（真机 12-04） | `analysis/321` §4 |
| 后续 60p 中 eSM42（录制/fill）与 eSM46（文件/预览）并存；P1 仅 4 B 改 row109 使取景半幅 | ◆/◇ | 686/792e/322；P1 录制未测 |
| row109→42 后 snapshot/D 也变 42（B0 连带失 h1v3/1080/PD） | ◇→强（机制+321+322） | 需 `read_pre_evf.py` 实读确认 snapshot/movieCtx/E78 是否 42 |
| 当前基线 display config 跟 SDM10（1/3,H=3408）还是 SDM18 | ○ | `0x17053F10..+0x28` 实读（脚本） |
| 3042 在源/生产者（H3）还是描述符（H3′） | ○ | `frame_desc+0x20/+0x24` 实读（脚本） |
| B0 是否 fatal / 60p 录制能否 10 s / 30p 影响 | ○ | 必须上机单变量；历史类冲突只作风险提示 |
| LDIV/h-mix 录制期 live 值 | ○ | 服务模式 idle 不可代表；需专门安全 live 读（MMIO 不在本脚本） |

**不要做**：不要未做只读就投 B0；不要把 A1 的失效当作“row 改动无效”；不要为了保 1080 同时改 row109 与 T0/D；不要在未做 evf2/prov 回归前把“取景满幅”当交付；不要用无守卫 MMIO/frame_desc 探针（v95evf 黑屏事故）。

---

*交付：本文件 + `work/round11/read_pre_evf.py`（只读；`--self-test` 离线 PASS）。所有指令/字节来自 `work/compress_pr_app.bin` 直读；真机行为引自 321/322/819 等既有记录，未上机验证处标 ◇/○。*
