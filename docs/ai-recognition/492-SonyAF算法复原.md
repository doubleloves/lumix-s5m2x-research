# 492 · Sony A7M4 AF 算法复原（CP + appFw 两层）

> 系列：490 Sony AF 评估 → 491 松下补丁 → **492 算法复原**
> 对象：`CPAPP-B.BIN`（16,236,816 B，ARM32/Thumb-2，VA=file+0x108000）+ `appFw.so`（99,221,508 B，AArch64）
> 方法：字符串 xref → 函数边界 → 逐指令反汇编 → 伪代码；只读本地
> 证据分级：**◆** 指令/数据直证｜**◇** 结构/命名推断｜**○** 未闭环
> 日期：2026-12-08

---

## 0. 一页纸：Sony AF 到底怎么算

**不是"一个公式"，是三层：**

| 层 | 在哪 | 做什么 | 本文 |
|---|---|---|---|
| **CP 选择层** | `CPAPP-B.BIN`（ARM32） | 每帧：876 个源区 → 每区 defocus → 每候选 min → 人脸/目标 top 保持 → 提交 | §2–§7 |
| **appFw 控制层** | `appFw.so`（AArch64） | AF 区型/zone/spot 打包下发；人脸优先级/主体跟踪参数 | §8 |
| **DSP kernel** | **不在本包**：`CPIMG.DAT` 是图形库、`IDT_CAM` 是 IDT、AF 名只有名字 | `sa_linear_phase` 等 6 个核心名只出现名字；payload 不在本 UPD | §10 |

**十条结论（◆/◇）：**

1. **AFarea 是两层**：候选矩形 A（`mgr+0x470`，0x10 B/项，`mgr+0x474` 个）+ 源区 B（`[[mgr+0x46C]+4]`，0x20 B/项，带 **s32 defocus**）；不是一张数组。
2. **区→候选有映射**：`mgr+0xF0[i]` 把源区 i 映射到候选矩形 ci；全局掩码 `0x10C86B8[i]` 先过。
3. **每候选取 min signed defocus**：类型门 `(type&0x90DF)==0x10`，候选有效 `+4==1`，哨兵 `0xFFFF8000→0x8000`。
4. **DefocusInfoTranslator**：`zpd_area_num>0x36C(876)` 报错；`[sl+4]` u16 对取点，加偏移，两次虚调用，x/y 各 `>>1`。
5. **DefocusFace 三态**：模式门 → "tracking for a face/not faces"；否则 movie lock-on / movie AF assist / 非电影。
6. **top 保持**：当前 top 状态 `+0x25∈{1,2}` 且 `M+0x3B4C` → 直接保持，不重选；否则 `PreTopFace` 在 lock-on range 内保持。
7. **两套判据**：静态 **Min reliable DF**（`num_reliable` 门 + `(+0x30<<8)≥k*num_reliable`，取 `+0x18` 最小）；视频 **Min Average DF**（`(+0x2C<<8)≥k*num_no_err`，取 `sum_df/num_lockon` 最小）。
8. **8 槽**：CP 侧 8×0x3C 统计块（faceID@+4）+ priority 数组 `M+0x2F58`；人脸记录 stride **0x550**。
9. **重叠/扩展**：`ExpandJudgeAfareaOverlapArea` angle 0/1/2，非对称扩展 `m/2m`；`Before/AfterExpandLockon defocus_th` 动态带。
10. **appFw 的 `mp/cp` 不是主/相机处理器**：`convert_focus_area_mp_to_cp` 是 **UI 视图层→内容层**（24→5）；真正下发是 `set_af_area_i`/`set_param_af_area_msg`。

---

## 1. 先破三个坑

| 坑 | 实际 |
|---|---|
| "Sony 没有网格" | 错。Sony 是**两层**：候选矩形 A + 876 源区 B；只是不叫 13×5 |
| `convert_focus_area_mp_to_cp` = 主处理器→相机处理器 | 错。`mp/cp` 是 **UI 视图/内容层**；app→CP 真实通道是 `set_af_area_i` |
| AF 算法在 `/sabin` 的 `sa_*.bin` | 错。`/sabin` 39 个文件全是图像 kernel；AF 逻辑在 CP/appFw |

---

## 2. AFarea：五层结构

