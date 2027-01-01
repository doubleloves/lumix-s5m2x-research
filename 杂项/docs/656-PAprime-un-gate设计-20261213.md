# 656 · P-A'：dispatcher eep 块 un-gate 补丁设计（60p）

> 2026-12-13 · 纯离线设计；依据 `655`（handler 调用链裁定）、`650`（栈 ctx）、`652`（下游链）、`653`（master）。
> 结论：**P-A（路由到 0x8B3840/0x8DD3A0）不可行**；可行替代 P-A' = 让 dispatcher 的 eep 块在 60p 执行，恢复 flags + 8-entry ring 初始化。

## 一、为什么 P-A 不可行（655 硬证据）

1. `0x8B3840` 全镜像 **6 个 BL 调用点 / 4 个函数，全部静照族**（0x8980D0/0x89A800/0x89AC30/0x8A0900）；无视频调用者。
2. S9 `0x8DD3A0` 同样 6 点全静照；S9 60p monitor `0x8C51A0` 在 `0x8C7C7C` **直接调 f_entry**，不经过 handler。
3. handler 的 alloc/f_entry 由 `param+0x77..0x7A` 门控；静照 builder `0x8B2D90` 大多数路径硬清 0。
4. `0x847F38` 的 `P+0xE64=0` 是死端字段（唯一读点同函数搬 P+0x1EEC）；frame 0x70 无 param/out，插 call 无合法 x0/x1/x2。
5. 视频 monitor 的 PAS 来自独立 **8-entry memory-bank ring**（表 `0x116FBF710`，idx `0x116FBEF18`），不来自静照 AllocPasBuffer。

## 二、真正的同源 gate（655/650）

```asm
; dispatcher 0x89F2A0
089F4B4  strb w2,[sp,#0x188]    ; ctx+0x30 = request[0]
089F4B8  bl   0x8A6EF0          ; 谓词 = (*(u32*)(0x116EA4148+4) > 1)
089F4C4  b.eq 0x89F4D4
089F4C8  ldrb w0,[sp,#0x188]
089F4CC  cbz  w0,0x89F4D4
089F4D0  strb wzr,[sp,#0x188]   ; ★ 60p 强制清 0（1 条 4B）
089F830  ldrb w0,[sp,#0x188]
089F834  cbz  w0,0x89FD00       ; ★ ctx+0x30==0 → 跳过整个 eep 块
089F898  eor  ...               ; ctx+0x3C..3F = !EEP(0x10F8888D8).bit13
089F9AC..0x89F9C8 bl ×8         ; ★ 8-entry ring 一次性初始化；0x89F9B4 bl 0x8A7F50
```

60p：`ctx+0x30=0` → `0x89F834` 跳到 `0x89FD00` → flags 不写、ring 不初始化 →  
`ctx+0x238` 查 ring 得 0 → `0x89AD54` 清 flags → monitor 选 0x80B → 无 PAS 产品。

## 三、P-A' 补丁候选（按精确度排序）

### P-A'1（最小，4B NOP）
```
file 0x89F834: 60 26 00 34 → 1f 20 03 d5   ; NOP cbz w0,0x89FD00
```
- 效果：eep 块无条件执行；flags 与 ring 初始化都恢复；
- 风险：**全模式生效**（eep 块含全部模式/IQ/驱动配置 + 8 个内存池初始化），可能改预览/静照/其它帧率；这是历史 E1 的同址 patch。
- 必测：60p f_entry>0、record+0xC98=1、ctx+0x238≠0、ring entry 非空；预览/30p/静照不回归。

### P-A'2（模式条件化，推荐但复杂）
在 `0x89F830/0x89F834` 做 cave hook：
```
if (is_target_60p(ctx/request)) ctx+0x30 = 1;
replay original cbz
```
- 目标模式判据候选：SDM h @0x8AE478、record+0x16C、request[0]、[request+0x418]、EEP bit13；
- 需先只读采这些值（V-D），避免把“60p”写死成错误条件；
- 风险：仍需执行整块 eep 配置，无法只挑 flags/ring 两个子效果（除非再拆块内调用）。

### P-A'3（只初始化 flags/ring，不跑整块）
- 在 60p 路径单独复现：
  - `ctx+0x3C..0x3F = !EEP(0x10F8888D8).bit13`；
  - 8-entry ring 初始化（`0x89F9AC..0x89F9C8`，含 `0x8A7F50`）；
- 这是“绕开 eep 块”的定向补丁，理论上副作用最小，但需要精确复现 ring 的 8 次调用与参数；复杂度高于 4B NOP，必须先只读把 ring 初始化参数采全。

## 四、先做的只读 V-D（不写业务码）

| 探针 | 站点 | 采样 | 判据 |
|---|---|---|---|
| V-D1 | `0x89F830` | ctx+0x30、request[0]、[request+0x418]、谓词返回、LR | 60p 是否进入；与预览/30p 对比 |
| V-D2 | `0x89F834` | 分支方向 | 60p 是否 skip |
| V-D3 | `0x89F9B4` / `0x8A7F50` | 调用次数、入口参数 | ring 是否初始化 |
| V-D4 | `0x8A7600` | entry+8/+0x10、ctx+0x238/+0x240 | ring 表项是否空 |
| V-D5 | `0x8CBDA0` / `0x89BE60` | a4、record+0xC98 | 产品/使能 |

