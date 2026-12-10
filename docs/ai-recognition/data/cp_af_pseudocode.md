# CPAPP-B.BIN AF 选择算法伪代码（Sony A7M4 CP/RTOS）

> 所有地址为 **VA = file + 0x108000**；`◆` 逐指令确认，`◇` 结构/命名推断，`○` 未闭环。
> 本文只描述 **Sony CP 侧**（`CPAPP-B.BIN`），不涉及松下实现。
> 符号：`mgr` = 0x27CDDC/0x27D074 的 `this`（含全局 manager 指针 `[this]`）；`M` = `*mgr`。

---

## P1. 每帧入口：AFarea 缓存 + 候选区遍历 ◆

```c
// 0x27DFB0（AF 帧驱动）→ 0x27E04E
// 取 4 个指针：sl=0x715268(...), sb=0x71528c(...), r8=0x7152a0(...), r6=0x7152b0(...)
if (mgr->+0x84 != 0 && sl && sb && r8) {
    out[0] = 0x8000; out[1] = 0x8000;              // 0x27E006-0x27E014
    set_afarea(mgr, sl, sb, r8, r6, &local);        // 0x27BA3C
    select_per_candidate(mgr, out);                 // 0x27BD30
}
```

```c
// 0x27BA3C：把 5 个值缓存进 manager
mgr->+0x468 = a1;      // 源区描述符 desc（+0x10 = 源区数 u16）
mgr->+0x46C = a2;      // 区描述符（+0x04 = 0x20B 源区数组基址）
mgr->+0x470 = a3;      // 候选矩形数组（0x10 B/项）
mgr->+0x474 = a4;      // 候选矩形数
mgr->+0x460 = a5;      // 另行保存
memset(mgr+0xF0, 0xFF, 0x36D);   // 0x27BA74：面积索引→候选索引表初始化为 0xFF
for (i = 0; i < byte[mgr->+0x478 + 1]; i++) {  // 0x27BA8A
    ((u32*)(mgr+8))[2*i] = 0; ((u32*)(mgr+8))[2*i+1] = 0;  // 清 0x10 表
}
```

---

## P2. 候选区遍历：每个候选矩形求一个 defocus ◆

```c
// 0x27BD30
void select_per_candidate(Ctx *c, s32 out[]) {
    out[0] = 0x8000; out[1] = 0x8000;              // 只预置 2 槽，但下面写 N 槽
    for (i = 0; i < c->+0x474; i++) {              // 候选矩形数
        Rect *r = (Rect*)(c->+0x470 + i*0x10);     // 4×u32：(x0,y0)-(x1,y1)
        log("Valid AFarea[%u]: (%3u,%3u)-(%3u,%3u)", i, r->x0, r->y0, r->x1, r->y1);
        if (i == 0) { dump_subarea(c); dump_attr(c); }
        out[i] = pick_min_defocus(c);              // 0x27BBE8；写 out[i]，i 可 >1
    }
}
```

---

## P3. min defocus 选取（含 zone→候选映射）◆

```c
// 0x27BBE8
s32 pick_min_defocus(Ctx *c) {
    u16 n = *(u16*)(c->+0x468 + 0x10);             // 源区数
    if (n > 0x36C) n = 0x36D;                      // 876 正常上限，877 保护值
    u8  mid = (*(u8*)(c->+0x478 + 1) - 1) / 2;     // 中点候选索引
    s32 best = 0xFFFF8000;                         // 哨兵

    if (*(u32*)(c + mid*0x10 + 4) == 1) {          // 中点候选有效 → 快路径
        for (i = 0; i < n; i++) {
            if (byte[0x10C86B8 + i] == 0) continue;        // 全局 per-area 使能掩码
            if (sub_714F3A(c->+0x464, i) != 1) continue;   // 该区资格查询
            if (byte[c->+0xF0 + i] == mid) return 0;       // 映射到中点 → 直接 0
        }
        return 0x8000;
    }

    for (i = 0; i < n; i++) {
        if (byte[0x10C86B8 + i] == 0) continue;
        if (sub_714F3A(c->+0x464, i) != 1) continue;
        u8 ci = byte[c->+0xF0 + i];                 // ★ area i → 候选矩形 ci
        if (ci >= *(u8*)(c->+0x478 + 1)) continue;
        if (*(u32*)(c + ci*0x10 + 4) != 1) continue; // 候选矩形有效性 == 1
        s32 *B = (s32*)(*(u32*)(c->+0x46C + 4) + i*0x20);
        if ((B[0] & 0x90DF) != 0x10) continue;      // 类型/有效门
        if (best < B[1]) continue;                  // signed 比较，取最小
        log("afarea:%u, defocus(%d)", i, B[1]);
        best = B[1];
    }
    if (best == 0xFFFF8000) best = 0x8000;
    return best;
}
```

