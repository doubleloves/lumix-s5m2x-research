# round11 · CE imgpipe / RSZ / IPU 源窗与缩放、LDIV/h-mix、H3 vs H3′ 的最新离线判断（u192）

> 2026-12-16｜**全程离线**：只读 `work/compress_pr_app.bin`（V2.7，sha256 `75a4946f…b333`，36,160,000 B；capstone 5.0.7）、`work/round11/{evf_upstream_3042,evf_left_half_deep,evf_lefthalf_fix,fd_source_geom,sdm23_route,h1v3_final_scope,geom2_probe_plan,ONCAMPAIGN_20261216}.md`、`analysis/{334,337,386,398,417,453}` 相关节。**未连相机、未跑 stage/apply、未写 NAND/DRAM/MMIO、未改其它文档**；临时脚本在 `/tmp/u192/`，只写本文件。
> 地址口径：**file** = app 镜像文件偏移；VA = file + `0x11CA36000`；PA = VA + `0x3_00000000`（项目记法 `0x4_…`）；MMIO `0x1600xxxx` 不加 `0x4_`。文中指令地址写 **file**；数据/DRAM 地址写 VA 与 PA。**本报告所有"上机读点"均为 DRAM（PA `0x4_00000000..0x4_7FFFFFFF`），不含 MMIO**。
> 证据等级：**◆证实**（逐指令/逐字节/既有真机直读）｜**◇推断**（静态+多源，未 live 单点）｜**○待证**（离线不能唯一确定，给读点/判据）。
> 与 u182 的关系：u182 已排除显示描述符/VIF/DISP/裁剪/VdOut/PUB/GW 半宽，只留 H3 与 H3′ 收窄版。本文把 H3′ 收窄到 **CE imgpipe（SEN→…→IPU→RSZ→MEM）**，新增：(1) CE pipe/usecase 两张 DRAM 表的地址与字段图谱（可作为新的上机只读点）；(2) 源几何在 CE 链内的传播路径与写者/读者；(3) LDIV/LRSB 寄存器名表与写入链（含 SEN ctx 里的 LDIV ctrl 块）；(4) H3/H3′ 的可区分读数与 v95geom3 建议。

---

## 0. 一页纸结论（12 条）

1. **CE imgpipe 的几何是"链内传播"的，不在显示描述符，也不直接读 SDM/H_win（◆/◇）**：每个 CE 容器（pipe 索引；CID 存于 `+0x04`）在 pipe 表里占 `0x2D0 B`，`det_img_info` 从**上游容器**复制 `global_in`+`strip_info_r`+`in_format`（`0xA73058–0xA73068`、`0xA7311C–0xA73148`），从**下游 MEM 容器**取 `global_out`（`0xA7306C–0xA730E4` 的 5 项表 `ctx+0xD84`）；`ipu_set_config_w` 的 `in_frame.w/h/stride` 直接取**上游 ctx `+0x00/+0x02/+0x04`**（`0xA2F424–0xA2F450`，即 334 的 `0xA2F44C` 一带）。全链无 `0x978230`（SDM 查表）、无 `H_win` 读取（复核 u182 §1.1）。
2. **两张新的 DRAM 只读表（◆ 地址，◇ 内容）**：
   - **CE pipe 表**：VA `0x1_17875938`（PA `0x4_17875938`），stride `0x2D0`/pipe 索引（`+0x04`=CID）；字面量 `0x117875938` 有 363 处字面量引用（含 `0xA73038`、`0xA73FDC`、`0xA5D820`、`0xA2F34C`）。
   - **usecase/流程表**：VA `0x1_172E5FE0`（PA `0x4_172E5FE0`），stride `0x2E0`/usecase，最多 32 项（`CE_ImgPipe_RegisterCallback` 0x9CA6B0：`cmp w20,#0x1f`）；`+0x00` state（0/7 视为未启），`+0x04..+0x13` 为 **8×s16 链内 pipe 索引**（`0x9CA7C8–0x9CA814`）。`[usecase+0x04..]` → pipe 索引 → 容器，**不用猜 CID** 就能找到预览链。
3. **RSZ 源/输出窗字段（◆ 字段偏移；◇ 4 元组次序）**：pipe entry `+0x30..+0x3F`=`img_in`，`+0x84..+0x93`=`global_in`，`+0x94..+0xA3`=`global_out`，`+0xA4..+0xE3`=`strip_info_r`，`+0xE4..+0x123`=`strip_info_w`（h_pix 各 4×u16 等），`+0x128` in_format、`+0x12C` out_format、`+0x124` total_unit_num、`+0x138` strip_num、`+0x139` target_strip_num、`+0x7C` state、`+0x13C` overlap；偏移来自 `det_img_info` dump（`0xA7390C–0xA73D04`）与 `ce_imgpipe_rsz_release_resource` 日志（`0xA7B160–0xA7B1AC`）。每容器另有 `ctx=[entry+0x28]`：**MEM 元素**的 zoom/rsz 配置 `conf_p` 在 `ctx+0x688`（`0xA5D95C–0xA5D9BC`，`ce_imgpipe_mem_set_zoom_rsz 0xA5D810` 写入并调 `ce_imgpipe_calc_zoom 0x9DAC10`），其 `+0x20..+0x2C` 由 `img_in` 填成 `rsz_in`；`+0x94..+0xA0` 先与 `img_in` 同值再被调整（`0xA5D9AC–0xA5D9B0`）。**RSZ 元素**的 `set_config 0xA73F90` 读自身上下文 `ctx+0x10..0x28`/`+0x38..0x60`，并写 per-unit 表 `0x4_17375C60`（见 §1.4）。
4. **"取半幅"的静态可能**：RSZ 的源窗宽度不是自己算的（无 SDM/无 H_win），它=上游 `strip_info_r.h_pix`/`img_in.w` 传来的值；输出窗=下游 MEM `global_out`/`rsz_out`。因此 **H3′ 的"源窗=3042"若要成立，必须上游 SEN/ISP 先传 3042**；而"源窗=3042 且输出=960"会把 3042 列**拉伸到整屏**（不是左半留白）⇒ **"RSZ 源窗取半"不直接产生左半**。能产生"左半有图+右半空"的只有两类：(a) 配置按全宽 6064/显示 960，但实际有效列只有 3042（**H3/数据半幅**）；(b) **输出侧**只写 3042/480 列进 960 缓冲（**H3′-out**，`rsz_out/global_out.w` 或 `strip_info_w.h_pix` 取半）。**H3 仍显著优先，但 H3′-out 需用新读点排除**。
5. **LDIV 是 SEN（传感器接口）块，不是显示块（◆）**：寄存器名表 `0xF2C5A0` 给出 `0x16003000+ch*0x200` 的完整字段：`+0x00 LDIVTRG/+0x04 LDIVPAEN/+0x08 LDIVCTL/+0x0C LDIVIV/+0x10 LDIVIHW/+0x20..3C LRMD[0..7]/+0x40..5C PMD[0..7]/+0x60..7C OH[0..7]/+0x80..9C OHW[0..7]/+0xA0 LDIVOVW/+0xA4 INTENB/+0xA8 INTFLG/+0xAC OH2/+0xB0 OHW2`；`LRSB 0x1600FE00`：`TRG/CTL/LRSBH[0..1]/LRSBHW[0..1]/LRSBOVW`（`0xF0C7E8–0xF0C850`）。**⇒ 旧文 "LDIV=行分割" 更准确的语义是：LDIV 把一行切成最多 4 段输出（OH/OHW/OVW 定义每段水平偏移/宽度和垂直宽度），`strips` 再沿 CE 链传播。**
6. **LDIV 的写者（◆ 调用链）**：`ce_imgpipe_sen_set_config`（file `0xA84660`）→ HAL `0x10944D0`（LDIV ctrl，按输出号 0..3 调 2 次/4 次，`0xA85028/0xA85080`）、`0x1094F40`（`0xA85154`）、`0x1096B30/0x1096C80/0x1096CC0`、`0x1097440`（LRSB，`0xA854C0`）。配置源是 **SEN ctx 的 `+0x3F8` 起 4×0x78 B LDIV ctrl 块**（`0xA84914` 拷到栈 `sp+0x320` 再交给 HAL），且在构造时用 `strip_info_r.h_pix[0..3]`（`entry+0xA8/+0xB8/+0xC8/+0xD8`）覆盖其中 4 个字段（`0xA84F30–0xA84F68` → `sp+0x342..0x348`）。**该块在 SEN 区域无直接 store，疑由容器 init/请求对象整体 memcpy 而来（○，待 live 读）**。
7. **LDIV 若只出 3042 列 → 不是单独致左半，而是"与下游 h1v3 配置失配"致左半（◆ 算术/◇ 因果）**：T0[46]=7（SDM7 原生 h2v2）满幅；T0[46]=10（SDM10 h1v3）左半。两者差在**下游几何是 6064/960 还是 3042/3042**。LDIV h=2 给出 3042 列，若 RSZ/显示同时认为源=6064 → 左半（H3 失配）；若全链都按 3042 缩放且输出 960 → 应是满屏（但拉伸）。**所以"LDIV h=2"是 H3 的必要背景，不是充分判据；判据是 RSZ 的 `strip_info_r.h_pix`（源配置）与实际有效列是否一致。**
8. **60p h1v3 的 LDIV 期望（◇，以 819/u76 旧值+名表重述）**：h=1：`LDIVIHW(+0x10)≈6088–6092`、`LDIVOHW[0](+0x80)≈6084`、`LDIVOVW(+0xA0)≈2418`；h=2 基线：`IHW=3050、OH[1](+0x64)=3042、OH[4](+0x70)=3042、OHW[0](+0x80)=3004、OVW(+0xA0)=2052`；h=3：`2032/2028/1376`。若 h=1 时仍只有 3042 列，则故障在 LDIV 执行/HAL/传感器读出不跟随，或下游 RSZ 源配置仍 3042。**`OH/OHW[0..7]` 有 8 组，旧文只读 5 个点；几何"半幅"可能藏在 OHW[1..7] 或输出段数（LDIV output count，`0xA84A18` 检查 >4 报错），新探针应至少采 `OH[0..4]/OHW[0]/OVW/IHW`。**
9. **h-mix / LRSB 的 DRAM 字段（沿用 u76/819，本轮补 LDIV 侧）**：`begin_in+0xB34`=`sen.ldiv_hmix_mode`（0=off）、`+0xB38`=strip_num；`begin_res+0x08`=`ldiv_hmix_enable`、`+0x09`=`lrsb_enable`、`+0x0C`=`ldiv_start_v`；CE pipe ctx `+0x2CC`（lrsb；==1 off）、`+0x430`（ldivhmix；!=0 on）。**候选 live begin_in 路径（◇）**：G0=`0x4_0FAB2970` 的 `+0x318` 字段在 PA `0x4_0FAB2C88`（783a：由外部写者填入 live begin_in 指针）→ guard 解引用后读 `+0xB34/+0xB38`；会话族则走 `[ctx+0x318]`；C=`0x4_15D5FEF0` 是 app 内唯一被写 pas 输出的 begin_in（只写 0）。服务模式 idle 曾读全 off（`begin_in+0xB34=0`、`begin_res+0x08/09=0`、`ctx+0x2CC=1`、`ctx+0x430=0`），**录制期仍 ○**；本轮未发现 h-mix 与半幅的直接算术关系（`ce_imgpipe_sen_ldiv_process 0xA94090` 只做 LDIVEF 中断状态收集/回调，不改宽）。
10. **H3 vs H3′ 的判定读点（新）**：读预览链 RSZ/IPU/MEM 的 pipe entry：
    - `strip_info_r.h_pix[0]`（`+0xA8`）≈**6064** 而 SEN LDIV ctrl（`ctx+0x3F8`）≈h2 → **H3（数据半幅）**；
    - `strip_info_r.h_pix[0]`/`img_in.w`≈**3042** 且 `strip_info_w.h_pix[0]`（`+0xE8`）≈960 → **H3′-src**（但会拉伸，需复核为何仍左半：看 `global_out`/`rsz_out`）；
    - `strip_info_r.h_pix[0]`≈6064、`strip_info_w.h_pix[0]`≈**3042/480** 或 `global_out.w`≈480/3042 → **H3′-out（输出侧半幅）**；
    - `rsz_in.w`（`ctx+0x688+0x28`）与 `rsz_out`（`+0x94..+0xA0` 候选）做同判。
