/* align.c — Stage 1 (终极定点 NEON 版): int16_t 灰度 + ARM64 NEON int16x8_t (8 像素/拍)
 *
 * 相比 float 版的两大物理级优化（10/14-bit RAW 在 int16 范围内零精度损失）：
 *   1. 灰度金字塔从 float(4B/px) 降为 int16_t(2B/px)：内存带宽与峰值 RAM 直接减半！
 *   2. tile_cost L1 使用 vabdq_s16 + vpaddlq_u16 (8 像素/指令)，L2 使用 vmull_s16 / vmlal_s16
 *      (int16 -> int32 精确无溢出累加)，ARM64 A53/M1 向量吞吐直接翻倍！
 */
#include "hdrplus.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <pthread.h>

#if defined(__aarch64__) || defined(__ARM_NEON)
#include <arm_neon.h>
#define ALIGN_USE_NEON 1
#else
#define ALIGN_USE_NEON 0
#endif

typedef struct {
    int w, h;
    int16_t *data;
} gray16_t;

static void bayer_to_gray16(const uint16_t *bayer, int bw, int bh, int bl, float ev_scale, gray16_t *out) {
    int gw = bw / 2, gh = bh / 2;
    out->w = gw;
    out->h = gh;
    out->data = (int16_t *)malloc((size_t)gw * gh * sizeof(int16_t));
    int do_scale = (fabsf(ev_scale - 1.0f) > 1e-3f);
    for (int y = 0; y < gh; y++) {
        const uint16_t *r0 = bayer + (size_t)(y * 2) * bw;
        const uint16_t *r1 = r0 + bw;
        int16_t *dst = out->data + (size_t)y * gw;
        int x = 0;
#if ALIGN_USE_NEON
        if (!do_scale) {
            int16x8_t vbl = vdupq_n_s16((int16_t)bl);
            for (; x + 8 <= gw; x += 8) {
                uint16x8x2_t p0 = vld2q_u16(r0 + x * 2);
                uint16x8x2_t p1 = vld2q_u16(r1 + x * 2);
                /* (a+b+c+d+2)>>2，使用 vhaddq_u16 两级无溢出平均！ */
                uint16x8_t avg0 = vrhaddq_u16(p0.val[0], p0.val[1]);
                uint16x8_t avg1 = vrhaddq_u16(p1.val[0], p1.val[1]);
                uint16x8_t avg  = vrhaddq_u16(avg0, avg1);
                int16x8_t res = vsubq_s16(vreinterpretq_s16_u16(avg), vbl);
                vst1q_s16(dst + x, res);
            }
        }
#endif
        for (; x < gw; x++) {
            int s = (int)r0[x * 2] + (int)r0[x * 2 + 1] + (int)r1[x * 2] + (int)r1[x * 2 + 1];
            int v = ((s + 2) >> 2) - bl;
            if (do_scale) {
                float fv = (float)v * ev_scale;
                if (fv > 32767.0f) fv = 32767.0f;
                if (fv < -32768.0f) fv = -32768.0f;
                v = (int)fv;
            }
            dst[x] = (int16_t)v;
        }
    }
}

static void downsample_gray16(const gray16_t *src, int factor, gray16_t *dst) {
    int dw = src->w / factor;
    int dh = src->h / factor;
    if (dw < 8) dw = 8;
    if (dh < 8) dh = 8;
    dst->w = dw;
    dst->h = dh;
    dst->data = (int16_t *)malloc((size_t)dw * dh * sizeof(int16_t));
    int shift = (factor == 2) ? 2 : 4;
    int half  = 1 << (shift - 1);
    for (int y = 0; y < dh; y++) {
        for (int x = 0; x < dw; x++) {
            int s = 0;
            for (int dy = 0; dy < factor; dy++) {
                int sy = y * factor + dy;
                if (sy >= src->h) sy = src->h - 1;
                const int16_t *row = src->data + (size_t)sy * src->w;
                for (int dx = 0; dx < factor; dx++) {
                    int sx = x * factor + dx;
                    if (sx >= src->w) sx = src->w - 1;
                    s += row[sx];
                }
            }
            dst->data[(size_t)y * dw + x] = (int16_t)((s + half) >> shift);
        }
    }
}