---

## P4. DefocusInfoTranslator：区号→点 ◆/◇

```c
// 0x27CA98，vtable slot 0xC18C0C
bool translate(Ctx *c, Point *out, u32 zpd_area_num, AreaDesc *sl, Desc5 *r5, Desc6 *sb) {
    if (zpd_area_num > 0x36C) {                     // 0x27CAAA
        log("[DefocusInfoTranslator]zpd_area_num:%d zpd_max:%d", zpd_area_num, 0x36D);
        return false;
    }
    u32 sum = r5->+0x30 + r5->+0x34 + r5->+0x38 + r5->+0x3C;  // 4 段计数
    u16 x = ((u16*)(sl->+4))[zpd_area_num*2 + 0];   // stride 4 的 u16 对
    u16 y = ((u16*)(sl->+4))[zpd_area_num*2 + 1];
    if (sum > zpd_area_num) { x += r5->+0x70; y += r5->+0x72; }  // 0x27CAF2-0x27CB0E
    Point p = {x, y};
    // 两次虚调用：接口 [c+4]，方法 +8；接口 [c+8]，方法 +8
    if (!vtbl[c+4][+8](sb->+0xC, sb->+0x18, sb->+0x1A, &p)) return false;
    if (!vtbl[c+8][+8](sl, &p, &tmp, out)) return false;
    out->x >>= 1; out->y >>= 1;                     // 0x27CB40-0x27CB52
    return true;
}

// 0x27CBB0：select_area 日志 + "Not Select Point"
bool select_area(Ctx *c, ...) {
    log("[DefocusInfoTranslator]select_area:%d", *(s32*)(r6+0x88));
    if (*(u32*)(r6+0x88) == 0xFFFFFFFF) {           // -1
        log("[DefocusInfoTranslator]Not Select Point");
        return false;
    }
    return vtbl[c][+0x18](c, ...);                  // 0x27CBF6 间接调用
}
```

---

## P5. DefocusFace 主分派 ◆

```c
// 0x27CDDC  file: priority_defocus_face_selector.cpp
void df_face_dispatch(Ctx *c) {
    c->+0xC = 0; c->+0x10 = 0;
    M->+0x43A8 = 1;
    if (M->+0x4C8 == 0) return;                     // 人脸链表计数
    face_t *f = sub_73C0DA(M); if (f) f->+0x525 = 1;
    if (sub_72379E(M) != 1) return;
    if (M->+0x3A03 != 0) {                          // 模式字节
        if ((u8)(f->+0x25 - 1) <= 1) { M->+0x43A8 = 1; log("Tracking for a face"); }
        else                          { M->+0x43A8 = 0; log("Tracking for not faces"); }
        return;
    }
    // 取 7 个字段打包到栈：[M+0x54]/[M+0x55] 拼 u16、[M+8]/[M+0xC]、[M]/[M+4]、[M+0x24C]、[M+0x64]、[M+0x50]
    face_t *cur = sub_73C0DA(M);
    if (!cur) { log("[DefocusFace]get ZpdDensityInfo fail"); return; }  // 0x27CF1E
    u32 sel = vtbl[c+8][+0xC](cur, M->+0x50);
    if (!sel) { log("[DefocusFace]get ZpdDensityInfo fail"); return; }  // 0x27CEA8→0x27CF1E
    u32 idx;
    if (vtbl[c+8][+0x10](sel, &idx) != 1) return;   // 0x27CEBE
    if (!vtbl[c+4][+0xC](idx)) { log("Mario Detect Not available"); return; }  // 0x27CED0→0x27CF42
    if (vtbl[c+4][+0x10](idx) == 1) {               // 电影锁定
        log("[DefocusFace]isMovieLockOn");
        if (select_movie_lockon_top(c, cur, idx, &pack)) { commit_top(c); return; }
        log("[DefocusFace]Fail to select priority Face in Movie lock-on");
    } else if (M->+0x275 != 0) {                    // 电影 AF 辅助
        log("[DefocusFace]isMovieAfAssist");
        if (select_af_assist_top(c, cur, idx, &pack)) { commit_top(c); return; }
        log("[DefocusFace]Fail to select priority Face in Movie Af Assist");
        M->+0x43A8 = 0;
    } else {
        log("[DefocusFace]NotMovieLockon not movie af assist");
        M->+0x43A8 = 1;
    }
}
```