11. **v95geom2 判读加一条硬约束**：FD 站 `0x102C76C` 是 post-clamp（u182）；**geom2 的 FD=960 级（或 Y 右半填 0x33）只能把范围压到"显示面 960 整幅 + 缓冲右半空"**，无法区分 H3/H3′-out。geom3 必须把 **CE pipe 第 2/3 步**（usecase→pipe→字段）与 pre-clamp `0x102CDA0`/`0x404F80`、`0x903680` slot 同包采；Y/C 缓冲本体若仍落在不可读窗口（`0xC_9F…`，416/421）则不作主判据。
12. **4B 与不投**：仍**没有**干净的 4B 能区分 H3/H3′-out（与 u182 同结论）。T0[46] 10→7 仅行为对照；显示表/VdOut/descB/`0x1_0FABD318`/PUB/直接写 `0x16003000`/row109→42 均**不投**；新读点全部是 DRAM 只读，**不预授权任何写**。

---

## 1. Q1 · CE imgpipe / RSZ / IPU：配置从哪来、字段与写者、取半幅的可能

### 1.1 两层表：usecase 表与 pipe 表（◆ 地址/步长，◇ 字段语义）

| 表 | VA / PA | 步长 | 已证字段 | 证据 |
|---|---|---|---|---|
| usecase/流程表 | `0x1_172E5FE0` / `0x4_172E5FE0` | `0x2E0`（最多 32 项：`cmp w20,#0x1f`） | `+0x00` state（`0/7` 判无效）、`+0x04..+0x13` 8×s16 **pipe 索引**（-1 空）、`+0x14..+0x213` 0x200 B 成员/映射、`+0x214..` | `CE_ImgPipe_RegisterCallback` 0x9CA6B0–0x9CA820（`0x9CA990` 持有表基址；`madd x0,x0,0x2d0,pipebase`；`ldrsh [entry,#4]` 比 CID）；`ce_imgpipe_rsz_set_config 0xA73FF8–0xA74010`（`entry+0x50` × `0x2E0`） |
| CE pipe 表 | `0x1_17875938` / `0x4_17875938` | `0x2D0`/pipe 索引（`+0x04`=CID） | 见 §1.2 | 363 处字面量引用；`det_img_info`/`set_config` 逐指令 |

> **定位预览链的读法（◇ 建议）**：先读 `0x4_172E5FE0 + use*0x2E0` 的 `+0x00`（state）与 `+0x04..+0x13`（4 个 u32 即可读出 8 个 s16 **pipe 索引**）；挑 state 非 0/7 的 usecase，再按索引读 `0x4_17875938 + idx*0x2D0`（与 `entry+0x04` 的 CID 互相校验）。**注意**：`usecase` 表里 8 个索引未必全是"元素"，也可能是"unit/输出口"级索引；以 `entry+0x04`（CID）与 `entry+0x50`（usecase）反查自洽性（◇）。

### 1.2 pipe entry 字段图谱（◆ 偏移来自 dump 指令；◇ 4 元组含义）

`det_img_info` 的 dump 代码（`0xA7390C–0xA73D04`）逐字段读出并打印，**偏移是硬的**：