/* 终极 int16x8_t NEON tile L1/L2 代价（8 像素/拍，精确 int32/int64 累加无溢出） */
static inline float tile_cost16(const gray16_t *ref, const gray16_t *alt,
                                int rx, int ry, int ax, int ay, int ts, int use_l2) {
    if (ax >= 0 && ay >= 0 && ax + ts <= alt->w && ay + ts <= alt->h &&
        rx >= 0 && ry >= 0 && rx + ts <= ref->w && ry + ts <= ref->h) {
#if ALIGN_USE_NEON
        if (!use_l2) {
            uint32x4_t acc = vdupq_n_u32(0);
            for (int j = 0; j < ts; j++) {
                const int16_t *restrict pr = ref->data + (size_t)(ry + j) * ref->w + rx;
                const int16_t *restrict pa = alt->data + (size_t)(ay + j) * alt->w + ax;
                for (int i = 0; i < ts; i += 8) {
                    uint16x8_t diff = vreinterpretq_u16_s16(vabdq_s16(vld1q_s16(pr + i), vld1q_s16(pa + i)));
                    acc = vpadalq_u16(acc, diff);
                }
            }
            return (float)vaddvq_u32(acc);
        } else {
            int64_t total = 0;
            for (int j = 0; j < ts; j++) {
                const int16_t *restrict pr = ref->data + (size_t)(ry + j) * ref->w + rx;
                const int16_t *restrict pa = alt->data + (size_t)(ay + j) * alt->w + ax;
                int32x4_t acc0 = vdupq_n_s32(0);
                int32x4_t acc1 = vdupq_n_s32(0);
                for (int i = 0; i < ts; i += 8) {
                    int16x8_t d = vsubq_s16(vld1q_s16(pr + i), vld1q_s16(pa + i));
                    acc0 = vmlal_s16(acc0, vget_low_s16(d), vget_low_s16(d));
                    acc1 = vmlal_high_s16(acc1, d, d);
                }
                int64x2_t sum64 = vpaddlq_s32(acc0);
                sum64 = vpadalq_s32(sum64, acc1);
                total += vaddvq_s64(sum64);
            }
            return (float)total;
        }
#else
        int64_t sum = 0;
        for (int j = 0; j < ts; j++) {
            const int16_t *restrict pr = ref->data + (size_t)(ry + j) * ref->w + rx;
            const int16_t *restrict pa = alt->data + (size_t)(ay + j) * alt->w + ax;
            for (int i = 0; i < ts; i++) {
                int d = (int)pr[i] - (int)pa[i];
                sum += use_l2 ? ((int64_t)d * d) : (d >= 0 ? d : -d);
            }
        }
        return (float)sum;
#endif
    }

    int64_t sum = 0;
    for (int j = 0; j < ts; j++) {
        int ryy = ry + j; if (ryy < 0) ryy = 0; if (ryy >= ref->h) ryy = ref->h - 1;
        int ayy = ay + j; if (ayy < 0) ayy = 0; if (ayy >= alt->h) ayy = alt->h - 1;
        const int16_t *pr = ref->data + (size_t)ryy * ref->w;
        const int16_t *pa = alt->data + (size_t)ayy * alt->w;
        for (int i = 0; i < ts; i++) {
            int rxx = rx + i; if (rxx < 0) rxx = 0; if (rxx >= ref->w) rxx = ref->w - 1;
            int axx = ax + i; if (axx < 0) axx = 0; if (axx >= alt->w) axx = alt->w - 1;
            int d = (int)pr[rxx] - (int)pa[axx];
            sum += use_l2 ? ((int64_t)d * d) : (d >= 0 ? d : -d);
        }
    }
    return (float)sum;
}

static void subpixel_quad(const float c[9], float *sub_dx, float *sub_dy) {
    float f00 = c[0], f10 = c[1], f20 = c[2];
    float f01 = c[3], f11 = c[4], f21 = c[5];
    float f02 = c[6], f12 = c[7], f22 = c[8];
    float A11 = (f00 + f20 + f01 + f21 + f02 + f22 - 2.0f * (f10 + f11 + f12)) / 3.0f;
    float A22 = (f00 + f10 + f20 + f02 + f12 + f22 - 2.0f * (f01 + f11 + f21)) / 3.0f;
    float A12 = (f00 - f20 - f02 + f22) * 0.25f;
    float b1  = (f20 + f21 + f22 - f00 - f01 - f02) / 6.0f;
    float b2  = (f02 + f12 + f22 - f00 - f10 - f20) / 6.0f;
    float det = A11 * A22 - A12 * A12;
    if (A11 > 1e-6f && A22 > 1e-6f && det > 1e-6f) {
        float dx = -(A22 * b1 - A12 * b2) / det;
        float dy = -(-A12 * b1 + A11 * b2) / det;
        if (dx > -1.0f && dx < 1.0f && dy > -1.0f && dy < 1.0f) {
            *sub_dx = dx; *sub_dy = dy; return;
        }
    }
    *sub_dx = 0.0f; *sub_dy = 0.0f;
}