| 层 | 位置 | 元素 | 内容 | 证据 |
|---|---|---|---:|---|
| **A 候选矩形** | `mgr+0x470`，`mgr+0x474` 个 | 0x10 B | 4×u32 `(x0,y0)-(x1,y1)` | ◆ |
| **B 源区** | `[[mgr+0x46C]+4]` | 0x20 B | `+0x00 type/valid`、`+0x04 s32 defocus`；上限 0x36C=876，保护 0x36D=877 | ◆ |
| **C 区→候选映射** | `mgr+0xF0` | u8×877 | 源区 i → 候选 ci；初始 0xFF | ◆ |
| **D 统计块** | `M+0x2F58` 等 | 0x3C ×8 | `num_no_err@+0x24`、`num_reliable@+0x28`、`num_lockon@+0x2C`、`sum_df_abs@+0x34`、faceID@+4 | ◆ |
| **E 人脸** | `M+0x4C0` 链表 / `M+0x4D8` 数组 | stride 0x550 | faceID@+4、双眼@+8/+0xA/+0x10/+0x12、size@+0x2C、defocus@+0x6E | ◆ |

**数据流**：每帧入口 `0x27DFB0` → `set_afarea 0x27BA3C` 缓存 5 个指针/计数 → `select_per_candidate 0x27BD30` 遍历 A → 每个候选调 `pick_min_defocus 0x27BBE8` 遍历 B。

---

## 3. 每帧选择：A 层遍历 + B 层 min

```c
// 0x27DFB0 每帧入口
if (mgr->+0x84 && sl && sb && r8) {
    out[0]=0x8000; out[1]=0x8000;
    set_afarea(mgr, sl, sb, r8, r6, &local);   // 0x27BA3C
    select_per_candidate(mgr, out);            // 0x27BD30
}

// 0x27BD30：遍历候选矩形 A
for (i=0; i<mgr->+0x474; i++) {
    Rect *r = (Rect*)(mgr->+0x470 + i*0x10);
    log("Valid AFarea[%u]: (%3u,%3u)-(%3u,%3u)", i, r->x0,r->y0,r->x1,r->y1);
    out[i] = pick_min_defocus(mgr);            // 0x27BBE8
}

// 0x27BBE8：每个候选里找 min signed defocus
n = *(u16*)(mgr->+0x468 + 0x10);               // 源区数
if (n > 0x36C) n = 0x36D;
best = 0xFFFF8000;
for (i=0; i<n; i++) {
    if (byte[0x10C86B8+i] == 0) continue;       // 全局 per-area 掩码
    if (sub_714F3A(mgr->+0x464, i) != 1) continue;
    ci = byte[mgr->+0xF0 + i];                 // B→A 映射
    if (ci >= countA) continue;
    if (*(u32*)(mgr + ci*0x10 + 4) != 1) continue; // 候选有效
    B = (s32*)(*(u32*)(mgr->+0x46C + 4) + i*0x20);
    if ((B[0] & 0x90DF) != 0x10) continue;      // 类型/有效门
    if (best < B[1]) continue;                  // signed，取最小
    best = B[1];
}
return best == 0xFFFF8000 ? 0x8000 : best;
```

> 关键：**每候选一个 min defocus**，不是全图一个 min；候选 A 的个数由 zone/spot/tracking 决定。

---

## 4. 区号→点：DefocusInfoTranslator

```c
// 0x27CA98
bool translate(Ctx *c, Point *out, u32 idx, AreaDesc *sl, Desc5 *r5, Desc6 *sb) {
    if (idx > 0x36C) { log("...zpd_area_num:%d zpd_max:%d", idx, 0x36D); return false; }
    sum = r5->+0x30 + r5->+0x34 + r5->+0x38 + r5->+0x3C;
    x = ((u16*)(sl->+4))[idx*2+0];
    y = ((u16*)(sl->+4))[idx*2+1];
    if (sum > idx) { x += r5->+0x70; y += r5->+0x72; }
    Point p = {x,y};
    if (!vtbl[c+4][+8](sb->+0xC, sb->+0x18, sb->+0x1A, &p)) return false;
    if (!vtbl[c+8][+8](sl, &p, &tmp, out)) return false;
    out->x >>= 1; out->y >>= 1;
    return true;
}
```

`0x27CBB0` 的 `select_area`：`[r6+0x88] == -1` → 打印 `Not Select Point` 返回 0；否则虚调用 `[c]+0x18`。

---

## 5. 人脸/目标：DefocusFace 三态