| entry 偏移 | 字段 | 类型/长度 | 证据 |
|---|---|---|---|
| `+0x00` | container type/ID（小枚举；观测比较值 1/2/3/0xF；RSZ `set_config` 用 `(type−0x11)&0xff` 疑似作位号 ⇒ 真实元素 type 可能 ≥0x11，**映射○**） | u32 | `0xA73084`、`0xA2E1C4–0xA2E2F4`、`0xA73FEC–0xA73FF4`、`0xA5F060–0xA5F068`（`cmp #0x11` / `sub #0x12; cmp #3`） |
| `+0x04` | **CID**（s16；`ldrsh` 读；与 `RegisterCallback` 传入的 containerId 比对；常与 pipe 索引同值但语义不同） | s16 | `0xA730B8`、`0x9CA7F0–0x9CA80C`、`0xA73E60` |
| `+0x08` | unit（u32；dump 第 3 项；`0xA5D90C` 读入后参与后续计算） | u32 | `0xA737CC`、`0xA5D90C` |
| `+0x0C` | bypass（u8；dump 第 4 项） | u8 | `0xA737BC` |
| `+0x24` | 控制/标志位（bit2/bit5/bit8/bit9/bit0x14 被测试） | u32 | `0xA846A8–0xA846B0`、`0xA85280`、`0xA854B4` |
| `+0x28` | **ctx 指针**（每容器一大块状态） | u64 | `0xA730A8`、`0xA73FE8`、`0xA5D838` |
| `+0x30..+0x3F` | **img_in** 4×u32（dump `img_in = (a,b,c,d)`；④） | 4×u32 | `0xA739DC–0xA739E4`；`0xA5D938–0xA5D97C`（写入 `conf_p+0x20`） |
| `+0x50` | **usecase_num**（u16） | u16 | `0xA737C4`、`0xA74000` |
| `+0x52` | 输入链（上游）pipe 索引 | s16 | `0xA73054`、`0xA73104`、`0xA2F424` |
| `+0x5A` | 另一上游/参考索引（-1 空；`det_img_info` 用其 ctx+0x20 校验格式） | s16 | `0xA2E2D8`、`0xA733A8–0xA733C4` |
| `+0x5E..+0x64` | 4×s16（SEN set_config 遍历；LDIV 输出链接候选） | 4×s16 | `0xA849B0–0xA84A14` |
| `+0x66` | 输出链（下游）pipe 索引（-1 空） | s16 | `0xA7306C`、`0xA7403C` |
| `+0x6C..+0x74` | 下游输入 CID 表（5×s16；MEM `ctx+0xD84` 5×16 B 表按 CID 匹配用） | 5×s16 | `0xA7309C–0xA730E4` |
| `+0x78` | trg（dump `trg=%d`，第五个参数前的第 4 项） | u32 | `0xA73844` |
| `+0x7C` | **state**（`0xA7B19C`：`ldr w0,[entry+0x7C]` 作为 `state=%d`） | u32 | `0xA7B19C` |
| `+0x84..+0x93` | **global_in**（4×u32；由上游 `+0x94` 复制，`0xA73058–68`） | 4×u32 | `0xA7390C–0xA73910` |
| `+0x94..+0xA3` | **global_out**（4×u32；下游 MEM ctx `+0xD84` 的 5 项 16 B 表按 CID 匹配） | 4×u32 | `0xA730D0–0xA730D4`、`0xA73974–0xA73978` |
| `+0xA4..+0xE3` | **strip_info_r**（64 B）：`h_byte[4]@+0xA4/+0xB4/+0xC4/+0xD4`；`h_pix[4]@+0xA8/+0xB8/+0xC8/+0xD8`；`v_pix[4]@+0xAA/+0xBA/+0xCA/+0xDA`；`h_pix_ofst[4]@+0xAC/+0xBC/+0xCC/+0xDC`；`v_pix_ofst[4]@+0xAE/+0xBE/+0xCE/+0xDE`；`addr_ofs[4]@+0xB0/+0xC0/+0xD0/+0xE0` | 4×u16/组 | `0xA73A18–0xA73AF4`（dump 逐字段）；复制自上游 `ctx+0xAC`（`0xA7313C–0xA73140`） |
| `+0xE4..+0x123` | **strip_info_w**（同构 64 B）：`h_byte[4]@+0xE4/+0xF4/+0x104/+0x114`；`h_pix[4]@+0xE8/+0xF8/+0x108/+0x118`；`v_pix[4]@+0xEA/+0xFA/+0x10A/+0x11A`；`h_pix_ofst[4]@+0xEC/+0xFC/+0x10C/+0x11C`；`v_pix_ofst[4]@+0xEE/+0xFE/+0x10E/+0x11E`；`addr_ofs[4]@+0xF0/+0x100/+0x110/+0x120` | 4×u16/组 | `0xA73BA4–0xA73D04` |
| `+0x124` | **total_unit_num**（u8；`0xA5F044` 写 1；`0xA7B17C` 读作 `total_unit_num=%d`） | u8 | `0xA73828`、`0xA5F044`、`0xA7B17C` |
| `+0x128` | **in_format**（u32；由上游 `ctx+0x20` 复制） | u32 | `0xA73130`、`0xA73884` |
| `+0x12C` | **out_format** | u32 | `0xA73880` |
| `+0x130` | delay | u32 | `0xA73848` |
| `+0x138/+0x139` | **strip_num / target_strip_num**（u8；`0xA7B174–0xA7B180` 读作 `strip_num=%d, target_strip_num=%d`） | u8×2 | `0xA73820–0xA73824`、`0xA7B174–0xA7B180`、`0xA5D944` |
| `+0x13C` | **overlap**（u32；dump 第 3 项） | u32 | `0xA73898` |

**4 元组次序（`img_in/global_in/global_out`）**：**◇ 强推断为 `(x/left, y/top, w, h)`**。依据：(1) `ce_imgpipe_mem_set_zoom_rsz` 把 `img_in` 直写 `conf_p+0x20..0x2C`（=日志的 `rsz_in (4)`），其后 `0xA57F88–0xA57FC0` 用 `[conf+0x28]`（宽）和 `[conf+0x2C]`（高）去修正 `[conf+0x20]`/`[conf+0x24]`（左/上位置，Q14 中心对齐形式）；(2) 下游"left/max limit"日志把首分量当左边界。**以 live 数值自证**：宽应在 6064/3042/960 级、高在 3408/4026/540/640 级、x/y 为 0 或小偏移。

### 1.3 配置从哪来：链内复制 + 上游 ctx / 下游 MEM（◆ 指令）

1. **RSZ 的输入**（`det_img_info 0xA73020`）：
   - `global_in` ← 上游 entry `+0x94`（`0xA73054–0xA73068`：用本 entry `+0x52` 找上游，拷 16 B）；
   - `strip_info_r` ← 上游 `ctx+0xAC`（`0xA7313C–0xA73148`，`memcpy 0x40`；特殊 `type==3?` 分支走 `ctx+0xE4` 的 `0xA73214` 路径，`0xA73118–0xA73124` 判 `cmp #0xf`）；
   - `in_format` ← 上游 `ctx+0x20`（`0xA73130`）。
2. **RSZ 的输出**：`global_out`（`+0x94`）来自**下游 MEM 容器**的 `ctx+0xD84` 5 项表：下游 entry `+0x6C..+0x74` 存 5 个输入 CID，按本 CID 匹配后取 16 B 写进 `+0x94`（`0xA7309C–0xA730E4`）。`type==2` 下游另走 `0xA73240`（`ctx+0x12C`/`0xE4` 路径）。
3. **IPU 的 in_frame**（`ipu_set_config_w 0xA2F2A0`）：`x1 = [上游 entry+0x28]`（上游 ctx），`ldrh w0,[x1]`→`in_frame.w`、`[x1+2]`→`h`、`[x1+4]`→`stride`（`0xA2F424–0xA2F450`）；cut/out 侧再读本 entry 的 `strip_info_w`（`+0x139` target_strip_num 作数组下标，`0xA2F490–0xA2F4A8` 得 `base+cid*0x2D0+target*0x10`；读 `+0xE8` h_pix、`+0xEA` v_pix，`0xA2F4A8/0xA2F4CC`）。DceProcess 日志自带 `in_frame format/w/h/stride`、`out_frame`（`0xA2FC00`）。
4. **结论**：CE imgpipe 的源窗不是从 SDM `H_win`、显示表或 LDIV 寄存器反推的；它是**上游 SEN/ISP 下发/传播来的几何**（ctx `+0x00/+0x02/+0x04`、entry `+0x30/+0x84/+0xA4` 等）。**要判"半幅"，必须读 CE 链本身**（§3）。

### 1.4 缩放/源窗计算（MEM 侧 `calc_zoom` + RSZ 侧 `set_config`；◆ 函数边界+配置结构，◇ 语义）

- 核心函数（file）：
  - `ce_imgpipe_calc_zoom` **0x9DAC10–0x9DBBD8**（池 `0x9DBBE0`）；`calc_crop_zoom` **0x9DBC60–0x9DD2D8**（池 `0x9DD0D8`）；`calc_zoom_pre` **0x9DD2E0–0x9DDD08**；`calc_zoom_xrb` **0x9DDD10–0x9DF038**；`recalc_strip_for_crop` **0x9DF040–0x9DF630**；`calc_global_size` **0x9D9C70–0x9D9F08**；`get_size_info` **0x9D5DC0–0x9D6500**；`calc_ltm_rsz` **0x9E1F00–0x9E2598**；`pro_calc_memout_size` **0x9E25A0–0x9E2FC8**。