typedef struct {
    const uint16_t *const *frames;
    const gray16_t *ref_pyr;
    const hdrplus_params_t *p;
    align_field_t *out;
    int bl;
    int tid, nthreads;
} align_job_t;

static void *align_worker(void *arg) {
    align_job_t *job = (align_job_t *)arg;
    const hdrplus_params_t *p = job->p;
    const int factors[4]    = {1, 2, 4, 4};
    const int tile_sizes[4] = {16, 16, 16, 8};
    const int search_r[4]   = {1, 4, 4, 4};
    const int use_l2[4]     = {0, 1, 1, 1};
    const int do_subpix[4]  = {1, 1, 1, 1};
    int ntx0 = job->out->ntx, nty0 = job->out->nty;

    for (int fi = job->tid; fi < p->num_frames; fi += job->nthreads) {
        if (fi == p->ref_idx) continue;

        float ev_scale = 1.0f;
        if (fi < 64 && p->ref_idx < 64) {
            float dev = p->frame_ev[p->ref_idx] - p->frame_ev[fi];
            if (fabsf(dev) > 1e-3f) ev_scale = powf(2.0f, dev);
        }
        gray16_t alt_pyr[4];
        bayer_to_gray16(job->frames[fi], p->width, p->height, job->bl, ev_scale, &alt_pyr[0]);
        for (int l = 1; l < 4; l++) {
            downsample_gray16(&alt_pyr[l - 1], factors[l], &alt_pyr[l]);
        }

        float *prev_dx = NULL, *prev_dy = NULL;
        int prev_ntx = 0, prev_nty = 0;

        for (int l = 3; l >= 0; l--) {
            int ts = tile_sizes[l];
            int step = ts / 2;
            int ntx = (job->ref_pyr[l].w - ts) / step + 1;
            int nty = (job->ref_pyr[l].h - ts) / step + 1;
            if (ntx < 1) ntx = 1;
            if (nty < 1) nty = 1;

            float *cur_dx = (float *)calloc((size_t)ntx * nty, sizeof(float));
            float *cur_dy = (float *)calloc((size_t)ntx * nty, sizeof(float));
            int sr = search_r[l];
            int up_factor = (l < 3) ? factors[l + 1] : 1;

            for (int ty = 0; ty < nty; ty++) {
                int ry = ty * step;
                for (int tx = 0; tx < ntx; tx++) {
                    int rx = tx * step;
                    int init_dx = 0, init_dy = 0;
                    if (prev_dx) {
                        int cx_px = (rx + ts / 2) / up_factor;
                        int cy_px = (ry + ts / 2) / up_factor;
                        int p_step = tile_sizes[l + 1] / 2;
                        int ptx = (cx_px - tile_sizes[l + 1] / 2 + p_step / 2) / p_step;
                        int pty = (cy_px - tile_sizes[l + 1] / 2 + p_step / 2) / p_step;
                        if (ptx < 0) ptx = 0; if (ptx >= prev_ntx) ptx = prev_ntx - 1;
                        if (pty < 0) pty = 0; if (pty >= prev_nty) pty = prev_nty - 1;

                        int cand_x[3] = { ptx, (ptx > 0 ? ptx - 1 : ptx), ptx };
                        int cand_y[3] = { pty, pty, (pty > 0 ? pty - 1 : pty) };
                        float best_init_cost = 1e30f;
                        for (int c = 0; c < 3; c++) {
                            int idx = cand_y[c] * prev_ntx + cand_x[c];
                            int cdx = (int)lroundf(prev_dx[idx] * up_factor);
                            int cdy = (int)lroundf(prev_dy[idx] * up_factor);
                            float cc = tile_cost16(&job->ref_pyr[l], &alt_pyr[l], rx, ry, rx + cdx, ry + cdy, ts, use_l2[l]);
                            if (cc < best_init_cost) {
                                best_init_cost = cc;
                                init_dx = cdx;
                                init_dy = cdy;
                            }
                        }
                    }

                    int best_dx = init_dx, best_dy = init_dy;
                    float best_c = 1e30f;
                    int grid_w = 2 * sr + 1;
                    float grid[81];

                    for (int oy = -sr; oy <= sr; oy++) {
                        for (int ox = -sr; ox <= sr; ox++) {
                            int dx = init_dx + ox;
                            int dy = init_dy + oy;
                            float c = tile_cost16(&job->ref_pyr[l], &alt_pyr[l], rx, ry, rx + dx, ry + dy, ts, use_l2[l]);
                            grid[(oy + sr) * grid_w + (ox + sr)] = c;
                            if (c < best_c) {
                                best_c = c;
                                best_dx = dx;
                                best_dy = dy;
                            }
                        }
                    }

                    float fdx = (float)best_dx, fdy = (float)best_dy;
                    if (do_subpix[l]) {
                        int box = best_dx - init_dx, boy = best_dy - init_dy;
                        if (box > -sr && box < sr && boy > -sr && boy < sr) {
                            float patch3x3[9];
                            for (int j = -1; j <= 1; j++)
                                for (int i = -1; i <= 1; i++)
                                    patch3x3[(j + 1) * 3 + (i + 1)] = grid[(boy + j + sr) * grid_w + (box + i + sr)];
                            float sdx = 0.0f, sdy = 0.0f;
                            subpixel_quad(patch3x3, &sdx, &sdy);
                            fdx += sdx; fdy += sdy;
                        }
                    }
                    cur_dx[ty * ntx + tx] = fdx;
                    cur_dy[ty * ntx + tx] = fdy;
                }
            }

            free(prev_dx); free(prev_dy);
            prev_dx = cur_dx; prev_dy = cur_dy;
            prev_ntx = ntx; prev_nty = nty;
        }

        size_t base = (size_t)fi * nty0 * ntx0;
        double sum_dx = 0, sum_dy = 0;
        for (int i = 0; i < nty0 * ntx0; i++) {
            job->out->dx[base + i] = (int16_t)lroundf(prev_dx[i]);
            job->out->dy[base + i] = (int16_t)lroundf(prev_dy[i]);
            job->out->sub_dx[base + i] = 2.0f * prev_dx[i];
            job->out->sub_dy[base + i] = 2.0f * prev_dy[i];
            sum_dx += job->out->dx[base + i];
            sum_dy += job->out->dy[base + i];
        }
        printf("  [align] frame %02d -> mean Bayer shift = (%.1f, %.1f) px (%dx%d tiles)\n",
               fi, 2.0 * sum_dx / (nty0 * ntx0), 2.0 * sum_dy / (nty0 * ntx0), ntx0, nty0);

        free(prev_dx); free(prev_dy);
        for (int l = 0; l < 4; l++) free(alt_pyr[l].data);
    }
    return NULL;
}

