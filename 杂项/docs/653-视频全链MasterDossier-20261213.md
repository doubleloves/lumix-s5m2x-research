# 653 · S5M2X 视频全链 Master Dossier（字节/寄存器/函数级）

> 2026-12-13 · 纯离线合成：`analysis/649`（S9 对照）、`650`（S5 栈 ctx）、`651`（443 证据矩阵）、`652`（f_entry→PD）。
> 口径：S5 app `VA=0x1_1CA36000+file`；S9 app `VA=0x1_1C336000+file`；未连相机、未改包、NAND 未写。
> 等级：◆ 指令/字节直读｜◇ 多源强推断｜○ 未闭环。

## 0. 十句话结论

1. **视频 capture ctx 是栈对象**：`0x89F2A0` 帧 `0x1790`，`ctx=sp+0x158`，`memset 0x1638`（`0x89F2D0`）。
2. `ctx+0x238/+0x240` **有写者**：`0x89ECF0 → 0x8A7F90(id8) → 0x8A7600`，写 `entry+8/entry+0x10`；但被 `0x89D348` 的 `w2=count(ctx+0x3C..0x3F)` 门控，flags=0 时整块不执行。
3. flags 被两条链清零：`0x89C438→0x89B050@0x89B068`（layerA=0）与 `0x89ED34→0x89AD40@0x89AD54`（PAS ptr/size 无效）。
4. **S5 的 alloc→register→f_entry handler `0x8B3840` 静态完整**：`0x8B464C bl AllocPasBuffer 0x8B2140` → `x4=out+8` → `0x8B4924 bl f_entry 0x8CBDA0`；S9 同构 handler `0x8DD3A0`（`0x8DE270 bl 0x8DBC10` → `0x8DE3C0 bl 0x8F4CD0`）。
5. **60p 缺的不是指令/allocator，而是“走到 handler 0x8B3840”的请求/选择路径**；flags=0 使 monitor 不查表、不写 ctx+0x238。
6. S9 视频 ctx 字段整体比 S5 **+0x20**（`0x238/0x240 → 0x258/0x260`）；dispatcher `0x8C85C0`、monitor `0x8C51A0`；S5 monitor `0x89C0E0`、dispatcher `0x89F2A0`。
7. 443 交付闭环的是“读出一侧”：SDM/TG/VdOut/ims/ISP/编码；**不覆盖视频请求→PAS 缓冲→CE/PD 生产段**（651）。
8. f_entry 产品 `0x120B`：`+0x88+i*0x20=pas_info[4]`，`+0x08 address_lsi=a4=ctx+0x238`；handler `0xD4BB90` → `record+0x1C68`；End `0xD3F920` 导出 `param+0x90`（652）。
9. 即使补上 `ctx+0x238`，仍缺 C1 flags、C2 size、C4 `record+0xC98`、C6 `ctx+0x368` 产品、C7 begin_in 门、C8 60p 多记录门（652）。
10. **最小修点 = 请求选择/调用层（app 逻辑），不是单条数据补丁**；若硬补，最小代码点是在 60p 请求路径执行 `0x8B3840` 的 alloc→f_entry 序列（或等价调用 `0x8B2140` 并完成注册），风险=非法 LSI 地址 CE DMA 写飞。

## 1. 全链总图（含函数/字段）