- 日志里的 `conf_p` 字段（`0x9DBBF8–0x9DBC50` 等）：`format_in / strip_num / align_in / overlap / rsz_num`；`rsz_in (4)`；`rsz_out[i] (4)`；`pos (strip[0..3])`；`format_out[i]`；`strip_pos[i] (4)`；`r_start/r_end`。`calc_crop_zoom` 额外看 `conf_p->rsz_in_core[i].width`、`hpit`、`conf_left`、`mem_outleft`、`hsta`、`next_start_pos`（`0x9DD0E8–0x9DD168`）。
- **`conf_p` 在内存中的位置（MEM 元素）**：`ce_imgpipe_mem_set_zoom_rsz 0xA5D810` 取 `ctx=[MEM entry+0x28]`，`conf_p = ctx+0x688`（`0xA5D95C` 附近；`add x19,x5,#0x688`）。它把 `img_in` 写进 `conf+0x20..0x2C`（`rsz_in`）与 `conf+0x94..0xA0`（`rsz_out` 初值），把上游 `ctx+0x28` 写 `conf+0x80`，把 `entry+0xEC` 写 `conf+0x84`（`0xA5D96C–0xA5D9BC`），随后在 `0xA5DA2C` 调 `ce_imgpipe_calc_zoom 0x9DAC10`。`calc_zoom_pre` 按 Q14 对 `rsz_in.x/y` 做中心/比例修正（`0xA57F88–0xA57FC0`）。**读 `conf_p` 时要找 MEM 容器（输出端），不是 RSZ 容器。**
- **RSZ 元素**：`ce_imgpipe_rsz_set_config 0xA73F90` 取 `x28=[entry+0x28]`，读 `ctx+0x10..0x28`（写 per-unit 表 `0x4_17375C60`，见下）、`ctx+0x38..0x60`；从全局 `zoom_res` 表取缩放结果（字符串 `0x20F4680` `Zoom parameter could not be found. (RefIndex=%d, CID=%d)`、`0x20F46D0` `RSZ index for zoom result data does not get`），并写 `0x4_17375C60` 的 0x58 B/unit 条目（`0xA74680–0xA74790`：`+0x0c..+0x20`←ctx+0x10..；`+0x38/+0x3a`←上游 ctx `+0x04`；`+0x44/+0x46`←上游 ctx `+0x00/+0x02`（in_frame w/h）；`+0x3c/+0x40`←ctx+0x24/+0x28；`+0x48`←全局指针表；`+0x50`←另一容器 usecase；表基址 `0xA75FF8=0x117375C60`）。
- **HSTA/left**：`ce_imgpipe_rsz_set_config`/`update_addr` 用 `zoom_res_p` 与 `mem_out.left` 计算 `rsz_core_ctrl.hsta/start`（字符串 `0x20F4BB8` `rsz_core_ctrl.hsta=… mem_out.left…`、`0x20F4C18` `HSTA offset/diff… -> start`）。**x 偏移（HSTA）不是 0 就会裁左/右，属于 "H3′-窗" 的候选字段；本轮未逐条解出其 writer（○）**。
- **对半幅的判别**：
  - 若 `rsz_in.w≈6064`、`rsz_out.w≈960`、`hsta=0`，而屏仍左半 ⇒ 只能是**输入数据有效列=3042（H3）**或下游显示/缓冲问题（u182 已排除显示描述符；剩 H3）。
  - 若 `rsz_in.w≈3042` 且 `rsz_out.w≈960` ⇒ RSZ 会把 3042 列**放大到整屏**，**不会**出现"右半空"；此时若屏仍左半，应查 `rsz_out`/`global_out` 是否只写 480/3042 列，或 `strip_info_w` 是否=3042/480（H3′-out）。
  - 若 `rsz_in.w≈6064`、`rsz_out.w≈3042/480` 或 `global_out.w≈480/3042` ⇒ **H3′-out** 坐实。
- **校验函数**（可能打日志而现场未见）：`ce_imgpipe_check_image_size 0x9E17B0?`（字符串 `Input size error`/`Align error`/`Input MAP size error`，`0x9E1710–0x9E17A8`）；`get_size_info 0x9D5DC0` 对齐规则（1536/768/0x40/0x80/0x200）；`calc_global_size 0x9D9C70`。若 3042 非法，这些检查应报错；真机无对应日志 ⇒ 要么源不是 3042，要么检查被旁路/走 fast-path（◇，需同轮日志确认）。

### 1.5 与 SDM/H_win 的关系（复核 u182）

- `ce_imgpipe` 全族（0x9C5000–0xAB6000）**无** `0x978230`（SDM 查表）调用；`det_img_info`/`set_config`/`mem` 只读 pipe 表、usecase 表、ctx、HAL。
- 无 `H_win`（3042）读取；`img_in/global/strip` 的宽度来自上游 ctx/entry，**不是 3042 常量**。
- **新发现（更正）**：`0x1_0FAB2970`（**G0 共享 ctx/配置对象**，783a：StatPas ctx 候选，首字 `0x884e`；`+0x318` 字段在 `0x4_0FAB2C88`）与 `0x1_0FA6FE68`（737b：slot25 区 `[0x1_0FA6FD30,0x1_0FA70260)` 中最热引用地址，437 处）在 CE 链里**只被当 bit 门控字读**（`ldr w0,[ptr]; tbz w0,#0/#1/#2/#3`：`0xA731B0–0xA731C0`、`0xA72DC8–0xA72DE8` 等），**不是几何/通道参数表**；`0x1_0FAB2970` 也不能简单称"日志开关"。在 CE 链里未见它们提供几何（仅见 flag 门控读）；G0 的 `+0x318` 可作为 live begin_in 的候选读点（§2.3）。

---

## 2. Q2 · LDIV / h-mix：谁配、DRAM 可见字段、60p h1v3 期望、读点

### 2.1 LDIV / LRSB 寄存器名表（◆ 新，`0xF2C5A0` / `0xF0C7E8`）

从 iefw dump 名表逐条解出（每项 `{addr, name}`，表内还夹一个 `iefw:%s\t%09llX\t%08X\t%d` 格式串）：

| LDIV[ch]@`0x16003000+ch*0x200` | 字段 | 备注 |
|---|---|---|
| `+0x00` | LDIVTRG | 触发 |
| `+0x04` | LDIVPAEN | 使能 |
| `+0x08` | LDIVCTL | 控制（旧 idle 读 `0x602`） |
| `+0x0C` | LDIVIV | 垂直间隔 |
| `+0x10` | **LDIVIHW** | 输入水平宽；h2=3050 / h3=2032 / h1≈6088–6092 |
| `+0x20..+0x3C` | LDIVLRMD[0..7] | 8×行模式 |
| `+0x40..+0x5C` | LDIVPMD[0..7] | 8×相位/像素模式 |
| `+0x60..+0x7C` | **LDIVOH[0..7]** | 8 个输出水平偏移；旧 h2：`OH[1](+0x64)=3042`、`OH[4](+0x70)=3042` |
| `+0x80..+0x9C` | **LDIVOHW[0..7]** | 8 个输出水平宽；旧 h2：`OHW[0](+0x80)=3004`；h1 期望 `≈6084` |
| `+0xA0` | **LDIVOVW** | 输出垂直宽；h2=2052 / h3=1376 / h1≈2418 |
| `+0xA4` | LDIVINTENB | 中断使能 |
| `+0xA8` | LDIVINTFLG | 中断标志 |
| `+0xAC` | LDIVOH2 | 第二组输出水平偏移 |
| `+0xB0` | LDIVOHW2 | 第二组输出水平宽 |

`LRSB@0x1600FE00`：`+0x00 LRSBTRG、+0x04 LRSBCTL、+0x08/0x0C LRSBH[0/1]、+0x10/0x14 LRSBHW[0/1]、+0x18 LRSBOVW`（`0xF0C7E8–0xF0C850`）。
（以上硬件地址仅用于解释名表；**本报告不授权 0x48 读 MMIO**。）

### 2.2 谁写 LDIV/h-mix（◆ 调用链；配置源 ◇/○）

`ce_imgpipe_sen_set_config`（file `0xA84660–0xA88198`）里：