---

## P6. 电影锁定 / 优先人脸 ◆

```c
// 0x27D074 select_movie_lockon_top
bool select_movie_lockon_top(Ctx *c, face_t *cur, u32 idx, Pack *pack) {
    if (cur && M->+0x3B4C != 0 && (u8)(cur->+0x25 - 1) <= 1) {   // 当前 top 已是 1/2 态
        log("[DefocusFace]current top is tracking Face id:%d", cur->+4);
        c->+0x10 = cur->+4; c->+0xC = 1; return true;            // 保持，不重选
    }
    face_t *pre = get_pre_top_face(c);                            // 0x27D4D4
    if (!(pre && pre->+0x4D3 != 0)) {                             // 无前 top / 标志为 0
        if (vtbl[c+4][+0x1C](&tmp, pack) == 1)
            return select_af_select_valid(c, ...);                // 0x27D54C（min reliable）
        return false;
    }
    if (M->+0x26C == 0 && pre->+0x4A4 == 0) { /* 同样回退到 0x27D0D2 */ }
    s32 min_df = 0;
    if (M->+0x264 == 0) {
        if (vtbl[c+4][+0x20](&min_df, pack) != 1) return false;
    }
    log("[DefocusFace]PreFaceIsInLockOnRange id:%d min_df:%d", pre->+4, min_df);
    c->+0x10 = pre->+4; c->+0xC = 1; return true;
}

// 0x27D4D4 get_pre_top_face：遍历 M->+0x4C0 链表
face_t *get_pre_top_face(Ctx *c) {
    for (node = (Node*)M->+0x4C0; node != (Node*)(M+0x4C0); node = node->next) {
        face_t *f = node->face;                       // node+8
        if (f->+0x4A2 && sub_74153E(f->+0x24)) {
            log("[DefocusFace]PreTopFaceID:%d", f->+4);
            return f;
        }
    }
    return NULL;
}
```

```c
// 0x27D3A0 select_af_assist_top（"Af Assit Running"）
bool select_af_assist_top(Ctx *c, ...) {
    Stat s[8]; zero(s);                               // 8 × 0x3C
    u32 n = 0;
    sub_716F46(c, s, &n, 0, 0);                       // 抓 8 槽统计
    if (n == 0) { log("...No DfSelectTargetFace In Af Assit Running"); return false; }
    vtbl[c+4][+0x24](s, 8, ...);                      // 填统计
    return pick_min_average_df(c, s);                 // 0x27D748
}

// 0x27D54C select_af_select_valid（"Af Select Valid"）
bool select_af_select_valid(Ctx *c, ...) {
    Stat s[8]; zero(s);
    u32 n = 0;
    sub_716F46(c, s, &n, 1, arg5);
    if (n == 0) { log("...No DfSelectTargetFace In Af Select Valid"); return false; }
    vtbl[c+4][+0x24](s, n, ...);
    return pick_min_reliable_df(c, s);                // 0x27D668
}
```

---

## P7. 两套“最小 defocus”判据 ◆