```c
// 0x27CDDC
void df_face_dispatch(Ctx *c) {
    c->+0xC = 0; c->+0x10 = 0; M->+0x43A8 = 1;
    if (M->+0x4C8 == 0) return;                 // 人脸链表空
    face *f = sub_73C0DA(M); if (f) f->+0x525 = 1;
    if (sub_72379E(M) != 1) return;
    if (M->+0x3A03 != 0) {                      // 模式门
        if ((u8)(f->+0x25 - 1) <= 1) { M->+0x43A8=1; log("Tracking for a face"); }
        else                          { M->+0x43A8=0; log("Tracking for not faces"); }
        return;
    }
    // 否则：movie lock-on / movie AF assist / 非电影
}
```

### 5.1 top 保持（0x27D074）

```c
if (cur && M->+0x3B4C != 0 && (u8)(cur->+0x25 - 1) <= 1) {
    log("current top is tracking Face id:%d", cur->+4);
    c->+0x10 = cur->+4; c->+0xC = 1; return true;   // 直接保持
}
face *pre = get_pre_top_face(c);                    // 0x27D4D4
if (pre && pre->+0x4D3 != 0) {
    // 若 M+0x264==0：查 min_df；命中则
    log("PreFaceIsInLockOnRange id:%d min_df:%d", pre->+4, min_df);
    c->+0x10 = pre->+4; c->+0xC = 1; return true;
}
// 否则回退 min reliable / min average
```

### 5.2 两套判据（0x27D668 / 0x27D748）

| 判据 | 用在哪 | 门槛 | 取什么 |
|---|---|---|---|
| **Min reliable DF** | 静态 / Af Select Valid | `num_reliable@+0x28` 门；`(+0x30<<8) ≥ k*num_reliable` | `+0x18` 最小 |
| **Min Average DF** | 视频 AF assist / movie lock-on | `(+0x2C<<8) ≥ k*num_no_err` | `sum_df(+0x38)/num_lockon(+0x2C)` 最小 |

> 这是 Sony 最值得学的**第二维**：不是只看 defocus，还看**可靠样本数/锁定数**；静态用最小，视频用平均。

### 5.3 提交 top（0x27D1F0）

- 若 `cur->+4 == select`：直接返回（已对齐）。
- 否则在 `M+0x4C0` 链表找 `faceID==select` 的节点；`count>=8` 时按 `(face-(M+0x4D8))/0x550` 清 priority 槽；摘除旧 top，`count--`。

---

## 6. 重叠/扩展与 lock-on 阈值

```c
// 0x2844BC ExpandJudgeAfareaOverlapArea
m0 = (d->+0x1C0 * a->+0xA) >> 4;   // h2 * ?
m1 = (d->+0x1BE * a->+0x8) >> 4;   // w2 * ?
switch (angle) {
case 0: e = {a->+4 - m0, a->+6,      a->+8 + 2*m0, a->+0xA + m1}; break;
case 1: e = {a->+4,      a->+6 - m0, a->+8 + m1,   a->+0xA + 2*m0}; break;
case 2: e = {a->+4 - m1, a->+6 - m0, a->+8 + m1,   a->+0xA + 2*m0}; break;
default: log("...angle:%d"); return;
}
judge_overlap(&e, d->+0x18, d->+0x1A, a);   // 0x736C2C
```

```c
// 0x2854DC Before/AfterExpandLockon defocus_th
th = d->+0x20 - d->+0x18;
if (mode == 1) th = th * (u8)sb->+0x11 >> 8;
log("BeforeExpandLockon defocus_th %d", th);
th = (th * sub_72654E(sb, d->+8)) >> 4;
log("AfterExpandLockon defocus_th:%d", th);
hi = d->+0x18 + th; lo = d->+0x18 - th;
// 逐 877 区统计：out+0x00/0x04/0x08/0x0C/0x10/0x18
```

---

## 7. 眼/关键点：DefocusKeypoint

- 文件：`priority_defocus_keypoint_selector.cpp`；入口 `0x2A09C0`。
- 输入：`k->+0x1C` 非空（否则 `getLcZpdResultInfo fail`）；矩形 `k->+0x70..+0x76`，坐标各 `>>1`。
- 控制流：`0x2A0C68` → 填 keypoint 统计 → `sub_74E768` → `PreFaceIsInLockOnRange num:%d in-range:%s` → 命中直接返回；否则 `0x2A1360` 精选（○ 未展开）。

---

## 8. appFw 层：AF 区型/优先级/主体