1. **LDIV ctrl 块**：`ctx+0x3F8` 起 `4×0x78 B` 被拷到栈 `sp+0x320`（`0xA84914` 是 `add x24,x22,#0x3f8`；`0xA84920–0xA8493C` 循环 4 次、每次 0x78 C 拷到 `sp+0x320..0x4FF`）。随后对 `i=0` 与其余输出分别调 `0x10944D0`（`0xA85028` `w0=0`；`0xA85080` `w0=i, x1=sp+0x320+i*0x78`）——即 **`IM_PRO_SEN_LDIV_Ctrl_Fix/Variable`** 写 `0x16003000`。
2. **strip h_pix → LDIV 输出字段**：`0xA84F30–0xA84F68` 把 `entry+0xA8/+0xB8/+0xC8/+0xD8`（`strip_info_r.h_pix[0..3]`）写 `sp+0x342/+0x344/+0x346/+0x348`（第 0 个 0x78 块的 `+0x22/+0x24/+0x26/+0x28`）。⇒ LDIV ctrl 第 0 块的 `+0x22..+0x28` 四个字段直接取自 `strip_info_r.h_pix[0..3]`（推断与输出段宽度/分段有关；块内字段命名待 live/细读，○）；这也解释了 h1/h2 宽度为何联动。
3. **LDIV 输出数量检查**：`0xA8499C–0xA84A18` 遍历 entry `+0x5E..+0x64` 4 个链接，数 type==1 的项，`w23>4` 才走 `0x20F67B0` 的 `Error. LDIV output count(%d) > 4`（`0xA84A84` 取字面量）；实际 4 项上限内，故**一条 LDIV 最多 4 个输出段（OH/OHW 的 8 组中常用前 4）**。
4. **LRSB / h-mix 相关**：`0xA84FE8` 起用 `ctx+0x3D4` 数组、`0xA850AC` 用 `ctx+0x2B4`；`0xA85384–0xA85480` 由 `sp+0x342/0x332/0x334/0x336/0x338/0x344/0x346/0x348` 与 `entry+0x30`、`entry+0x3C` 算出一组 0x18 B 结构，`0xA854C0` 调 HAL `0x1097440`（坐落于 `0x1600FE00` LRSB 基址表 `0x10973D0` 附近 ⇒ **候选 LRSB/输出段 ctrl**，命名 ○）；`ctx+0x2CC` 在 `0xA85378` 被读作 LRSB 门（`==1` off）。h-mix 本体开关则以 `begin_in/begin_res` 与 pipe ctx `+0x430` 为主（u76/819）。
5. **配置源（○）**：`ctx+0x3F8` 的 4×0x78 块在 SEN 区**无直接 store**（raw 扫描 0x3F8–0x5D7 无写；仅 `0xA84914` 读），也无 `0x978230` 调用。它应在 `ce_imgpipe` 容器初始化/`CE_ImgPipe_Update_Container`/usecase 装载时由请求对象整体拷入；本轮未定位到该 memcpy（○）。**但这块正是上机要读的"LDIV 配置 DRAM 影子"**（§2.4）。
6. **服务模式 idle 读 h=3 的解释**：`ctx+0x3F8` 的 LDIV ctrl 由当前 usecase/SEN 配置决定；idle 时是 SDM5 h3v3，不是 60p 录制态（沿用 443 §119.46.7 判断）。

### 2.3 h-mix/LRSB 的 DRAM 字段（沿用 u76/819/443，本轮补注）

| 字段 | 地址/表达式 | 语义 | 状态 |
|---|---|---|---|
| `begin_in+0xB34` | 候选 SM `0x4_0F820B34`；C `0x4_15D5FEF0+0xB34`；G0 路径 `begin_in = *(0x4_0FAB2C88)` 后再 +0xB34；会话族 `[ctx+0x318]` | `sen.ldiv_hmix_mode`（0=off） | 服务模式 idle=0（443 §119.46.7）；录制期 ○ |
| `begin_in+0xB38` | 同上 +0xB38 | `strip_num` | 录制期 ○ |
| `begin_res+0x08` | `calc_in+0xD28`（或 live `begin_in` 域 +0xD28；C 例 `0x4_15D5FE…`） | `ldiv_hmix_enable` | idle=0 |
| `begin_res+0x09` | `+0xD2C` | `lrsb_enable` | idle=0 |
| `begin_res+0x0C` | `+0xD30` | `ldiv_start_v` | idle 未记 |
| pipe ctx `+0x2CC` | `[entry+0x28]+0x2CC` | LRSB：`==1` off | idle=1（off） |
| pipe ctx `+0x430` | `[entry+0x28]+0x430` | ldivhmix：`!=0` on | idle=0（off） |
| G0+0x318（live begin_in 候选） | 字段 PA `0x4_0FAB2C88` → guard 解引用 | 若值落在合法 DRAM（`0x4_00000000..0x4_7FFFFFFF`）且结构自洽（如 +0x318 附近仍有指针/字段），则 `begin_in = 该指针`；再读 `begin_in+0xB34/+0xB38`、`begin_res`（`begin_in+0xD28/+0xD2C` 候选，见 u76/819） | **新读点（783a），○**；G0 自身 `0x4_0FAB2970` 首字是 flag/门控（非几何） |
| LDIV ctrl 块 | `[SEN entry+0x28]+0x3F8`（4×0x78） | LDIV 输出段/IHW/OHW/OVW 的 DRAM 影子（给 HAL 前） | **新读点，○** |

**含义校正（◇）**：`begin_in/begin_res` 是 ISP flow 侧（iefw 风格，字符串在 `0x1D2410D/0x1D25EED/0x1D25F15`）的宏配置；CE pipe 侧只读其中的开关影子（`+0x2CC/+0x430`）。`ldiv_hmix_mode` 是"水平混合模式"，不是"半宽开关"；`LDIV` 的 `OH/OHW` 才直接决定每行输出几段、各多宽。

### 2.4 60p h1v3 时 LDIV 应配成什么（◇ 期望值；○ 录制期未读）

| 档 | IHW(+0x10) | OH[1](+0x64) | OH[4](+0x70) | OHW[0](+0x80) | OVW(+0xA0) | 输出段（◇ 待读） |
|---|---|---|---|---|---|---|
| h=1（60p h1v3 目标） | ≈6088–6092 | ≈6084（待复核） | 未记/待读 | **≈6084** | ≈2418（待复核） | 有效段数待读（期望 OHW[0]≈6084） |
| h=2（旧软件基线 / SDM10 当前可能） | 3050 | 3042 | 3042 | 3004 | 2052 | 旧值 OH[1]/OH[4] 均 3042；有效段数/用哪几组待读 |
| h=3（服务模式 idle / SDM5） | 2032 | 2028 | 2028 | 2008 | 1376 | 旧值 OH[1]/OH[4] 均 2028；有效段数待读 |

> **新判据建议**：不要只读旧文 5 个点；**优先全读 SEN ctx+0x3F8 的 4×0x78 块**（或经安全 LDIV 探针读 `+0x10/+0x64/+0x70/+0x80/+0xA0` 等页字段）以及 `strip_info_r.h_pix[0..3]`；LDIV 页字段名表见 §2.1。**若 h1v3 的 60p 录制期 `strip_info_r.h_pix[0]≈6064` 而 LDIV/`ctx+0x3F8` 的 IH/OHW 仍是 3050/3042/2052 ⇒ LDIV 未跟随（H3 生产侧）；若两者都≈6084/6064 ⇒ LDIV 正常，转查 RSZ/输出侧。**

### 2.5 上机只读/探针读点（DRAM only，按信息量排序）

> 全部 PA 在 `0x4_00000000..0x4_7FFFFFFF`；**只读，不写**；指针解引用前先校验高 32 位/范围（`0x4_…`）；**不读 `0x1600xxxx` MMIO**；服务模式 idle 值需 warm boot/录制后复读并标注时刻。读法建议 4 B/次，尽量复用既有 `af_read`/`0x48` 工具预算。