```
[0] 模式/配置  443: SDM(24×0xC0) / TG(182) / VdOut(24×44) / ims / RecMode / T0
        │ 361: T0[46]=10, SDM10 h1v3
        ▼
[1] 请求构造 A/B/C/D  → 0x8402F0 → 0x89F2A0 dispatcher
        │  调用者 0x4EBEB0 / 0x4EC1FC / 0x84C688 / 0x84E3A8
        ▼
[2] 栈 capture ctx = sp+0x158 (frame 0x1790, memset 0x1638)
        ├ +0x00..+0xDC  dispatcher 直写
        ├ +0xE0..+0x1AF  plan  (0x83ECB0→0x978200→0x9834F0→0x9832C0)
        ├ +0x1B0         SDM 指针 (0x83EC90→0x978230→0x982930)
        ├ +0x1B8..+0x287 10 个 {addr,size} 缓冲槽：
        │   A +0x1B8 / B +0x1D8 / C +0x200 / D +0x218 /
        │   E +0x228 / F +0x238(PAS,id8) / G +0x248 / H +0x258 /
        │   I +0x268 / J +0x278
        └ +0x288..      memcpy 0x1398 ← 0x1_16EA4360
        ▼
[3] monitor 0x89C0E0 (x19=ctx, frame 0x1650)
    0x89D348 w2=count(ctx+0x3C..3F)
      ├ w2!=0 → 0x89ECF0 → 0x8A7F90(id8) → 0x8A7600
      │         0x8A768C str x0,[x24]   ; ctx+0x238 ← entry+8
      │         0x8A769C str w0,[x22]   ; ctx+0x240 ← entry+0x10
      └ w2==0 → 跳过，保持 memset 0
    0x89C438 → 0x89B050 @0x89B068：layerA[i]==0 时清 ctx+0x3C+i
    0x89D458 w1：!=0 → f_entry 0x8CBDA0；==0 → 0x80B
    0x89ED34 → 0x89AD40 @0x89AD54：ptr/size 无效时清 ctx+0x3C
        ▼
[4] f_entry 0x8CBDA0 (0x120B)  调用点 0x89E8E0 (a4=[ctx+0x238])
        +0x00 req_id / +0x04 process_id / +0x08 pid16
        +0x0C..0x83 头部 ← a5+0x28 (0x78B)
        +0x88+i*0x20 pas_info[4]：
          +0x00 format / +0x08 address_lsi=a4(+累加) /
          +0x10 lineoffset / +0x14 size_w / +0x18 size_h
        handler 0xD4BB90 → 校验 0xD2BE50 → memcpy record+0x1C68 (0x120)
        End 0xD3F920：record+0xC98!=0 时要求 param+0x90=record+0x1C68
        ▼
[5] begin_in 0x89BE60 (x19=record+0xBDC)
        ctx+0x3C..0x3F → record+0xC98+i*0xC (pas[i].output_enable)
        ctx+0x34→C74 / +0x36/+0x37→C80/84 / +0x38..3B→C94..97 /
        +0x40..44→CC8..CE1
        ▼
[6] StatPas 0xCEEE80
        入口门 [ctx+0x318]+0xC98/CA4/CB0/CBC
        产品指针 ctx+0x368（0x898428/0x8B5A28 装载）
        per-strip CE address_lsi = [ctx+0x368+strip*0x20+0x90]
        CE 写点 0xCF0350(AD1ED0) / 0xCF0384(AD2660)
        ▼
[7] PD
        快照 0x37DC50：dst+0xB0←ctx+0xAEAC(0x30D8) /
          dst+0x3188←ctx+0xDF86(0x30B) / dst+0xA8←u16[ctx+0xC1F84] /
          dst+0xAC←u32[ctx+8] / 头 ctx+0xAEA4/7/8
        环 base 0x1_0FD61E18 / 0x96B8；门 0x388100（41×19，F 门限）
        ▼
[8] AF/镜头：PD 环有效槽 → 0x38A620 → 0x37DCD0 → AF 决策
```

## 2. 各环节证据表