```c
// 0x27D668  Min reliable DF
bool pick_min_reliable_df(Ctx *c, Stat s[8]) {
    u32 th_hi = sub_7383AA();        // 阈值 1
    u32 th_lo = sub_73839C();        // 阈值 2
    u32 best = 0; s32 best_df = 0; bool found = false;
    for (i = 0; i < 8; i++) {                        // 0x1E0 / 0x3C = 8
        Stat *e = &s[i];
        if (e->+0x28 < th_hi) {                     // num_reliable 低于阈值
            ok = (e->+0x14 != 0);
        } else {
            if (e->+0x00 == 0 || e->+0x28 == 0) continue;
            ok = ((e->+0x30 << 8) >= th_lo * e->+0x28);   // 比例门
        }
        if (!ok) continue;
        if (!found || (u32)e->+0x18 < best_df) { best = e->+0x04; best_df = e->+0x18; found = true; }
    }
    if (!found) return false;
    log("[DefocusFace]Min reliable DF FaceID:%d min_df:%d", best, best_df);
    c->+0x10 = best; c->+0xC = 1; return true;
}

// 0x27D748  Min Average DF
bool pick_min_average_df(Ctx *c, Stat s[8]) {
    u32 k = sub_738356();
    u32 best = 0; u32 best_avg = 0; bool found = false;
    for (i = 0; i < 8; i++) {
        Stat *e = &s[i];
        if (e->+0x00 == 0 || e->+0x24 == 0) continue;          // num_no_err
        if ((e->+0x2C << 8) < e->+0x24 * k) continue;          // num_lockon 比例门
        u32 avg = e->+0x2C ? (e->+0x38 / e->+0x2C) : 0xFFFFFFFF;  // sum_df / num_lockon
        if (!found || avg < best_avg) { best = e->+0x04; best_avg = avg; found = true; }
    }
    if (!found) return false;
    log("[DefocusFace]Min Average DF FaceID:%d min_ave_df:%d", best, best_avg);
    c->+0x10 = best; c->+0xC = 1; return true;
}
```

---

## P8. 提交 top：curr_top / select_top 对齐 ◆

```c
// 0x27D1F0
void commit_top(Ctx *c) {
    if (c->+0xC == 0) return;
    face_t *cur = sub_73C0DA(M); if (!cur) return;
    u32 sel = c->+0x10;                    // 新选中 faceID
    if (cur->+4 == sel) { log("[DefocusFace]curr_top = select_top FaceID:%d", sel); return; }
    // 在 M->+0x4C0 链表里找 faceID==sel 且 sub_74153E(face->+0x24) 的节点
    log("[DefocusFace]curr_top:%d select_top:%d", cur->+4, sel);
    if (M->+0x4C8 >= 8) {
        // 从队尾/候选节点摘除；priority[i] = M->+0x2F58[(face - (M+0x4D8))/0x550] 清 0
        remove_node(M->+0x4C4);
    }
    // 摘除当前 top 节点，count--，重建链表
    unlink(node_of(cur)); M->+0x4C8--; remove(M->+0x4CC, node);
}
```

---

## P9. AF 区重叠/扩展 ◆

```c
// 0x2844BC ExpandJudgeAfareaOverlapArea
void expand_judge(RectU16 *a, int angle, ExpDesc *d, RectU16 *b) {
    // d->+0x1BE = w2, d->+0x1C0 = h2（u16）
    u32 m0 = (d->+0x1C0 * a->+0xA) >> 4;
    u32 m1 = (d->+0x1BE * a->+0x8) >> 4;
    RectU16 e;
    switch (angle) {
    case 0: e.x0 = a->+4 - m0; e.y0 = a->+6;      e.x1 = a->+8 + 2*m0; e.y1 = a->+0xA + m1; break;
    case 1: e.x0 = a->+4;      e.y0 = a->+6 - m0; e.x1 = a->+8 + m1; e.y1 = a->+0xA + 2*m0; break;
    case 2: e.x0 = a->+4 - m1; e.y0 = a->+6 - m0; e.x1 = a->+8 + m1; e.y1 = a->+0xA + 2*m0; break;
    default:
        log("ExpandJudgeAfareaOverlapArea angle:%d", angle);   // 0x284554
        return;
    }
    judge_overlap(&e, d->+0x18, d->+0x1A, a);       // 0x736C2C
}
```