1. **usecase 表（定位链）**：`0x4_172E5FE0 + use*0x2E0`，`use=0..31`：读 `+0x00`（state，1 次/项），对 state∉{0,7} 的读 `+0x04..+0x13`（4 个 u32 读出 8×s16 索引）。
2. **链上 pipe entry**：`0x4_17875938 + idx*0x2D0`：读 `+0x00(type)、+0x04(CID)、+0x08(unit)、+0x0c(bypass)、+0x24(flags)、+0x28(ctx ptr)、+0x50(usecase)、+0x52/+0x56/+0x5A/+0x66(链接)、+0x78(trg)、+0x7C(state)、+0x124(total_unit_num)、+0x130(delay)、+0x30..0x3C(img_in)、+0x84..0x90(global_in)、+0x94..0xA0(global_out)、+0xA8/+0xAA/+0xE8/+0xEA(strip_info_r/w 的 h_pix/v_pix[0])、+0x128/+0x12C(format)、+0x138(strip_num)、+0x139(target_strip_num)、+0x13C(overlap)`。**先找 type≈RSZ/IPU/MEM/SEN 的项**（type 具体数值 ○；按链上位置与字段特征判：RSZ 的 `+0x128/+0x12C` 有格式、`+0x30` 来源上游；MEM 的 `+0x04`/输出端；SEN 的 `+0x3F8`）。
3. **SEN 的 LDIV ctrl 块**：`ctx=[SEN entry+0x28]`，读 `ctx+0x3F8 + i*0x78`（i=0..3；至少读每块前 0x40 B 或按 HAL 结构挑 IHW/OH/OHW/OVW；对照 §2.4 表）。
4. **MEM 的 conf_p + RSZ 的 per-unit 表**：① `[MEM entry+0x28]+0x688`：`+0x1E`(align)、`+0x20..0x2C`(rsz_in 4)、`+0x80/+0x84`、`+0x90`(count u8)、`+0x94..0xA0`(rsz_out[0] 候选)、`+0x9C..`；② `[RSZ entry+0x28]` 的 `+0x10..0x28/+0x38..0x60`；③ RSZ 写出的 per-unit 表 `0x4_17375C60 + unit*0x58`（`unit=[entry+0x08]`；`+0x0c..+0x20`、`+0x38/+0x3a`、`+0x3c/+0x40`、`+0x44/+0x46`、`+0x48`、`+0x50`），可直接读到 RSZ 当前使用的源/格式快照。**先看量级自洽（宽 6064/3042/960，高 3408/4026/540/640）再信 4 元组次序。**
5. **LDIV/h-mix 旁证**：① G0 路径：读 qword `0x4_0FAB2C88`（G0+0x318）→ guard 后作 begin_in；若不可用，读 SM `0x4_0F820B34`（+0xB34）、C `0x4_15D5FEF0+0xB34`；再读 `begin_in+0xB38`（strip_num）、`begin_in+0xD28/+0xD2C`（=begin_res+0x08/0x09 候选，u76/819 口径 `calc_in+0xD20+0x08`）、`+0xD30`（ldiv_start_v）；② `ctx+0x2CC/+0x430`；③ 记录时刻（warm boot/录制中）。
6. **既有显示/几何旁证（同轮）**：`0x4_17053F00/08/10/28`（发布几何）、`0x4_0FA66A78/BB8`（planA/B）、`0x4_1EAD48C8`（T0[46]）、`0x4_1EAF9F60`（SDM10）、`0x4_1EAF9960`（SDM18）、`0x4_1EAD64B0`（row109.eSM）。**只作基线对齐，不替代 CE 链判读。**

---

## 3. Q3 · H3 vs H3′ 的最新判断与区分方法

### 3.1 最新裁定（◇，基于本轮结构 + u182）

- **H3（生产者/LDIV/源帧只有 3042 有效列）仍第一优先**。理由：
  1. CE 链的源窗 = 上游传播值；RSZ 自己不做 3042 决策（§1.3/§1.4）；
  2. "源窗=3042 + 输出=960"会拉伸成满屏，**与左半留白不符**；要左半留白，最自然的是**配置按 6064/960 而数据只填 3042 列**（H3）；
  3. T0[46]=7（原生 h2v2）满幅、T0[46]=10（h1v3）左半，而 T0[46] 改的是模式/几何配置与源（u156/u182）；SDM10 手改 h1v3 后 LDIV 未跟随正是 H3 的典型形态（待 live 读证）。
- **H3′ 收窄为 H3′-out（输出侧半幅）**：RSZ/MEM 的 `strip_info_w.h_pix`/`global_out.w`/`rsz_out.w` 取半（≈480 或 3042）写进 960 缓冲，或 display 只消费 3042 列。**H3′-src（源窗 3042→960 缩放）会拉伸，降级为待排除**；若 live 真见 `strip_info_r.h_pix[0]≈3042` 且画面仍左半，必须同时查 output 侧，不能只归因源窗。
- **显示/VdOut/PUB/GW/VIF/DISP 仍排除**（u182 §3.1 全部保留）。
- **未决**：`rsz` 的 HSTA/left 是否有非 0 值（zoom_res 计算链未逐条解）；`global_out` 的 4 元组语义（是否正是输出矩形）；SEN `ctx+0x3F8` 的填充来源；`ce_imgpipe_check_image_size` 在真实 60p 是否报错（日志未见）。

### 3.2 区分 H3 vs H3′ 的读数表（geom3 / 探针主判）

| 观测（预览链 RSZ/IPU/MEM 的 entry，或 SEN ctx） | 结论 | 下一步 |
|---|---|---|
| `strip_info_r.h_pix[0]≈6064/6084`；SEN `ctx+0x3F8` 为 h2（IHW≈3050/OHW≈3042/OVW≈2052） | **H3**：下游按全宽，LDIV 仍半宽 | 生产者修正/读 LDIV 写者；不投显示表 |
| `strip_info_r.h_pix[0]≈6064/6084`；SEN `ctx+0x3F8` 为 h1（≈6088-6092/6084/2418） | LDIV 已全宽；若仍左半 → **H3 变体（源读取/传感器实际列仍 3042）或 H3′-out/下游** | 看 `strip_info_w`、`global_out`、`rsz_out`、Y/C 缓冲（若可达） |
| `strip_info_r.h_pix[0]≈3042` 或 `img_in.w≈3042`；`strip_info_w.h_pix[0]≈960` | **H3′-src**（源窗取半；理论应拉伸满屏） | 若画面仍左半 → 看 `rsz_out/global_out` 是否也=3042/480；转 H3′-out |
| `strip_info_r.h_pix[0]≈6064`；`strip_info_w.h_pix[0]≈3042/480` 或 `global_out.w≈480/3042` | **H3′-out**（输出/描述符侧半幅） | 查 MEM/RSZ 的 `global_out` 写者（下游 MEM ctx+0xD84 来源）与 `rsz_out` 表 |
| `rsz_in.w≈6064`、`rsz_out.w≈960`、`strip_info_w.h_pix[0]≈960` | RSZ 配置完整 6064→960；屏仍左半 ⇒ **H3/数据半幅**（或下游缓冲/显示） | 读 LDIV ctrl 与 Y 右半；LDIV h2 ⇒ H3 坐实 |
| HD 站 `0x102C76C` FD=960（post-clamp）+ Y 右半 0x33/0 | 只能证明"960 显示面 + 缓冲右半空"（u182）；不区分 H3/H3′-out | 必须配 CE 链读数（上表）与 pre-clamp |
| CE 链 `in_format/out_format`、`ce_imgpipe_check_image_size` 无异常日志 | 链内配置自洽；偏 H3（数据与配置不一致）或 H3′-out（配置一致地半幅） | 以 strip h_pix 判 |

### 3.3 上机读点（与 u182 §3.3 合并后的优先序）

1. **CE usecase/pipe 链（新增，最高优先）**：`0x4_172E5FE0` → 链索引 → `0x4_17875938+idx*0x2D0` 的 `img_in/global_in/global_out/strip_info_r/w`；这是唯一直读"RSZ 认为源多宽/出多宽"的 DRAM 面。
2. **pre-clamp builder 输入**：`0x102CDA0` 入口 `x2=D` 或 `0x404F80` 入口 `x0=P`（u182 §3.3-1）。
3. **显示面 slot**：`0x903680` 入口 `x2=slot` 的 `+0x50/+0x54`、`+0x10/+0x20`、`+0x28/+0x2C`、`+0x48/+0x4C`（u182 §3.3-2）+ Y/C 多点/多行（若基址可达）。
4. **SEN LDIV ctrl / h-mix**：`[SEN entry+0x28]+0x3F8`（LDIV 4×0x78）、`ctx+0x2CC/+0x430`；`0x4_0F820B34`、`begin_res+0x08/09`。
5. **MEM conf_p / RSZ per-unit 表**：`[MEM entry+0x28]+0x688`（rsz_in/out、count、left）；`0x4_17375C60+unit*0x58`（RSZ 源/格式快照）；`[RSZ entry+0x28]+0x10..0x28/+0x38..0x60`。
6. **旁证**：PUB/GW（v95geom2 既有）、`0x17053F10..`、T0/SDM、Y 右半（geom2 既有）。

---

## 4. Q4 · v95geom2/geom3 的判读更新

### 4.1 对 v95geom2 的更新（u182 已改 FD=post-clamp；本轮补充）

- FD 站 `0x102C76C` 读 `desc+0x50/+0x54`（post-clamp，u182 §2.4）；**`fd_last_W ≤ 960`（ch0）或 `≤720`（ch1..3）为正常**，960-class 不证明 builder 输入=960。
- **Y 右半 3 点**：只能分"填充/0"与"非零图像"；"右半=0x33/0"⇒ 缓冲右半空（配合显示面 960 即左半），但**不能区分 H3（数据半幅）与 H3′-out（输出半幅）**。
- **新增交叉点**：若 geom2 已采到 PUB `1/3,6064,3408` 或 `2/2,6064,3416`（config 跟 h1v3/v2v2），再配本轮 CE 链读数：
  - PUB=SDM10 1/3（h1v3）+ RSZ `strip_info_r.h_pix[0]=6064` + `strip_info_w.h_pix[0]=960` + FD 960 → RSZ 端正常，**H3** 主导；
  - 若 RSZ `strip_info_r.h_pix[0]=3042` 或 `strip_info_w.h_pix[0]=3042/480` → **H3′（src/out）**，与 PUB 无关；
  - 若 GW 呈 `1/3`/`2/2` 混用，以 GW 的逐请求 W/H/h/v 为准（u182 判读表保留）。