| 环节 | 函数/地址 | 关键字段 | 证据 | 来源 |
|---|---|---|---|---|
| 模式表 | SDM 24×0xC0 @file 0x20C3120；TG 182；VdOut 24×44 @0x20BB280；ims 14 preset | h/v/Hwin/Vwin/+8A/+8E | ◆ | 443/651 |
| 请求 | A/B/C/D 构造器；0x8402F0→0x89F2A0 | job/request 指针 | ◆ | 650 |
| 栈 ctx | 0x89F2A0 frame 0x1790, ctx sp+0x158, memset 0x1638 | 10 buffer slots | ◆ | 650 |
| PAS 槽 F | +0x238/+0x240；`0x8A7600` 写 | id8, count<<20 | ◆ | 650 |
| 清 flag 1 | 0x89C438→0x89B050@0x89B068 | layerA[0..3] | ◆ | 641 |
| 清 flag 2 | 0x89ED34→0x89AD40@0x89AD54 | ptr/size | ◆ | 641 |
| 选择 | 0x89D458 | w1 | ◆ | 630/643 |
| f_entry | 0x8CBDA0, call 0x89E8E0 | pas_info[4], +0x88 | ◆ | 652 |
| 产品 | 0xD4BB90→record+0x1C68；End 0xD3F920 | param+0x90 | ◆ | 652 |
| begin_in | 0x89BE60 | record+0xC98 | ◆ | 652 |
| StatPas | 0xCEEE80；ctx+0x368 | per-strip +0x90 | ◆ | 652 |
| CE | 0xCF0350/0xCF0384 | AD1ED0/AD2660 | ◆ | 652 |
| PD | 0x37DC50；0x388100 | ctx+8/0xAEAC | ◆ | 652 |
| S9 对照 | dispatcher 0x8C85C0, monitor 0x8C51A0, ctx +0x20, PAS +0x258/+0x260 | handler 0x8DD3A0 | ◆ | 649 |
| 443 读出一侧 | SDM/TG/VdOut/ims/ISP/编码 | 不覆盖 PAS 生产 | ◆ | 651 |

## 3. S9 对照与“缺哪一条”

| 项 | S5 | S9 | 差异 |
|---|---|---|---|
| dispatcher | 0x89F2A0, frame 0x1790, ctx sp+0x158, memset 0x1638 | 0x8C85C0, frame 0x17B0, ctx sp+0x160, memset 0x1650 | ctx 字段 ≥0x30 整体 +0x20 |
| monitor | 0x89C0E0 | 0x8C51A0 | 同构 |
| PAS 槽 | +0x238/+0x240 | +0x258/+0x260 | +0x20 |
| 表查询写 | 0x8A7F90→0x8A7600 | 0x8D17F0→0x8D0E60 | 逐指令同构 |
| 分配器 | 0x8B2140→0x8B1ED0 | 0x8DBC10→0x8DB980 | 逐指令同构 |
| 大 handler | 0x8B3840：alloc 0x8B464C→f_entry 0x8B4924 | 0x8DD3A0：alloc 0x8DE270→fill 0x8DE3C0 | 同职责 |
| fill | f_entry 0x8CBDA0 | 0x8F4CD0 | 同构 |
| 请求使能 | 0x847CB0 写 P+0xE64=0 | 0x67DCD0 初始化写 +0xC98=0x13 | S5 未走 PAS 请求 |

**结论**：S5 app 不缺 allocator/handler/f_entry 指令；缺的是 **60p 请求执行 handler 0x8B3840 的路径**，导致共享描述符表项空 → `0x8A7600` 即使被调用也写 0（若表项空）。

## 4. 缺口（按影响排序）

| # | 缺口 | 证据 | 现状 |
|---|---|---|---|
| G1 | 视频请求不执行 alloc→register→f_entry handler 0x8B3840 | 649/650/652 | 代码在，路径不在 |
| G2 | `ctx+0x3C..0x3F` flags=0（layerA/第二清零点），使 `0x8A7600` 块不执行 | 641/650/645 | 需请求/选择层 |
| G3 | CE/StatPas 数据面：`0xCEFB5C` 多记录门、pd_pixel/address_lsi | 560/554/652 | CE 配置执行但 PD=0 |
| G4 | PD 几何/AF 消费：S5 41×19 写死 vs S9 58 字段/41×13 | 638 | 需后续 |
| G5 | h1v3 模式/刷新：S5 无 16:9 FULL60 h1v3 表、SDM 上限 24 | 638/579 | 大工程 |

## 5. 最小补丁设计（按风险排序）

### P-A（首选语义修）：让 60p 请求走 0x8B3840 handler
- **不新增分配器**；调用/路由到 S5 自己的 handler，利用其 `0x8B464C alloc→0x8B4924 f_entry` 链；
- 需要先定位 60p 请求 phase/type 与 handler 调用者（`0x898xxx/0x89A8xx/0x8A09EC`，649 ○）；
- 判据：`0x8B2140 out+8` 高位 `0xFFF0`、size>0；`ctx+0x238=out+8`；f_entry>0；record+0xC98=1；record+0x1C68/param+0x90 非空。