int hdrplus_align(const uint16_t *const *frames,
                  const hdrplus_params_t *p,
                  align_field_t *out) {
    const int factors[4] = {1, 2, 4, 4};
    int bl = (int)lroundf(0.25f * (p->black_level[0] + p->black_level[1] + p->black_level[2] + p->black_level[3]));
    int gw0 = p->width / 2, gh0 = p->height / 2;

    int ts0 = 16, step0 = 8;
    int ntx0 = (gw0 - ts0) / step0 + 1;
    int nty0 = (gh0 - ts0) / step0 + 1;
    if (ntx0 < 1) ntx0 = 1;
    if (nty0 < 1) nty0 = 1;

    out->ntx = ntx0; out->nty = nty0;
    out->tile_step = step0; out->tile_size = ts0;
    size_t total_tiles = (size_t)p->num_frames * nty0 * ntx0;
    out->dx = (int16_t *)calloc(total_tiles, sizeof(int16_t));
    out->dy = (int16_t *)calloc(total_tiles, sizeof(int16_t));
    out->sub_dx = (float *)calloc(total_tiles, sizeof(float));
    out->sub_dy = (float *)calloc(total_tiles, sizeof(float));
    if (!out->dx || !out->dy || !out->sub_dx || !out->sub_dy) return -1;

    gray16_t ref_pyr[4];
    bayer_to_gray16(frames[p->ref_idx], p->width, p->height, bl, 1.0f, &ref_pyr[0]);
    for (int l = 1; l < 4; l++) downsample_gray16(&ref_pyr[l - 1], factors[l], &ref_pyr[l]);

    int nt = p->num_threads;
    if (nt < 1) nt = 1;
    if (nt > 8) nt = 8;
    if (nt > p->num_frames) nt = p->num_frames;

    if (nt == 1) {
        align_job_t job = { frames, ref_pyr, p, out, bl, 0, 1 };
        align_worker(&job);
    } else {
        pthread_t th[8];
        align_job_t jobs[8];
        for (int t = 0; t < nt; t++) {
            jobs[t] = (align_job_t){ frames, ref_pyr, p, out, bl, t, nt };
            pthread_create(&th[t], NULL, align_worker, &jobs[t]);
        }
        for (int t = 0; t < nt; t++) pthread_join(th[t], NULL);
    }

    for (int l = 0; l < 4; l++) free(ref_pyr[l].data);
    return 0;
}