- **Y 右半采样时刻**：显示 apply、非生产写时；服务模式 idle 会覆盖发布几何（u164），geom2/3 须在 60p 录制/预览窗口热读。
- **FD=0**（未走 `0x102C6E0`）时：用 CE 链 + PUB + GW 判，不要只依赖 FD（u182 表保留）。

### 4.2 v95geom3 建议站点/字段（在 geom2 基础上）

| 站 | 地址/方式 | 采什么 | 回答 |
|---|---|---|---|
| **G3-1 usecase/pipe** | 纯 DRAM（0x48）或探针内联；`0x4_172E5FE0`→`0x4_17875938` | 链索引、entry `+0x00/+0x04/+0x30..0x3C/+0x84..0xA0/+0xA8/+0xE8/+0x124/+0x128/+0x12C/+0x138/+0x139/+0x13C/+0x7C` | RSZ 源/输出几何、strip_num、格式 |
| **G3-2 SEN LDIV ctrl** | `[SEN entry+0x28]+0x3F8` | 先全读 4×0x78 块（或至少 i=0/1 各前 0x40 B）；块内布局未知，用 LDIV 页名表（IHW=+0x10/OH[1]=+0x64/OHW[0]=+0x80/OVW=+0xA0）与 h1/h2/h3 三档数值模式匹配 | LDIV 是否跟随 h1v3 |
| **G3-3 h-mix/LRSB** | `ctx+0x2CC/+0x430`；`0x4_0F820B34`；`begin_res+0x08/+0x09` | 开关值 | 静默合并风险（H6） |
| **G3-4 pre-clamp** | `0x102CDA0` 入口 x2=D / `0x404F80` 入口 x0=P（u182） | D/P 的 base/stride/rect/W/H/flags | builder 原始输入，区别于 post-clamp FD |
| **G3-5 slot + Y/C** | `0x903680` 入口；slot `+0x50/+0x54/+0x48/+0x4C/+0x10/+0x20/+0x28/+0x2C`；Y/C 多点×多行（左 1/4、中线、右 1/4、右半+0x100） | 显示面 W/H/rect/base；右半是填充还是图像 | H3 vs H3′-out（与 G3-1 合判） |
| **G3-6 既有** | PUB/GW/FD/T0/SDM/plan | 基线对齐 | config 归属/0x3A4200 等 |

**判读顺序建议**：先 G3-1（一次读清源/出/格式）→ G3-2（LDIV）→ G3-3（h-mix）→ G3-4/5（显示链）→ G3-6（基线）；**不把 Y 右半或 FD 单点当最终判据**。

---

## 5. Q5 · 4B 单变量/诊断、不投清单、历史更正

### 5.1 4B 单变量/诊断（与 u182 一致：无干净 4B；新增读点后仍无）

| 候选 | 改动 | 能回答/风险 | 裁定 |
|---|---|---|---|
| `T0[46] 10→7`（`0x4_1EAD48C8` `0A→07`） | 4 B | 已知满幅对照；失 h1v3/PD/1080；**不区分 H3/H3′**（config 与源同切 h2） | 仅诊断/回退（历史已验证） |
| `row109.eSM 46→42`（`0x4_1EAD64B0`） | 4 B | 高风险（u164）：拖 D/1080/PD/VdOut；且若满幅只证 config+源匹配 | **不投** |
| 改 `0x4_0F820B34`（ldiv_hmix_mode） | 4 B | 只在"hmix 当前非 0"时有意义；无证据它改 OHW；idle=0 | **不投**（先读 live） |
| 改 `0x1_0FABD318`/PUB/显示表/VdOut/descB | 4 B 级 | 历史全负/非根因/可能造新假象（u182 §4） | **不投** |
| 直接写 `0x16003000` MMIO | — | 无安全通道；可能改传感器读出/PD/录制；服务模式可读性失败即停 | **不投**（除非专门安全站/EL3 立项） |
| 改 `0x1_172E5FE0`/`0x4_17875938`（CE 表） | 多字节 | 非单变量；会破坏链状态机；无寄存器语义保证 | **不投** |
| 改 SEN `ctx+0x3F8` 块 | 多字节 | 同上；风险高（改传感器读出）；先读后议 | **不投** |

**结论**：现阶段**没有**可判别 H3/H3′-out 的安全 4B；最省的一枪仍是**只读 G3-1/2 + v95geom3**。若 `T0[46]=7` 作行为对照，按既有回滚（写回 `0A`/冷启动）。

### 5.2 历史更正（本轮）

| 项 | 旧口径 | 本轮/最新裁定 | 依据 |
|---|---|---|---|
| `0x1_0FAB2970`、`0x1_0FA6FE68` | 旧文未单列；本轮初稿曾误称两者为"日志开关" | **都不是几何表**：CE 链只把它们当 **bit 门控字**读（`ldr w0,[ptr]; tbz w0,#0..3`）；`0x1_0FAB2970` 是 **G0 共享 ctx/配置对象**（783a：首字 `0x884e`、+0x318 字段在 `0x4_0FAB2C88`、可指向 live begin_in），`0x1_0FA6FE68` 是 737b 的 slot25 区高引用地址（437 处）。静态上两处在 CE 链里均只作 flag 门控，不提供 CE 几何 | `0xA73E98/0xA73EA0`、`0xA72E88/0xA72E90`、`0xA731B0–0xA731C0`、`0xA72DC8–0xA72DE8`；783a §〇-3/表；737b |
| "CE imgpipe 源宽来自 SDM/模式表" | 曾疑 CE 缩放器读 SDM 几何 | **不读 SDM/`H_win`**；几何由上游 ctx/entry 传播（`img_in/global_in/strip_info_r`），HAL 只消费 | 0x978230 调用 0 处；`0xA7311C–0xA73148`、`0xA2F424–0xA2F450` |
| "LDIV=行分割，旧基线 +0x10/+0x64/+0xA0" | 仅 3–5 个点、语义笼统 | 名表给出完整字段：`IHW/OH[0..7]/OHW[0..7]/OVW`；旧值对应 `IHW=3050, OH[1]=3042, OH[4]=3042, OHW[0]=3004, OVW=2052` | 名表 `0xF2C5A0–0xF2C6xx`；旧值 u76/819 |
| "LDIV h=2 ⇒ 必然左半" | 将 LDIV 半宽当充分条件 | **必要背景而非充分**：SDM7/SDM18（全 h2）满幅；左半是"下游 6064/960 配置 + 源 3042"失配（H3）或输出半幅（H3′-out） | T0[46]=7/10 行为；算术 §2.5/§3.1 |
| "0x16003000 由 ce_imgpipe_sen ch wrapper 0x1094380 写" | 泛称 | 具体 HAL 调用点：`0x10944D0`（LDIV ctrl，×4 输出）、`0x1094F40`、`0x1096B30/0x1096C80/0x1096CC0`、`0x1097440`（LRSB），调用者 `ce_imgpipe_sen_set_config 0xA84660` | `0xA85028/0x85080/0x85154/0x854C0` 等 |
| "0xA2F44C in_frame 三字段来自哪" | 仅知三字段 | `in_frame.w/h/stride` = **上游 ctx `+0x00/+0x02/+0x04`**（`0xA2F424–0xA2F450`）；cut 侧读本 entry `strip_info_w` | `ipu_set_config_w 0xA2F2A0` |
| "FD=960 = VIF 无半宽" | 旧 geom2 判读 | FD 是 post-clamp；960 只证显示面 960，不证 builder 输入（u182 已改；本轮保留并加 CE 链判据） | u182 §2.4；本文 §4.1 |
| "h-mix 开关与半幅直接相关" | 曾列 H3 直接证据 | 未发现 h-mix 改 OHW 的路径；LDIV ctrl `ctx+0x3F8` 与 `strip_info_r.h_pix` 才是宽度直接来源；h-mix/LRSB 先作旁证/PD 风险 | §2.2/§2.3 |

---

## 6. Q6 · 结论与下一步（≤5）

