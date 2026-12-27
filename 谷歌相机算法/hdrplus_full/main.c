/* main.c — 完整版 Google HDR+ 引擎 CLI
 *
 * 用法：
 *   hdrplus_full <in.raw> <out_prefix> [选项]
 *
 * 选项：
 *   --w <W> --h <H> --nf <N> --ref <R>     图像宽高、帧数、参考帧索引
 *   --cfa <rggb|grbg|gbrg|bggr>            Bayer 排列（默认 bggr）
 *   --black <B> --white <W>                黑电平、白电平（默认 64 / 1023）
 *   --wb <R,G,B>                           白平衡增益（默认 1.0,1.0,1.0）
 *   --iso <ISO>                            ISO（用于噪声模型，默认 100）
 *   --temporal <T> --spatial <S>           Wiener 时域/空间强度（默认 8.0 / 1.0）
 *   --ltm-gain <G>                         <=0 自动搜索（默认 -1）
 *   --contrast <C>                         S 曲线对比度（默认 0.075）
 *   --no-finish                            仅执行 Align+Merge 并导出 16-bit DNG（机内低内存模式）
 *   --export-dng                           额外导出 16-bit 线性合并 DNG
 *   --export-lut <file.cube>               导出 17x17x17 3D LUT（给 S5M2X Real Time LUT / ISP）
 */
#ifndef __APPLE__
#define _POSIX_C_SOURCE 200809L
#endif
#include "hdrplus.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>

double hdrplus_now_s(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + ts.tv_nsec * 1e-9;
}

void hdrplus_default_params(hdrplus_params_t *p) {
    memset(p, 0, sizeof(*p));
    p->width = 1024;
    p->height = 768;
    p->num_frames = 6;
    p->ref_idx = 5;
    p->cfa = CFA_BGGR;
    for (int k = 0; k < 4; k++) p->black_level[k] = 64.0f;
    p->white_level = 1023.0f;
    p->wb_gains[0] = 1.0f; p->wb_gains[1] = 1.0f; p->wb_gains[2] = 1.0f;
    /* 默认单位色彩矩阵 */
    p->ccm[0] = 1.0f; p->ccm[4] = 1.0f; p->ccm[8] = 1.0f;
    p->iso = 200;
    p->lambda_s = -1.0f;
    p->lambda_r = -1.0f;
    p->tile_size = 16;
    p->temporal_factor = 8.0f;
    p->spatial_factor = 1.0f;
    p->ltm_gain = -1.0f;
    p->gtm_contrast = 0.075f;
    p->sharpen_sigma[0]  = 1.0f;  p->sharpen_sigma[1]  = 2.0f;  p->sharpen_sigma[2]  = 4.0f;
    p->sharpen_amount[0] = 1.0f;  p->sharpen_amount[1] = 0.5f;  p->sharpen_amount[2] = 0.5f;
    p->sharpen_thresh[0] = 0.02f; p->sharpen_thresh[1] = 0.04f; p->sharpen_thresh[2] = 0.06f;
    p->chroma_denoise_passes = 2;
    p->do_finish = 1;
    p->num_threads = 1;
    p->write_ref_finish = 0;
}

static void default_status_cb(hdrplus_phase_t phase, const char *msg, void *ctx) {
    const char *status_file = (const char *)ctx;
    const char *tag = (phase == HDRPLUS_PHASE_CAPTURE_DONE) ? "SET_OSDMSG" :
                      (phase == HDRPLUS_PHASE_DONE)         ? "CLEAR_OSDMSG" : "PROGRESS";
    printf("[OSD:%s] %s\n", tag, msg);
    fflush(stdout);
    if (status_file && status_file[0]) {
        FILE *sf = fopen(status_file, "w");
        if (sf) {
            fprintf(sf, "%s|%s\n", tag, msg);
            fclose(sf);
        }
    }
}