正对照：预览 / 30p / 静照；eep bit13 需从 EEP 读（只读）。

## 五、风险与止损

- eep 块是全模式配置入口，无条件 un-gate 可能首屏/预览/录制 fatal（历史预览路 6 类 fatal 的教训）；
- 60p 下 eep 块内的 ring 初始化是否与视频 ring 的生命周期/释放匹配，未闭环（○）；
- 若 V-D 显示 60p `ctx+0x30` 非 0（与 650/655 静态假设冲突），P-A' 的前提要重写；
- 任何写补丁前必须 V-D 全绿 + 单变量 + FLAGS=1 + 回滚包；fatal 即停。

**一句话：P-A 不可行；P-A' 的真源是 dispatcher eep 块被 ctx+0x30 门控跳过。最小候选是 0x89F834 NOP，但必须先 V-D 只读确认 ctx+0x30/ring/flags，再谈写。**

---

## 六、P-A'2：条件化 un-gate（660）

### 判别源（◆ 静态可算）
- `request+0x20` = drive_info（=movieCtx+0x78）→ `drive_info+0x1C` = **eSM（u32）**；
- eSM 索引静态表：
  - fps×100：file `0x20A2050`（5994/5000/2997/11988）；
  - T0（eSM→SDM id）：file `0x209E810`；
  - SDM 指针表：file `0x20C4320`；SDM `+0x24`=h、`+0x14`=Hact、`+0x40`=Vact。
- 443 真机档位校验：eSM42→SDM18/h2/5994（FF 1080p59.94）、eSM46→SDM7/h2/5994（MOV 1080p60）、eSM22/26→SDM7/h2/5994；eSM30→SDM13/h1/5994（APS-C 60p，已有 PDAF，排除）。
- **60p-only 位图**：NTSC 60p 且 h≥2 = bits{22,26,42,46} = `0x0000440004400000`。

### 关键否证
视频 VdOut 家族 `request[0]` 恒 0（4 个构造点显式清零）⇒ dispatcher `0x89F834` 的 `ctx+0x30==0` gate 对 30p/60p 同值；**单靠 gate 无法区分模式，必须外部条件**。单个 4B/8B 条件分支不可行；至少 1×4B hook + ≤0x40B cave。

### 两个实现（660，字节已复核）
- **2a 首选（语义最小）**：
  - hook file `0x840300`：`e87b0194` → `c4f20194`（bl cave）；
  - cave 仅对目标 eSM 置 `request[0]=1`，尾跳 dispatcher（0x89F2A0）；一次覆盖 4 个构造点；
  - 依赖谓词 `[0x116EA4148+4]>1==0`（◇；否则被清回 0，安全 no-op）。
- **2b 兜底（确定性）**：
  - hook file `0x89F824`：`b71d0094` → `7b750094`；
  - cave 复刻原谓词+EEP 标志写，再按 eSM 位图直跳 run `0x89F838`/skip `0x89FD00`，绕过 gate 与谓词。
- cave 只能覆盖现有函数（无零填充，636 §36）：候选 `0x8BCE10`=工厂 Kizu 检查 Main（0x450B，正常不触发；风险=工厂模式失效）。

### 回放验证
1) 纯离线 Unicorn 回放 cave，eSM 0..63 全扫断言=位图；
2) 静态字节逐条反汇编回验；
3) 模拟器模型 hook 在 PA `0x4_1D276300`/`0x4_1D2D5824` 打印 eSM/谓词，三窗口（30p/60p/APS-C60p）；
4) 补丁判据：`ctx+0x3C..0x3F≠0`、ring 初始化执行、`ctx+0x238≠0`、f_entry 产品非空。

**结论：无条件 0x89F834 NOP 仅作最坏情况对照；正式候选是 2a/2b 的 eSM 条件化。但 cave 覆盖工厂函数，风险高于 4B NOP；仍需 V-D 只读先确认 eSM/谓词/块状态。**

---

## 七、2a 语义勘误（663）

- eSM 是 u32 **值**，不是位图；条件改为 `eSM ∈ {22,26,42,46}` 的相等比较；
- 修正后 cave 76B，sha `03483377b9585dc1…`；Unicorn eSM 0..63 值全扫，仅四个目标值置 `request[0]=1`，其余不变；
- 2b 伪代码同步改为 eSM 值相等比较；
- 仍未生成安装包；V-D/真机只读确认前禁止安装。

---

## 八、EEP bit13 已核实（2026-12-13）

本地 V2.7 eep_fix 镜像 `18_eep_fix.bin` 在 `+0x188D8` 均为 **0x0713**（bit13=0）⇒ un-gate 后 `ctx+0x3C..0x3F=1`。  
因此 P-A' 的 flags 侧预期确定；仍取决于：
- `0x89F4D0` 是否被谓词 `[0x116EA4148+4]>1` 清回；
- eSM 条件是否命中（2a）；
- ring 初始化是否执行（V-D2）。

---

## 九、真机否决（666）

V-D2 显示 60p 下 ctx+0x30 非 0、eep 块执行、0x8A7600 被调用、predicate false；  
⇒ 本设计的“eep 块被 ctx+0x30 跳过”前提不成立。P-A' 与 2a/2b 均**暂停**；v827 4B NOP 包封存不装。  
下一步转向 ring 表项/写后清零/f_entry 门。