```c
// 0x2854DC BeforeExpandLockon / AfterExpandLockon defocus_th
void calc_lockon_th(Ctx *sb, Desc *d, RectU16 *r, int mode, Counters *out) {
    s32 th = d->+0x20 - d->+0x18;                       // 基准带宽
    if (mode == 1) th = th * (u8)sb->+0x11 >> 8;        // 0x2854F6
    log("BeforeExpandLockon defocus_th %d", th);
    th = (th * sub_72654E(sb, d->+8)) >> 4;             // 0x285520
    log("AfterExpandLockon defocus_th:%d", th);
    s32 hi = d->+0x18 + th, lo = d->+0x18 - th;         // 上下门限
    // r 的 4 个 u16 先 ×2：sb=2*(x+w?), fp=2*y, sl=2*(y+h)
    for (i = 0; i < 0xDB4/4; i++) {                     // 877 个源区
        s16 *e = (s16*)(d->+0x2C) + i*2;
        if (e[0] < 0 || e[1] < 0) continue;
        if (!(u16(e[0]) <= sb && u16(e[0]) >= lr && u16(e[1]) >= fp && u16(e[1]) <= sl)) continue;
        out->+0x18++;
        u32 t = *(u32*)(d->+0x14 + i*8);
        if (t & 0x8000) continue;
        out->+0x04++;
        if ((t & 0x90DF) == 0x10) { out->+0x00++; if (lo <= df <= hi) out->+0x08++; }
        if ((t & 0x90CF) == 0) {
            s32 df = *(s32*)(d->+0x14 + i*8 + 4);
            if (df > hi) { out->+0x10++; out->+0x0C++; }
            if (df < lo)  out->+0x0C++;
        }
    }
}
```

---

## P10. DefocusKeypoint（眼/关键点）◆/◇

```c
// 0x2A09C0  file: process/post/priority_defocus_keypoint_selector.cpp
bool df_keypoint(Ctx *c, KeyDesc *k, Pack *pack) {
    // 三个接口：c+4、c+0xC、c+0x10
    if (k->+0x1C == 0) { log("[DefocusKeypoint]get getLcZpdResultInfo fail"); return false; }
    Obj *o = sub_74AFDC(...);
    if (vtbl[o][+0xF4](o) != 1) return false;
    if (vtbl[o][+0xF8](o) != 1) return false;
    // 取 o 的 +0x1C/+0x20（→u16）、+0x24、+0xEC、+0x14，打包
    if (vtbl[c+0x10][+0xC](...) == 0) { log("Mario Detect Not available"); return false; }
    if (vtbl[c+0x10][+0x10](...) != 1) return false;
    log("[DefocusKeypoint]isMovieAfAssist");
    return kp_select(c, ...);            // 0x2A0C68
}

// 0x2A0C68
bool kp_select(Ctx *c, u32 mode, ..., KeyDesc *k, ...) {
    if (mode == 0) {
        // 直接调接口 [c+0xC][+0x1C]，再走 0x2A1360 精选
        if (vtbl[c+0xC][+0x1C](&tmp, ...) != 1) return false;
        return kp_select_final(c, k, ..., &tmp);      // 0x2A1360
    }
    Stat s; zero(s);                                   // 0x3C
    sub_2A0F74(c, mode, ..., k, &s);                   // 取 keypoint 统计
    RectU16 r = { k->+0x70, k->+0x72, k->+0x74, k->+0x76 };
    sub_74E768(&s, &r, ...);
    r.x0>>=1; r.y0>>=1; r.x1>>=1; r.y1>>=1;            // 0x2A0D18：坐标减半
    log("[DefocusKeypoint]PreFaceIsInLockOnRange num:%d in-range:%s", num, in_range ? "true" : "false");
    if (in_range) return true;                         // 命中即返回
    if (num == 0) { /* 无候选 → 仍走接口路径 */ }
    if (vtbl[c+0xC][+0x1C](&tmp, ...) != 1) return false;
    return kp_select_final(c, k, ..., &tmp);           // 0x2A1360
}
```

> `0x2A1360` 未逐指令展开（○）：它是 keypoint 精选，输入 `(this, k, sl, sb, num, &stat)`，返回 0/1，选中结果经接口写回。