### 8.1 三层枚举

| 层 | 值域 | 作用 |
|---|---|---|
| 模型 `setting_autofocus_area_contrast_detect_af_t` | 7（0…6） | UI 菜单区型大类 |
| 视图 `view_mp_af_window::af_area_type_t` | **24（0…23）** | UI 画法（wide/zone/spot/expanded/tracking/custom） |
| 内容 `cp_af_window_focus_area_t` | **5（1…5）+0** | UI 分发器的 5 种画法 |

> `convert_focus_area_mp_to_cp` 是 **24→5 的 UI 画法映射**，不是主处理器→相机处理器。

### 8.2 真实 app→CP 通道

`set_af_area_i`（`0x35E6320`）→ `set_param_af_area_msg`：

| 消息偏移 | 含义 |
|---:|---|
| `+0x08` | CP 区类型（0/1/3/0xB/0xC/0xD） |
| `+0x0A/+0x0C` | spot X/Y（u16 直拷，无比例） |
| `+0x12` | zone（1…9） |
| `+0x16/+0x17` | 标志 |
| `+0x1A` | custom 索引（0…3） |
| `+0x1C/+0x1E` | custom 宽/高 |

PID：`PID_SET_AF_AREA=0x4023`、`PID_SET_ZONE=0x4035`、`PID_SET_FACE_PRIORITY_TRACKING_MODE=0x408D`、`PID_SET_FACE_SELECT=0x4092`。

### 8.3 优先级/主体

- `curr_top/select_top/PreTopFaceID/add priority face ID` **只在 CPAPP-B**；appFw 0 命中。
- appFw 只下发：`PID_SET_FACE_PRIORITY_TRACKING_MODE=0x408D`、`PID_SET_FACE_SELECT=0x4092`、`PID_SET_TRACKING_EYE_SELECT_MODE=0x4100`。
- 主体 6 类：HUMAN/ANIMAL/BIRD/INSECT/CAR_TRAIN/PLANE；shift range/sensitivity 各 1…5（NARROW…WIDE），PRM 2957…2967。

---

## 9. 与松下 13×5 的对照

| 维度 | Sony | 松下 | 能学什么 |
|---|---|---|---|
| 区/点 | 候选矩形 A + 876 源区 B + 映射 `mgr+0xF0` | 13×5 选格 + 41×19 PD | **两层分解**，不是"没有网格" |
| 选择 | 每候选 min signed defocus | 每格直方图分数 | 候选内 min，可抑制噪声 |
| 可靠性 | 8×0x3C：`num_no_err/num_reliable/num_lockon/sum_df` | 无同名结构 | **第二维**，最值得借 |
| 保持 | 当前 top 状态 1/2 + PreTop 在 lock-on range | 5 帧历史点，无 top 状态 | 加 2 bit top/pre-top 保持 |
| 静态/视频 | min reliable vs min average | 共用一套 | 视频用平均、静态用最小 |
| 扩展 | angle 0/1/2 非对称扩展 | 6 槽矩形 | 贴边/出框扩展 |
| 眼 | keypoint selector（坐标减半） | PFID 眼位 | 独立眼区选择 |
| 数量 | 876/8/0x114 | 65/779/6 | **量纲不同，不能直接对齐** |

### 三条最小可借鉴（给松下补丁 B）

1. **可靠性第二维**：在 `0x395020` 选格时，除分数外加"该格有效样本/锁定数比例门"。
2. **top 保持**：加 2 bit 状态（current/prev），命中 lock-on 条件保持 N 帧，避免 13×5 单格跳变。
3. **视频平均/静态最小**：视频用 `sum/num_lockon`，静态用 min。

---

## 10. 边界：算法拿到了多少