### P-B（硬补）：在 60p 路径调用 `0x8B2140` 并写回
- 入参 `x0=size`、`x1=&out(24B)`；把 `out+8/out+0x10` 写回请求 PAS 字段；
- 需完成共享描述符表注册（直接注册写者 ○；候选 `0x8D81D0`）；
- 风险：LSI 地址格式/对齐/生命周期未闭环，CE DMA 写飞。

### P-C（S9 移植）：搬 S9 请求/分配路径
- S9 handler 0x8DD3A0、fill 0x8F4CD0；两机同构，搬代码/数据面大；
- 仅在 P-A/P-B 都不可行时考虑。

## 6. 先做的只读验证（不写业务码）

| 探针 | 站点 | 采样 | 判据 |
|---|---|---|---|
| V-A | `0x8B3840` 入口 | x0/x1/x2、caller LR、phase | 30p/静照是否执行；60p 是否 0 |
| V-B | `0x8B2140` / `0x8B464C` | 入参 size、out+8/+0x10、LR | 地址格式/对齐/尺寸 |
| V-C | `0x8A7600` | entry+8/+0x10、ctx+0x238/+0x240 | 表项空/非空 |
| V-D | `0x89D348` | w2、ctx+0x3C..3F | flags 与查表门关系 |
| V-E | `0x8CBDA0`、`0x89BE60`、`0xCEF004` | a4、record+0xC98、ctx+0x368 | 产品/使能/产品指针 |

## 7. 与 443 的关系

443 闭环：SDM/TG/VdOut/ims/ISP/编码/文件终端；  
443 未覆盖：请求→capture ctx→buffers、fill/PAS、StatPas/CE/PD 生产段（651 G1–G5）。  
**所以“参照 S9 新增/修补”应该发生在本 dossier 的 [1]–[6]，而不是 443 已闭环的读出一侧。**

## 8. 未闭环

- S5 `0x8B3840` 的 phase/调用者语义（649 ○）；
- 共享描述符表直接注册写者（○，候选 0x8D81D0）；
- S9 运行期未采（无 S9 实机/模拟器）；
- `ctx+0x30` 门控运行期 632 vs 645 矛盾；
- 模板 `0x1_16EA4360` 写者、槽经理 LSI/VA 格式（650 ○）。

**一句话：全链已到函数/字段级；缺口是“60p 请求不走 0x8B3840 的 alloc→register→f_entry handler”，不是 allocator/f_entry 缺失。下一步只读 V-A–V-E，再决定 P-A/P-B。**

---

## 9. 655/656 修正：P-A 不可行，P-A' 才是真源

- `0x8B3840` 全镜像 **6 个 BL 调用点/4 函数，全部静照族**（0x8980D0/0x89A800/0x89AC30/0x8A0900），无视频调用者。
- S9 `0x8DD3A0` 同样 6 点全静照；S9 60p monitor `0x8C51A0` 在 `0x8C7C7C` **直接调 f_entry 0x8F4CD0**，不经过 handler。649 的“S9 60p 由 handler 驱动”◇ 被证伪。
- 真正同源 gate = dispatcher `0x89F2A0` 的 eep 块：
  - `0x89F4B4 ctx+0x30=request[0]` → 谓词 `[0x116EA4148+4]>1` → `0x89F4D0` 强制清 0；
  - `0x89F834 cbz` 跳过整个 eep 块；
  - 块内同时产出 flags `ctx+0x3C..3F=!EEP(0x10F8888D8).bit13` 与 8-entry ring 初始化（`0x89F9AC..0x89F9C8`，`0x89F9B4 bl 0x8A7F50`，entries@`0x116FBF710`）。
- **P-A（路由到 0x8B3840/0x8DD3A0）不可行**（655 五条硬证据）。
- **P-A' = 在 `0x89F4D0`/`0x89F834` 做模式条件化 un-gate（不是 call）**，让 eep 块在 60p 执行，恢复 flags+ring；风险=整块配置/8 个内存池对全模式生效。
- 详见 `analysis/655-handler调用链与PA插入点-20261213.md`、`analysis/656-PAprime-un-gate设计-20261213.md`。