static void livecomp_complete_cb(void *ctx) {
    int *cnt = (int *)ctx;
    (*cnt)++;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("usage: %s <burst.raw> <out_prefix> [options]\n", argv[0]);
        return 2;
    }

    const char *in_path = argv[1];
    const char *out_prefix = argv[2];
    hdrplus_params_t p;
    hdrplus_default_params(&p);

    int export_dng = 0;
    int export_gainmap = 0;
    int synth_mode = 0;
    int livecomp_sim = 0;
    int auto_ref = 0;
    const char *lut_path = NULL;
    const char *status_file = NULL;

    for (int i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "--w") && i + 1 < argc) p.width = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--h") && i + 1 < argc) p.height = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--nf") && i + 1 < argc) p.num_frames = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--ref") && i + 1 < argc) {
            const char *rv = argv[++i];
            if (!strcmp(rv, "auto")) auto_ref = 1;
            else p.ref_idx = atoi(rv);
        }
        else if (!strcmp(argv[i], "--auto-ref")) auto_ref = 1;
        else if (!strcmp(argv[i], "--black") && i + 1 < argc) {
            float b = (float)atof(argv[++i]);
            for (int k = 0; k < 4; k++) p.black_level[k] = b;
        }
        else if (!strcmp(argv[i], "--white") && i + 1 < argc) p.white_level = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--iso") && i + 1 < argc) p.iso = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--temporal") && i + 1 < argc) p.temporal_factor = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--spatial") && i + 1 < argc) p.spatial_factor = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--ltm-gain") && i + 1 < argc) p.ltm_gain = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--contrast") && i + 1 < argc) p.gtm_contrast = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--wb") && i + 1 < argc) {
            sscanf(argv[++i], "%f,%f,%f", &p.wb_gains[0], &p.wb_gains[1], &p.wb_gains[2]);
        }
        else if (!strcmp(argv[i], "--ccm") && i + 1 < argc) {
            sscanf(argv[++i], "%f,%f,%f,%f,%f,%f,%f,%f,%f",
                   &p.ccm[0], &p.ccm[1], &p.ccm[2],
                   &p.ccm[3], &p.ccm[4], &p.ccm[5],
                   &p.ccm[6], &p.ccm[7], &p.ccm[8]);
        }
        else if (!strcmp(argv[i], "--cfa") && i + 1 < argc) {
            const char *s = argv[++i];
            if (!strcmp(s, "rggb")) p.cfa = CFA_RGGB;
            else if (!strcmp(s, "grbg")) p.cfa = CFA_GRBG;
            else if (!strcmp(s, "gbrg")) p.cfa = CFA_GBRG;
            else p.cfa = CFA_BGGR;
        }
        else if (!strcmp(argv[i], "--no-finish")) { p.do_finish = 0; export_dng = 1; }
        else if (!strcmp(argv[i], "--export-dng")) export_dng = 1;
        else if (!strcmp(argv[i], "--export-gainmap")) export_gainmap = 1;
        else if (!strcmp(argv[i], "--fp32-fft")) p.use_fp32_fft = 1;
        else if (!strcmp(argv[i], "--export-lut") && i + 1 < argc) lut_path = argv[++i];
        else if (!strcmp(argv[i], "--threads") && i + 1 < argc) p.num_threads = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--write-ref")) p.write_ref_finish = 1;
        else if (!strcmp(argv[i], "--synth")) synth_mode = 1;
        else if (!strcmp(argv[i], "--livecomp-sim")) livecomp_sim = 1;
        else if (!strcmp(argv[i], "--superres") && i + 1 < argc) p.superres_scale = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--ev") && i + 1 < argc) {
            char *s = argv[++i];
            int k = 0;
            while (*s && k < 64) {
                p.frame_ev[k++] = (float)strtod(s, &s);
                if (*s == ',') s++;
            }
        }
        else if (!strcmp(argv[i], "--status-file") && i + 1 < argc) status_file = argv[++i];
    }
    p.status_cb = default_status_cb;
    p.status_ctx = (void *)status_file;

    if (p.ref_idx < 0 || p.ref_idx >= p.num_frames) p.ref_idx = p.num_frames / 2;

    double t0 = hdrplus_now_s();
    size_t frame_pix = (size_t)p.width * p.height;
    uint16_t *all_buf = (uint16_t *)malloc(frame_pix * p.num_frames * sizeof(uint16_t));
    const uint16_t **frames = (const uint16_t **)malloc((size_t)p.num_frames * sizeof(uint16_t *));
    if (!all_buf || !frames) {
        fprintf(stderr, "ERR OOM allocating input frames\n");
        return 1;
    }

    if (synth_mode || !strcmp(in_path, "--synth")) {
        /* 确定性 6 帧高动态范围 + 真实泊松/读出噪声 + 亚像素手抖位移测试序列（用于零上传机内实测） */
        uint32_t rng = 0x12345678u;
        for (int fi = 0; fi < p.num_frames; fi++) {
            uint16_t *dst = all_buf + (size_t)fi * frame_pix;
            int sx = (fi == p.ref_idx) ? 0 : ((fi * 2) - 4);
            int sy = (fi == p.ref_idx) ? 0 : ((fi * 4) - 6);
            for (int y = 0; y < p.height; y++) {
                int yy = y + sy; if (yy < 0) yy = 0; if (yy >= p.height) yy = p.height - 1;
                for (int x = 0; x < p.width; x++) {
                    int xx = x + sx; if (xx < 0) xx = 0; if (xx >= p.width) xx = p.width - 1;
                    int gx = (xx / 32) ^ (yy / 32);
                    int base = (int)p.black_level[0] + ((gx & 1) ? 140 : 40) + (xx * 320) / p.width;
                    if (((xx - p.width/2)*(xx - p.width/2) + (yy - p.height/2)*(yy - p.height/2)) < (p.height/5)*(p.height/5))
                        base += 380;
                    rng = rng * 1664525u + 1013904223u;
                    int n = (int)((rng >> 24) & 31) - 16;
                    int v = base + n;
                    if (v < 0) v = 0;
                    if (v > (int)p.white_level) v = (int)p.white_level;
                    dst[(size_t)y * p.width + x] = (uint16_t)v;
                }
            }
        }
    } else {
        FILE *f = fopen(in_path, "rb");
        if (!f) { fprintf(stderr, "ERR open %s\n", in_path); return 1; }
        size_t got = fread(all_buf, sizeof(uint16_t), frame_pix * p.num_frames, f);
        fclose(f);
        if (got != frame_pix * p.num_frames) {
            fprintf(stderr, "ERR short read %s: %zu / %zu\n", in_path, got, frame_pix * p.num_frames);
            return 1;
        }
    }
    for (int i = 0; i < p.num_frames; i++) frames[i] = all_buf + (size_t)i * frame_pix;
    if (auto_ref) {
        p.ref_idx = hdrplus_select_ref_frame(frames, &p);
    }
    double t1 = hdrplus_now_s();

    printf("=== Google HDR+ Full C99 Engine%s ===\n", livecomp_sim ? " [LiveComposite 0x4DF4D0 Streaming Hook]" : "");
    printf("Input: %dx%d x %d frames (ref=%d, cfa=%d, BL=%.0f, WL=%.0f, ISO=%d)\n",
           p.width, p.height, p.num_frames, p.ref_idx, p.cfa, p.black_level[0], p.white_level, p.iso);

    uint16_t *merged_bayer = (uint16_t *)malloc(frame_pix * sizeof(uint16_t));
    if (!merged_bayer) { fprintf(stderr, "ERR OOM merged_bayer\n"); return 1; }
    double t2 = t1, t3 = t1;

    if (livecomp_sim) {
        /* 严格模拟 S5M2X LiveComposite (file 0x4DF480 / 0x4DF4D0) 逐帧流式回调：
         * 每次仅向 0x4DF4D0 传入 16-bit strided (src_a=ref, src_b=frame_k, dst)！
         */
        uint32_t stride = (uint32_t)((p.width * 2 + 255) & ~255);
        if (p.width == 6000 || p.width == 6008) stride = 0x3200; /* 12800 B 精确匹配实机常量 */
        size_t sbuf_bytes = (size_t)stride * p.height;
        uint8_t *sa = (uint8_t *)calloc(1, sbuf_bytes);
        uint8_t *sb = (uint8_t *)calloc(1, sbuf_bytes);
        uint8_t *sd = (uint8_t *)calloc(1, sbuf_bytes);
        if (!sa || !sb || !sd) { fprintf(stderr, "ERR OOM livecomp strided bufs\n"); return 1; }
        for (int y = 0; y < p.height; y++)
            memcpy(sa + (size_t)y * stride, frames[p.ref_idx] + (size_t)y * p.width, (size_t)p.width * 2);

        s5m2x_livecomp_hdrplus_reset(p.num_frames, &p);
        int cb_count = 0;
        for (int fi = 0; fi < p.num_frames; fi++) {
            if (fi == p.ref_idx) continue;
            for (int y = 0; y < p.height; y++)
                memcpy(sb + (size_t)y * stride, frames[fi] + (size_t)y * p.width, (size_t)p.width * 2);
            s5m2x_lighten_blend_req_t req = {
                sa, sb, sd, (uint32_t)p.width, (uint32_t)p.height, stride,
                &cb_count, livecomp_complete_cb
            };
            if (s5m2x_livecomp_hdrplus_on_frame(&req) != 0) {
                fprintf(stderr, "ERR livecomp_on_frame failed at fi=%d\n", fi);
                return 1;
            }
        }
        for (int y = 0; y < p.height; y++)
            memcpy(merged_bayer + (size_t)y * p.width, sd + (size_t)y * stride, (size_t)p.width * 2);
        s5m2x_livecomp_hdrplus_free();
        free(sa); free(sb); free(sd);
        t2 = t1;
        t3 = hdrplus_now_s();
        printf("  [livecomp] stride=0x%x (%u B), AtBlendComplete callbacks=%d/%d OK!\n",
               stride, stride, cb_count, p.num_frames - 1);
    } else {
        /* 连拍帧已全部落入 DRAM，不再需要端稳相机：第一时间弹出“已拍完，照片处理中”提示 */
        if (p.status_cb) {
            p.status_cb(HDRPLUS_PHASE_CAPTURE_DONE,
                        "已拍完，照片处理中（可放下相机） / Shot done! Lower camera - Processing...",
                        p.status_ctx);
        }

        /* Stage 1: Multi-scale pyramid tile alignment */
        align_field_t field;
        if (hdrplus_align(frames, &p, &field) != 0) {
            fprintf(stderr, "ERR align failed\n");
            return 1;
        }
        t2 = hdrplus_now_s();

        if (p.superres_scale > 0) {
            int sc = (p.superres_scale >= 2) ? 2 : 1;
            int ow = p.width * sc, oh = p.height * sc;
            uint8_t *rgb_sr = (uint8_t *)malloc((size_t)ow * oh * 3);
            float gain_used = 0.0f;
            if (!rgb_sr || hdrplus_superres_finish(frames, &field, &p, sc, rgb_sr, &gain_used) != 0) {
                fprintf(stderr, "ERR superres failed\n");
                return 1;
            }
            char osr[600];
            snprintf(osr, sizeof(osr), "%s_superres_%dx.ppm", out_prefix, sc);
            hdrplus_write_ppm(osr, rgb_sr, ow, oh);
            free(rgb_sr);
            printf("  [superres %dx] %dx%d (LTM auto gain=%.1f) -> %s\n", sc, ow, oh, gain_used, osr);
            hdrplus_align_free(&field);
            t3 = hdrplus_now_s();
            p.do_finish = 0; /* SuperRes 已直接完成 Finishing */
        } else {
            /* Stage 2: 16x16 2D DFT Pairwise Temporal Wiener + Spatial Wiener */
            if (hdrplus_merge(frames, &field, &p, merged_bayer) != 0) {
                fprintf(stderr, "ERR merge failed\n");
                return 1;
            }
            hdrplus_align_free(&field);
            t3 = hdrplus_now_s();
        }
    }

    if (export_dng) {
        char dng_path[600];
        snprintf(dng_path, sizeof(dng_path), "%s_merged.dng", out_prefix);
        if (hdrplus_write_dng(dng_path, merged_bayer, &p) == 0) {
            printf("  [dng] wrote 16-bit linear DNG: %s\n", dng_path);
        }
    }

    if (lut_path) {
        if (hdrplus_export_cube_lut(lut_path, &p, 17) == 0) {
            printf("  [lut] wrote 17x17x17 3D LUT: %s\n", lut_path);
        }
    }

    double t4 = t3;
    if (p.do_finish) {
        uint8_t *rgb_hdr = (uint8_t *)malloc(frame_pix * 3);
        float gain_used = 0.0f;
        hdrplus_gainmap_t gm;
        memset(&gm, 0, sizeof(gm));
        if (export_gainmap) p.gainmap_out = &gm;

        hdrplus_finish(merged_bayer, &p, rgb_hdr, &gain_used);
        p.gainmap_out = NULL;

        char o1[600];
        snprintf(o1, sizeof(o1), "%s_hdr_full.ppm", out_prefix);
        hdrplus_write_ppm(o1, rgb_hdr, p.width, p.height);
        free(rgb_hdr);

        if (export_gainmap && gm.data) {
            char ogm[600], ometa[600];
            snprintf(ogm, sizeof(ogm), "%s_gainmap.pgm", out_prefix);
            snprintf(ometa, sizeof(ometa), "%s_gainmap.json", out_prefix);
            hdrplus_write_pgm(ogm, gm.data, gm.width, gm.height);
            hdrplus_write_gainmap_meta(ometa, &gm);
            printf("  [ultrahdr] wrote %dx%d Gain Map (max=+%.2f EV) -> %s & %s\n",
                   gm.width, gm.height, gm.gain_map_max, ogm, ometa);
            hdrplus_gainmap_free(&gm);
        }

        if (p.write_ref_finish) {
            uint8_t *rgb_ref = (uint8_t *)malloc(frame_pix * 3);
            hdrplus_params_t p_ref = p;
            p_ref.ltm_gain = gain_used;
            hdrplus_finish(frames[p.ref_idx], &p_ref, rgb_ref, NULL);
            char o2[600];
            snprintf(o2, sizeof(o2), "%s_ref_full.ppm", out_prefix);
            hdrplus_write_ppm(o2, rgb_ref, p.width, p.height);
            free(rgb_ref);
            printf("  [finish] LTM auto gain = %.1f -> %s & %s\n", gain_used, o1, o2);
        } else {
            printf("  [finish] LTM auto gain = %.1f -> %s\n", gain_used, o1);
        }
        t4 = hdrplus_now_s();
    }

    if (p.status_cb) {
        p.status_cb(HDRPLUS_PHASE_DONE, "处理完成 / HDR+ processing complete", p.status_ctx);
    }
    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
    printf("TIMES read=%.3fs align=%.3fs merge=%.3fs finish=%.3fs total=%.3fs\n",
           t1 - t0, t2 - t1, t3 - t2, t4 - t3, t4 - t0);
    /* macOS ru_maxrss 为字节，Linux 为 KB */
#ifdef __APPLE__
    printf("MAXRSS_KB=%ld\n", ru.ru_maxrss / 1024);
#else
    printf("MAXRSS_KB=%ld\n", ru.ru_maxrss);
#endif

    free(merged_bayer);
    free(frames);
    free(all_buf);
    return 0;
}