void hdrplus_align_free(align_field_t *f) {
    if (!f) return;
    free(f->dx); free(f->dy);
    free(f->sub_dx); free(f->sub_dy);
    f->dx = NULL; f->dy = NULL;
    f->sub_dx = NULL; f->sub_dy = NULL;
}

/* Lucky Imaging: 在中心 60% ROI 上按 2x2 Bayer 块计算归一化拉普拉斯锐度，自动挑选最清晰参考帧 */
int hdrplus_select_ref_frame(const uint16_t *const *frames,
                             const hdrplus_params_t *p) {
    if (!frames || !p || p->num_frames <= 1) return 0;

    int has_base_ev = 0;
    for (int fi = 0; fi < p->num_frames && fi < 64; fi++) {
        if (fabsf(p->frame_ev[fi]) < 0.01f) { has_base_ev = 1; break; }
    }

    int w = p->width, h = p->height;
    int x0 = ((w / 5) & ~1); if (x0 < 4) x0 = 4;
    int x1 = ((w * 4 / 5) & ~1); if (x1 > w - 4) x1 = w - 4;
    int y0 = ((h / 5) & ~1); if (y0 < 4) y0 = 4;
    int y1 = ((h * 4 / 5) & ~1); if (y1 > h - 4) y1 = h - 4;
    int step = (w >= 3000) ? 8 : 4;
    int bl = (int)lroundf(0.25f * (p->black_level[0] + p->black_level[1] + p->black_level[2] + p->black_level[3]));
    int sat_thr = (int)(p->white_level * 0.95f);

    int best_idx = 0;
    double best_score = -1.0;
    int candidates = 0;

    for (int fi = 0; fi < p->num_frames; fi++) {
        if (has_base_ev && fi < 64 && fabsf(p->frame_ev[fi]) >= 0.01f) continue;
        candidates++;
        const uint16_t *img = frames[fi];
        double lap_sum = 0.0;
        double mean_sum = 0.0;
        long cnt = 0;

        for (int y = y0; y < y1; y += step) {
            const uint16_t *ru  = img + (size_t)(y - 2) * w;
            const uint16_t *ru1 = img + (size_t)(y - 1) * w;
            const uint16_t *rc  = img + (size_t)y * w;
            const uint16_t *rc1 = img + (size_t)(y + 1) * w;
            const uint16_t *rd  = img + (size_t)(y + 2) * w;
            const uint16_t *rd1 = img + (size_t)(y + 3) * w;
            for (int x = x0; x < x1; x += step) {
                int p00 = rc[x], p01 = rc[x + 1], p10 = rc1[x], p11 = rc1[x + 1];
                if (p00 >= sat_thr || p01 >= sat_thr || p10 >= sat_thr || p11 >= sat_thr) continue;
                int c = (p00 + p01 + p10 + p11) - 4 * bl;
                if (c < 0) c = 0;
                int l = (rc[x - 2] + rc[x - 1] + rc1[x - 2] + rc1[x - 1]) - 4 * bl;
                int r = (rc[x + 2] + rc[x + 3] + rc1[x + 2] + rc1[x + 3]) - 4 * bl;
                int u = (ru[x] + ru[x + 1] + ru1[x] + ru1[x + 1]) - 4 * bl;
                int d = (rd[x] + rd[x + 1] + rd1[x] + rd1[x + 1]) - 4 * bl;
                int lx = 2 * c - l - r; if (lx < 0) lx = -lx;
                int ly = 2 * c - u - d; if (ly < 0) ly = -ly;
                lap_sum += (double)(lx + ly);
                mean_sum += (double)c;
                cnt++;
            }
        }
        double score = (cnt > 0) ? (lap_sum / (mean_sum + (double)cnt * 64.0)) : 0.0;
        if (score > best_score) {
            best_score = score;
            best_idx = fi;
        }
    }
    printf("  [lucky] auto-selected sharpest ref=%d (score=%.4f, candidates=%d)\n",
           best_idx, best_score, candidates);
    return best_idx;
}