---

## 10. G3/G4：CE/PD 数据面与几何（661）

### CE 分岔
- `0xCEFB58 cmp w22,#1`；`w22=[ctx+0x368+0xC]`（senStripNum）。NOP `0xCEFB5C` 强制单带快路（560），但正确修法应让多记录块自洽。
- `0xCEFC34` 不是“写 4 条记录”，而是用 helper `0xCEBF50` 生成 4 个 `pas_out_area` 块（`sp+0x4B0/0x4C8/0x4E0/0x4F8`）；多带路额外做带边界分割；失败出口 `0xCEFAFC/0xCEFC2C -> w23=0xD`。

### CE 参数
- AD1ED0 param=`sp+0x510`（构造 `0xCF0084–0xCF0168`：+0x00=[x19]、+0x04=u16、+0x0C=0xC、+0x28=3、+0x3C..0x48 区域表、+0x50.. 16B 块、+0xD0、+0xE8）。
- AD2660 param=`sp+0x340`（+0x10=address_lsi）；`address_lsi` 链：`[ctx+0x368+strip*0x20+0x90]`（odd +0x98）→ `sp+0x350`=AD2660+0x10（`0xCF0360–0xCF0384`）；**64-bit 直接作 CE DMA 地址（LSI/PA，无转换）**。
- pd_pixel/mode/int_mode=1/1/2 硬编码（`0xCF0500/0528/0564`）。

### PD 几何/AF
- S5 快照 `0x37DC50`：`ctx+0xAEAC(0x30D8)->dst+0xB0`、`ctx+0xDF86(0x30B)->dst+0x3188`；
  S9 快照 `0x385140`：`ctx+0xA160->dst+0xC4`、`ctx+0xD23A->dst+0x319E`，并额外写 h/v/密度字段（`0x385180–0x385214`）。
- S5 门 `0x388100` 写死 41×19（`0x388180 mov w9,#0x29`、`0x3881A4 sub #0x29`、`0x3881AC sub #0x13`）；S9 门 `0x3901B0` 无 0x29/0x13，几何走快照字段。
- S5 环更新 `0x37DCD0`（stride 0x96B8、key [x0+0xAC]、ring base 0x1_0FD61E18）；S9 publish `0x392340`（tail 0x385250、w1=[+0xBAC]）。

### 结论
P-A' 打开 flags/ring 仍不够：还缺
- D1 合法 LSI 缓冲（address_lsi/size）；
- D2 产品装入 `ctx+0x368`；
- D3 `record+0xC98/pas[]` + End `param+0x90`；
- D4 senStripNum=3 多带区域分割自洽（`0xCEFC34`）；
- D5/D6 S5 41×19 写死 vs S9 运行期几何/快照字段；
- D7 TOP ctrl 值待 S9 比对。

## 11. G5：h1v3 FULL60 模式数据差（662）

### S9 完整包
- SDM24 `0x20BEE58`：h=1/v=3，Hwin6084/Vst232/Vwin1138/Hact6064/Vact1136/class12/stride3072/+8E=1，`+0x70=0x1CCCB530`；
- TG(24,5994) 索引 `0x20BFE60`→记录 `0x20B6390`（clock 0x17700、HD851/HD2 869/VD1882、linebase 200、+0x20=0x10000）；
- VdOut[24] `0x20B3928`；map[24]=0x03 `0x20B31F8`→ims26（desc 0x1DB34D8 count186、表 0x1DB2700、MDSEL=4）；
- 接线 eSM45（list1[31] 0x2098D80）→T0[45]=24 `0x2097A14`→ptr `0x20BF458`；T1[45]=0x40000005。