| 项 | 状态 |
|---|---|
| CP 选择/人脸/锁焦/扩展/关键点 | **◆ 逐指令反汇编 + 伪代码** |
| appFw AF 区型/通道/优先级参数 | **◆ 反汇编 + 消息布局** |
| AF DSP kernel（`sa_linear_phase` 等） | **不在本包**：6 个核心名只出现名字；`/sabin` 39 个全是图像 kernel |
| `CPIMG.DAT` | **图形数据库**（CPIR v1，668 条，2 B/像素，无名字/无代码/AF 0 条），不是 kernel 容器 |
| `SABIN/IDT_CAM.BIN` | **IDT DSP task bundle**（7 个任务头，167,312 B），是 AF 上游的人脸/眼检测通道，不是 AF 跟踪 kernel |
| `nflasha5` 的 SA 模块 | 34 个已加载镜像 = 26 唯一 + 8 页缓存，**无 AF 核心模块** |
| AF1 112 名 | 110 唯一；rootfs 只有 5 个独立文件；**105 个只有名字**，没有 payload |
| AF DSP ISA | Sony 自研 **SABIN DSP**（16-bit 码流，非 ARM/Thumb/AArch64/CEVA；未加密 ◇；入口 ○） |
| `0x2A1360` keypoint 评分 | ○ 未展开 |
| `mgr+0xF0`/`0x10C86B8` 写者 | ○ 未定位 |
| 候选矩形坐标单位 | ○ 未定量 |
| 8 槽上限 | CP 侧 8×0x3C ◆；appFw 侧未证实 |

> **这不是"解包就有算法"**：算法在 CPAPP-B 的 ARM32 代码里，是通过反汇编复原的；DSP kernel 本体不在包内。

---

### 10.1 DSP kernel 到底在哪（12c 结论）

| 问题 | 结论 | 证据 |
|---|---|---|
| `CPIMG.DAT` 是 kernel 容器吗 | **不是**：CPIR v1 图形数据库，668 条 ×20 B，2 B/像素，无名字/无代码/AF 0 条 | 0x14=668；记录 `(size,w,h,flags,x,y,dx,dy)`；668/668 闭合 |
| `SABIN/IDT_CAM.BIN` 是 AF 吗 | **不是**：7 个 IDT DSP task 头（`3D 00 ?? B0 42 34`），是 AF 上游的人脸/眼检测通道 | 167,312 B；7 头；熵 6.582 |
| `/sabin` 有 AF kernel 吗 | **没有**：39 个全是图像 kernel；AF1 的 6 个核心名只出现名字 | ext2 列表；nflasha5 34 个 SA 模块无 AF |
| 全包能找到 AF payload 吗 | **不能**：6 个核心名只命中 32 个地区 bank + nflasha5 目录块；nflasha3/8/15、CPAPP、AV-CAM、CPIMG、IDT_CAM 全 0 | 185 文件扫描 |
| AF1 112 名与 rootfs | 110 唯一；rootfs 只有 5 个独立文件；**105 个只有名字** | AF1 名块与 nflasha5 目录块逐字节相同 |
| 加载路径 | 两级：路径表 + `SetSaMMUPageEntry` → `SaProgStartDmac` → `SaStartUp`；打开 `/usr/sabin/sa_sabin_cp_cam_post.bin` | CPAPP 0x18CD80/0x403A34；AV-CAM 0x43FB48 |
| AF DSP ISA | Sony 自研 **SABIN DSP**（16-bit 码流；非 ARM/Thumb/AArch64/CEVA；未加密 ◇；入口 ○） | 无 ELF/压缩头；码密集区熵 6.28–6.58 |

> **要拿真正的 AF DSP 内核，只有两条路**：① 含 `nflasha2/6/18` 的完整 UPD 包；② 从设备 `/system/sabin`、`/usr/share/dspbin-mag` 只读导出。本包只能到 CP/appFw 层。

---

## 11. 产物

| 文件 | 内容 |
|---|---|
| `sections/12a-cp-af.md` | CP 侧 25 函数/79 字段/P1–P10 伪代码 |
| `sections/12b-appfw-af.md` | appFw 区型/通道/优先级/主体参数 |
| `sections/12c-cpimg-kernels.md` | CPIMG 图形库/IDT_CAM/SABIN/加载路径/AF 名映射 |
| `data/cp_af_functions.csv` | 函数/VA/file/大小/作用 |
| `data/cp_af_fields.csv` | 结构/偏移/类型/含义 |
| `data/cp_af_pseudocode.md` | 伪代码全文 |
| `data/cpimg_entries.csv` | CPIMG 668 条 |
| `data/af_kernel_map.csv` | AF1 112 名 → 真实位置 |
| `drafts/12a/`、`drafts/12b/`、`drafts/12c/` | 反汇编/解析脚本与片段 |

---

*本文完。一句话：**Sony AF 是"候选矩形 + 876 源区 + 每候选 min defocus + 可靠性门 + top/前 top 保持 + 静态最小/视频平均"的显式状态机；最值得学的是可靠性第二维与保持逻辑，不是某个公式。***