1. **结论 1（◆/◇）**：CE imgpipe 的 RSZ/IPU 源窗与输出窗不是显示描述符也不是 SDM/H_win 算出来的；源窗=上游传播的 `img_in/global_in/strip_info_r`，输出窗=下游 MEM `global_out` + `conf_p.rsz_out`。因此"CE 取半幅"只能在**上游先给 3042**或**输出侧给 3042/480**时发生；**H3 仍第一优先，H3′ 降级为 H3′-out 候选**。
2. **结论 2（◆）**：新增两张可只读 DRAM 表：**usecase 表 `0x4_172E5FE0`（stride 0x2E0，最多 32 项，`+0x00` state、`+0x04..+0x13` 链索引）** 与 **pipe 表 `0x4_17875938`（stride 0x2D0，字段图谱见 §1.2）**；可用它们在不猜 CID 的情况下直读 RSZ/IPU/MEM/SEN 的源/输出几何。
3. **结论 3（◆）**：LDIV 是 SEN 块，字段 `IHW/OH[0..7]/OHW[0..7]/OVW`；写者=`ce_imgpipe_sen_set_config 0xA84660`→HAL `0x10944D0` 等；配置影子在 **SEN ctx `+0x3F8`（4×0x78）**，并被 `strip_info_r.h_pix[0..3]` 覆盖（`0xA84F30–0xA84F68`）。h1v3 期望 `IHW≈6088–6092/OHW[0]≈6084/OVW≈2418`，h2 旧基线 `3050/3042/2052`。**`0x16003000` 页=MMIO，不读**。
4. **下一步（≤5）**：
   1. **跑 v95geom2**（不动数据）并按 §4.1 更新判读：FD 只按 post-clamp 读；PUB/GW/FD/Y 右半同轮记录；
   2. **下一包 v95geom3 加 G3-1/G3-2**：优先在纯 DRAM 里读 usecase 表→pipe 链→RSZ/IPU/MEM 的 `img_in/global_in/global_out/strip_info_r/w` 与 SEN `ctx+0x3F8`（若 0x48 读成本高，可用带守卫的 DRAM 内联探针，不碰 MMIO）；
   3. **同轮读 LDIV/h-mix DRAM 旁证**：`0x4_0F820B34`、`begin_res+0x08/09`、`ctx+0x2CC/+0x430`；warm boot 后可读性先验证；
   4. **pre-clamp + slot + Y/C**（`0x102CDA0`/`0x404F80`、`0x903680`）按 u182 方案保留；
   5. **不投 4B**；`T0[46]=7` 仅作对照；以同轮行为（取景满/左半、录 10 s、1080/1072、PD/AF、30p）回归，结论以 live 为准。

---

## 附：关键地址/字节/指令速查

| 项 | 地址/指令（file 或 VA/PA） | 说明 |
|---|---|---|
| CE pipe 表 | VA `0x1_17875938`/PA `0x4_17875938`；字面量 `0x117875938`（如 `0xA72FF0`、`0xA73E90`、`0xA75F90`） | stride `0x2D0`/pipe 索引（`+0x04`=CID）；363 处字面量引用；`0xA73038` 载入 |
| usecase 表 | VA `0x1_172E5FE0`/PA `0x4_172E5FE0`；字面量 `0x1172E5FE0`（`0x9CA990` 等 76 处） | stride `0x2E0`；32 项；`+0x00` state；`+0x04..+0x13` 8×s16 链索引（`0x9CA7C8–0x9CA814`） |
| bit 门控对象（CE 链内非几何） | VA `0x1_0FAB2970`（`0xA73EA0`，G0 共享 ctx；`+0x318` 字段在 PA `0x4_0FAB2C88`）、`0x1_0FA6FE68`（`0xA73E98`，737b slot25 高引用地址） | CE 链 `ldr w0,[ptr]; tbz w0,#0..3` 只作 flag 门控；**不是几何/通道表**（初稿误称日志开关，已更正） |
| RSZ/IPU/MEM pipe 字段 | entry `+0x30..+0x3C` img_in；`+0x84..+0x90` global_in；`+0x94..+0xA0` global_out；`+0xA4..+0xE3` strip_info_r；`+0xE4..+0x123` strip_info_w；`+0x128/+0x12C` formats；`+0x124` total_unit_num、`+0x138` strip_num、`+0x139` target_strip_num、`+0x7C` state；`+0x13C` overlap | dump 读点 `0xA7390C–0xA73D04` |
| strip_info 偏移 | r：h_byte `+0xA4,+0xB4,+0xC4,+0xD4`；h_pix `+0xA8,+0xB8,+0xC8,+0xD8`；v_pix `+0xAA,+0xBA,+0xCA,+0xDA`；h_ofst `+0xAC,+0xBC,+0xCC,+0xDC`；v_ofst `+0xAE,+0xBE,+0xCE,+0xDE`；addr_ofs `+0xB0,+0xC0,+0xD0,+0xE0`；w：h_byte `+0xE4,+0xF4,+0x104,+0x114`；h_pix `+0xE8,+0xF8,+0x108,+0x118`；v_pix `+0xEA,+0xFA,+0x10A,+0x11A`；h_ofst `+0xEC,+0xFC,+0x10C,+0x11C`；v_ofst `+0xEE,+0xFE,+0x10E,+0x11E`；addr_ofs `+0xF0,+0x100,+0x110,+0x120` | 均 4×u16；`det_img_info` dump |
| 上游复制 | `0xA73058–0xA73068`（global_in←上游+0x94）、`0xA7311C–0xA73148`（strip_info_r←上游ctx+0xAC；in_format←ctx+0x20） | RSZ det_img_info |
| 下游 global_out | `0xA7306C–0xA730E4`（下游 MEM `ctx+0xD84` 5×16 B 表按 CID 匹配） | `0xA730A8` 取 ctx |
| IPU in_frame | `0xA2F424–0xA2F450`：`ldrh [prevctx]`→w、`[+2]`→h、`[+4]`→stride；`0xA2F49C–0xA2F4D4` strip_info_w | `ipu_set_config_w 0xA2F2A0` |
| zoom/conf_p | **MEM ctx+0x688**：rsz_in `+0x20..+0x2C`、rsz_out 候选 `+0x94..+0xA0`、count `+0x90`；`0xA5D95C–0xA5D9BC` 写入；`0x9DAC10` calc_zoom；`0x9DBC60` calc_crop_zoom；`0x9DF040` recalc_strip_for_crop | MEM 侧；4 元组次序 ◇ |
| per-unit 表 | VA `0x1_17375C60`/PA `0x4_17375C60`（`0xA75FF8`、`0xA74114`）；stride `0x58`；RSZ set_config 写（`0xA74680–0xA74790`） | +0x0c..+0x20 来自 RSZ ctx；+0x3c/+0x40 来自 ctx+0x24/+0x28；+0x38/+0x3a/+0x44/+0x46 来自上游 in_frame；+0x48 全局指针；+0x50 usecase |
| LDIV 名表 | `0xF2C5A0` 起；字段见 §2.1；`0x16003000+ch*0x200` | 仅解释；不读 MMIO |
| LRSB 名表 | `0xF0C7E8–0xF0C850`；`0x1600FE00` | 同上 |
| SEN set_config | `0xA84660–0xA88198`：LDIV ctrl 拷贝 `0xA84914–0xA8493C`；h_pix 覆盖 `0xA84F30–0xA84F68`；LDIV HAL `0xA85028/0xA85080`（→`0x10944D0`）；LRSB `0xA85384–0xA854C0`（→`0x1097440`） | ◆ |
| SEN LDIV 中断处理 | `ce_imgpipe_sen_ldiv_process 0xA94090`（读 ctx `+0x04/+0x0C/+0x14/+0x1C/+0x24/+0x2C/+0x34/+0x3C`，不写宽） | ◆ |
| LDIV/h-mix DRAM | `0x4_0F820B34`（begin_in+0xB34）、`begin_res+0x08/0x09/0x0C`、ctx `+0x2CC/+0x430`、SEN ctx `+0x3F8` | DRAM 可读候选；录制期 ○ |
| 既有显示侧 | `0x102CDA0`（pre-clamp D）、`0x404F80`（P）、`0x903680`（slot）、`0x102C4D0/0x102C6E0`（裁剪/apply）、`0x1_0FABD318`（通道上限） | u182 已证；geom3 站点 |

*本文件仅写 `work/round11/evf_ce_imgpipe.md`；临时脚本在 `/tmp/u192/`；未连相机、未跑 stage/apply、未写 NAND/DRAM/MMIO，未改其它文档。*