### S5 限制
- 24 slot×0xC0 @`0x20C3120`；id→ptr `0x20C4320`；解析器 `0x982930` 上限 `cmp #0x18`@`0x982948`；第 25 项 id24 记录预置 @`0x20C44A0` 但扫不到；
- T0[46]=7 @`0x209E8C8`（eSM46 被 60p/30p 共用）；T1[46]=0x1000000E @`0x209EA48`；
- 未引用 id `{0,2,3,8,9,10,14,17,21}`；**id10**（struct 0x20C3F60、desc 0x20C47A8/bigcfg 0x0FA6E340 已按 h1v3 验证、TG(10)/VdOut[10] 原生在）为纯数据首选；
- 扩展 id24 非纯数据：需改解析器 + 指针 + 192B 空区 + VdOut/map/TG 搬迁。

### G5-A 最小数据补丁（245B，复用 id10）
1. `0x20C3F60` 192B ← S9 目标结构（12 行 hex）；
2. `0x20BADD2` map[10] `23→03`；
3. `0x20BB438` VdOut[10] 44B ← S9 值；
4. `0x20BDB4C` TG linebase `320→200`；
5. `0x209E8C8` T0[46] `7→10`。
- 特殊块 `0x90..0xBF` 必须用 S5 SDM23 模板（15/37/4/4、13/37/4/4）；照抄 S9（rec.y=8/0）会触发 StatPas 门失败；
- `+0x8A` 取 S5 原生 0、`+0x8C` 取 1。

## 12. 组合路线（按依赖）

```
G5-A 245B 模式数据 (id10/h1v3)
  → P-A' un-gate dispatcher eep 块 (flags+ring) [4B NOP 或条件化]
  → D1/D2/D3: 合法 LSI 缓冲 + ctx+0x368 产品 + record+0xC98
  → D4/D5/D6: 多带区域/PD 几何/快照
  → CE/PD/AF
```

**P-A' 只是必要不充分；G5-A 与 D1–D6 都是独立缺口。**

---

## 13. 关键新事实（2026-12-13）

- **EEP bit13 已从本地 V2.7 eep_fix 镜像核实**：`18_eep_fix.bin +0x188D8 = 0x0713`（三个镜像一致），bit13=0 ⇒ un-gate 后 `ctx+0x3C..0x3F=!bit13=1`，即 PAS flags 会变为 1。这使 P-A' 的预期效果从“可能”变成“flags 侧确定”。
- **dispatcher 谓词对象**：`0x89F4B8` 载入 `[0x1D2D6418]=0x116EA4148`；`0x8A6EF0` 返回 `u32[obj+4] > 1`。若谓词为真，`0x89F4D0` 会把 ctx+0x30 清 0，P-A'2a 置 request[0]=1 会被清回；若为假则保留。V-D2 必须采 `obj+4`。
- **eSM 判别**：request+0x20=drive_info；u32[drive+0x1C]=eSM；P-A'2a 用相等比较 {22,26,42,46}，不是位图。
- V-D2（v828）将采 `ctx+0x30/request[0]/eSM/pred_obj+4/predicate/block_exec/0x8A7600`，一次判定 P-A'2a 前提。

---

## 14. V-D2 真机修正（2026-12-13，以 666 为准）

60p 窗口：`ctx+0x30` 非 0 4040/4070；eep 块执行 4134；`0x8A7600` 调用 27637；predicate 全 false。  
⇒ **P-A'“60p 跳过 eep/ring”前提被证伪**。656 的 P-A' 降级；v827 封存不装。  
新问题：ring 表项为空 / 写后被 `0x89AD54` 清 / flags 被 `0x89B068` 清 / f_entry 其它门；需 B1b 同 boot 复测 ctx+0x238、flags、f_entry。

---

## 15. V-E/B1b 真机突破（2026-12-13，以 668 为准）

- `0x8A7600` 写 ctx+0x238 的值 **非 0**（V-E：30582/30570 非 0，last 0x462032400，size 0x32000）；
- B1b 同 boot：**151 次 `w1≠0 + PAS=1 + f_entry=151`**；
- 其余 ~26k 帧 `w1=0/PAS=0`；⇒ 60p 的 f_entry 链不是死的，问题是**写后清零/需求 size 不匹配**；
- P-A'（eep un-gate）彻底无关；
- 下一步 V-F：hook 0x89AD40（ptr/size/需求 w0）与 0x89B068（layerA），定位清除原因。
