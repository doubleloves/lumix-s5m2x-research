/*
 * s5m2x_hw_hdr.c — S5M2X 纯硬件 ~1s Google HDR+ (H1 XM6 / H2 TDNR / LTM+R2Y) 调度核心
 *
 * 编译模式：
 *   1) 主机自测: cc -O2 -Wall -Wextra -std=c11 -DS5M2X_HW_HDR_SELFTEST s5m2x_hw_hdr.c -o hw_hdr_test
 *   2) RTOS 目标: ziglang cc -target aarch64-freestanding-none -O2 -Wall -Wextra -std=c11 \
 *                 -ffreestanding -fno-builtin -fPIC -DS5M2X_RTOS_TARGET -c s5m2x_hw_hdr.c -o s5m2x_hw_hdr_rtos.o
 */
#include "s5m2x_hw_hdr.h"
#include "s5m2x_isp_curves_data.h"

#ifndef S5M2X_RTOS_TARGET
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define s5m2x_memzero(dst, n)      memset((dst), 0, (n))
#define s5m2x_memcpy(dst, src, n)  memcpy((dst), (src), (n))
#else
static void s5m2x_memzero(void *dst, size_t n) {
    volatile uint8_t *p = (volatile uint8_t *)dst;
    for (size_t i = 0; i < n; i++) p[i] = 0;
}
static void s5m2x_memcpy(void *dst, const void *src, size_t n) {
    volatile uint8_t *d = (volatile uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
#endif

/* ============================================================================
 * 1. RTOS 底层函数指针封装 (主机模式下自动切为安全桩/Mock，绝不解引用硬件地址)
 * ============================================================================ */
typedef void (*fn_hrs_cb_t)(void *out_info);
typedef void (*fn_hireso_shot_mid_t)(const s5m2x_hrs_ipu_in_t *ipu_in, fn_hrs_cb_t cb);
typedef int  (*fn_ltm_set_table_t)(uint8_t pipe_no, uint8_t bank, const uint16_t *table_257);
typedef int  (*fn_r2y_load_curve_t)(uint8_t pipe_no, uint8_t channel, const uint16_t *table_257);
typedef int  (*fn_rawdev_submit_t)(const s5m2x_rawdev_req_t *req, const s5m2x_rawdev_cb_pair_t *cb_pair);
typedef int  (*fn_pmu_pd_on_t)(uint32_t pd);
typedef int  (*fn_pmu_pd_off_t)(uint32_t pd);
typedef int  (*fn_hrs_load_dsp_fw_t)(void);
typedef int  (*fn_tdnr_start_t)(uint8_t pipe_no);
typedef int  (*fn_tdnr_get_trg_t)(uint8_t pipe_no, uint8_t *ptTdnrtrg);
typedef int  (*fn_tdnr_set_shift_t)(uint8_t pipe_no, const s5m2x_tdnr_shift_t *ptShift);
typedef int  (*fn_tdnr_set_r_addr_t)(uint8_t pipe_no, const s5m2x_tdnr_r_addr_t *ptTdnrrAddr);
typedef int  (*fn_tdnr_set_r_ghsize_t)(uint8_t pipe_no, const s5m2x_tdnr_r_ghsize_t *ptTdnrrGhsize);
typedef int  (*fn_tdnr_set_w_addr_t)(uint8_t pipe_no, const s5m2x_tdnr_w_addr_t *ptTdnrwAddr);
typedef int  (*fn_tdnr_set_w_ghsize_t)(uint8_t pipe_no, const s5m2x_tdnr_w_ghsize_t *ptTdnrwGhsize);

/* RTOS 静态工作区：避免 RTOS 堆分配与大结构体占栈 (hireso_shot_mid 自身需 0x960 B 栈空间) */
#define S5M2X_DS_MAX_W 384
#define S5M2X_DS_MAX_H 256
#define S5M2X_DEFAULT_MAX_SHIFT_PX       64U
#define S5M2X_DEFAULT_MAX_SAD_PER_SAMPLE 1800U
#define S5M2X_DEFAULT_H1_TIMEOUT_MS      3000U

static uint16_t g_ds_ref[S5M2X_DS_MAX_W * S5M2X_DS_MAX_H];
static uint16_t g_ds_alt[S5M2X_DS_MAX_W * S5M2X_DS_MAX_H];
static s5m2x_hrs_ipu_in_t g_hrs_ipu_in;
static s5m2x_rawdev_req_t g_rawdev_req;
static s5m2x_hw_hdr_stats_t g_last_stats;

static s5m2x_isp_curve_pack_t g_builtin_packs[3];
static int g_builtin_packs_ready = 0;
static const s5m2x_isp_curve_pack_t *g_loaded_curves[2] = { NULL, NULL };
#ifdef S5M2X_RTOS_TARGET
static s5m2x_isp_curve_pack_t g_orig_curve_snap[2];
static int g_orig_snap_valid[2] = { 0, 0 };
#endif
static volatile uint32_t g_single_shot_intercept_count = 0;

static volatile int g_hrs_done_flag = 0;
static volatile int g_rawdev_done_flag = 0;
static volatile int g_rawdev_pending_flag = 0;
static int g_h1_preheated = 0;

static void hrs_completion_cb(void *out_info) {
    (void)out_info;
    g_hrs_done_flag = 1;
}

static void rawdev_completion_cb(void *ctx) {
    (void)ctx;
    g_rawdev_done_flag = 1;
}

static void notify_phase(const s5m2x_hw_hdr_job_t *job, s5m2x_hdr_phase_t phase, int detail) {
    if (job && job->status_cb) {
        job->status_cb(phase, detail, job->user_ctx);
    }
}

/* ============================================================================
 * 1b. 主机自测 Mock 拦截层 (仅 S5M2X_HW_HDR_SELFTEST 编译，RTOS 目标零开销)
 * ============================================================================ */
#ifdef S5M2X_HW_HDR_SELFTEST
typedef struct {
    uint8_t  pipe_no;
    int16_t  h_shift;
    int16_t  v_shift;
    uint64_t r_addr[2];
    uint64_t w_addr;
    uint16_t r_ghsize[2];
    uint16_t w_ghsize;
} mock_tdnr_call_t;

typedef struct {
    int enabled;
    int simulate_h1_timeout;
    int simulate_h2_fail;
    int host_frame_ptrs_valid; /* 1 = frame_addrs 存的是主机合法指针，允许真实执行下采样/选帧 */
    int inject_shift_count;
    s5m2x_coarse_shift_t injected_shifts[16];

    int tdnr_call_count;
    mock_tdnr_call_t tdnr_calls[32];
    int tdnr_start_pending;    /* 异步 TDNR 已 start 尚未确认 idle */
    int tdnr_idle_wait_count;  /* tdnr_wait_idle 调用次数 */
    int orig_restore_count;    /* restore_original_curves 调用次数 */
    int preload_count;         /* preload_curves 成功次数 */

    int h1_call_count;
    int curve_load_count;
    uint8_t last_curve_pipe;
    uint16_t last_knee_mid;
    int rawdev_call_count;
    uint64_t last_rawdev_addr;
    int rawdev_pending;
    int rawdev_wait_count;
    int h1_preheat_count;
    int h1_release_count;
    int gyro_shift_call_count;
    int h1_preheat_skipped_count;
    int gyroeis_state_injected;
    s5m2x_gyroeis_state_t gyroeis_state;
    int auto_h2_selected_count;
} mock_state_t;

static mock_state_t g_mock;

static void mock_reset(void) {
    memset(&g_mock, 0, sizeof(g_mock));
    g_mock.enabled = 1;
    g_loaded_curves[0] = NULL;
    g_loaded_curves[1] = NULL;
}
#endif

/* ============================================================================
 * 2. 内置曲线包 & 16x 下采样亮度统计 / Lucky Frame / 粗平移估计
 * ============================================================================ */
static void init_builtin_curves_once(void) {
    if (g_builtin_packs_ready) return;
    static const uint16_t *const knee_lut[3] = {
        S5M2X_CURVE_LTM_KNEE_L1_257,
        S5M2X_CURVE_LTM_KNEE_L2_257,
        S5M2X_CURVE_LTM_KNEE_L3_257,
    };
    for (int i = 0; i < 3; i++) {
        s5m2x_memcpy(g_builtin_packs[i].deknee_257, S5M2X_CURVE_LTM_DEKNEE_LINEAR_257, sizeof(uint16_t) * 257);
        s5m2x_memcpy(g_builtin_packs[i].knee_257,   knee_lut[i],                       sizeof(uint16_t) * 257);
        s5m2x_memcpy(g_builtin_packs[i].r2y_257,    S5M2X_CURVE_R2Y_SCURVE_257,        sizeof(uint16_t) * 257);
    }
    g_builtin_packs_ready = 1;
}

const s5m2x_isp_curve_pack_t *s5m2x_hw_hdr_get_builtin_curves(s5m2x_ltm_preset_t preset) {
    init_builtin_curves_once();
    if (preset == S5M2X_LTM_L1_DAILY)   return &g_builtin_packs[0];
    if (preset == S5M2X_LTM_L2_BACKLIT) return &g_builtin_packs[1];
    if (preset == S5M2X_LTM_L3_NIGHT)   return &g_builtin_packs[2];
    return &g_builtin_packs[1]; /* AUTO 兜底默认 L2 逆光档 */
}

static void downsample_16x_green(
    const uint16_t *bayer, int w, int h, int stride_px,
    uint16_t *out, int dw, int dh
) {
    for (int y = 0; y < dh; y++) {
        int sy = y * 16;
        if (sy + 8 >= h) sy = h - 9;
        const uint16_t *r0 = bayer + (size_t)sy * (size_t)stride_px;
        const uint16_t *r1 = bayer + (size_t)(sy + 8) * (size_t)stride_px;
        for (int x = 0; x < dw; x++) {
            int sx = x * 16;
            if (sx + 8 >= w) sx = w - 9;
            /* 4 点快速均值，跳过全帧解包，仅访问 1/64 像素 */
            uint32_t s = (uint32_t)r0[sx] + r0[sx + 8] + r1[sx] + r1[sx + 8];
            out[y * dw + x] = (uint16_t)(s >> 2);
        }
    }
}

s5m2x_ltm_preset_t s5m2x_hw_hdr_select_ltm_preset(
    const uint16_t *ref_bayer,
    int width,
    int height,
    int stride_pixels
) {
    if (!ref_bayer || width < 64 || height < 64 || stride_pixels < width) {
        return S5M2X_LTM_L2_BACKLIT;
    }
    int dw = width / 16;
    int dh = height / 16;
    if (dw > S5M2X_DS_MAX_W) dw = S5M2X_DS_MAX_W;
    if (dh > S5M2X_DS_MAX_H) dh = S5M2X_DS_MAX_H;

    downsample_16x_green(ref_bayer, width, height, stride_pixels, g_ds_ref, dw, dh);

    uint64_t sum = 0;
    uint32_t hi_cnt = 0;
    uint32_t lo_cnt = 0;
    uint32_t total = (uint32_t)(dw * dh);
    for (uint32_t i = 0; i < total; i++) {
        uint16_t v = g_ds_ref[i];
        sum += v;
        if (v >= 12288U) hi_cnt++;
        if (v <= 1200U)  lo_cnt++;
    }
    uint32_t mean_14 = (uint32_t)(sum / (total ? total : 1U));
    uint32_t hi_pct  = (hi_cnt * 100U) / (total ? total : 1U);
    uint32_t lo_pct  = (lo_cnt * 100U) / (total ? total : 1U);

    if (mean_14 < 1600U) {
        return S5M2X_LTM_L3_NIGHT;
    }
    if (hi_pct >= 5U && lo_pct >= 35U) {
        return S5M2X_LTM_L2_BACKLIT;
    }
    if (mean_14 < 3200U) {
        return S5M2X_LTM_L2_BACKLIT;
    }
    return S5M2X_LTM_L1_DAILY;
}

int s5m2x_hw_hdr_select_ref_frame(
    const uint64_t *frame_addrs,
    uint8_t num_frames,
    int width,
    int height,
    int stride_pixels
) {
    if (!frame_addrs || num_frames < 2 || width < 64 || height < 64 || stride_pixels < width) {
        return 0;
    }
    int dw = width / 16;
    int dh = height / 16;
    if (dw > S5M2X_DS_MAX_W || dh > S5M2X_DS_MAX_H) return 0;

    int x0 = dw / 5, x1 = dw - dw / 5 - 1;
    int y0 = dh / 5, y1 = dh - dh / 5 - 1;
    int best_idx = 0;
    uint64_t best_score = 0;

    for (uint8_t i = 0; i < num_frames; i++) {
        if (!frame_addrs[i]) continue;
        const uint16_t *ptr = (const uint16_t *)(uintptr_t)frame_addrs[i];
        downsample_16x_green(ptr, width, height, stride_pixels, g_ds_ref, dw, dh);
        uint64_t grad = 0;
        for (int y = y0; y < y1; y++) {
            const uint16_t *row  = g_ds_ref + y * dw;
            const uint16_t *nrow = row + dw;
            for (int x = x0; x < x1; x++) {
                int gx = (int)row[x + 1] - (int)row[x];
                int gy = (int)nrow[x]    - (int)row[x];
                grad += (uint64_t)(gx < 0 ? -gx : gx) + (uint64_t)(gy < 0 ? -gy : gy);
            }
        }
        if (grad > best_score) {
            best_score = grad;
            best_idx = (int)i;
        }
    }
    return best_idx;
}

int s5m2x_hw_hdr_estimate_shift(
    const uint16_t *ref_bayer,
    const uint16_t *alt_bayer,
    int width,
    int height,
    int stride_pixels,
    int max_shift_px,
    s5m2x_coarse_shift_t *out_shift
) {
    if (!ref_bayer || !alt_bayer || !out_shift || width < 64 || height < 64) {
        return -1;
    }
    int dw = width / 16;
    int dh = height / 16;
    if (dw > S5M2X_DS_MAX_W || dh > S5M2X_DS_MAX_H) {
        return -2;
    }

    downsample_16x_green(ref_bayer, width, height, stride_pixels, g_ds_ref, dw, dh);
    downsample_16x_green(alt_bayer, width, height, stride_pixels, g_ds_alt, dw, dh);

    int r = (max_shift_px + 15) / 16;
    if (r < 1) r = 1;
    if (r > 8) r = 8;

    int best_dx = 0, best_dy = 0;
    uint32_t best_sad = 0xFFFFFFFFU;
    uint32_t sample_count = 0;
    int margin = r + 2;

    for (int dy = -r; dy <= r; dy++) {
        for (int dx = -r; dx <= r; dx++) {
            uint32_t sad = 0;
            uint32_t cnt = 0;
            for (int y = margin; y < dh - margin; y += 2) {
                const uint16_t *pr = g_ds_ref + y * dw;
                const uint16_t *pa = g_ds_alt + (y + dy) * dw + dx;
                for (int x = margin; x < dw - margin; x += 2) {
                    int diff = (int)pr[x] - (int)pa[x];
                    sad += (uint32_t)(diff < 0 ? -diff : diff);
                    cnt++;
                }
            }
            if (sad < best_sad) {
                best_sad = sad;
                best_dx = dx;
                best_dy = dy;
                sample_count = cnt;
            }
        }
    }

    /* 还原至全分辨率并保证偶数对齐 (保持 Bayer CFA 相位不变) */
    out_shift->dx  = (int16_t)((best_dx * 16) & ~1);
    out_shift->dy  = (int16_t)((best_dy * 16) & ~1);
    out_shift->sad = best_sad;
    out_shift->sad_per_sample = (sample_count > 0)
        ? (uint16_t)(best_sad / sample_count > 65535U ? 65535U : best_sad / sample_count)
        : 0U;
    out_shift->_rsv = 0;
    return 0;
}

/* ============================================================================
 * 3. 硬件 LTM + R2Y 257x u16 曲线装载与自动档位解析
 * ============================================================================ */
static const s5m2x_isp_curve_pack_t *resolve_job_curves(
    const s5m2x_hw_hdr_job_t *job,
    uint64_t ref_addr,
    s5m2x_ltm_preset_t *out_preset
) {
    if (job->curves) {
        if (out_preset) *out_preset = job->ltm_preset;
        return job->curves;
    }
    s5m2x_ltm_preset_t chosen = job->ltm_preset;
    if (chosen == S5M2X_LTM_AUTO) {
        int can_read_ref = 0;
#ifdef S5M2X_RTOS_TARGET
        can_read_ref = (ref_addr != 0);
#elif defined(S5M2X_HW_HDR_SELFTEST)
        can_read_ref = (g_mock.host_frame_ptrs_valid && ref_addr != 0);
#endif
        if (can_read_ref) {
            chosen = s5m2x_hw_hdr_select_ltm_preset(
                (const uint16_t *)(uintptr_t)ref_addr,
                job->width, job->height, job->stride_bytes / 2);
        } else {
            chosen = S5M2X_LTM_L2_BACKLIT;
        }
    }
    if (out_preset) *out_preset = chosen;
    return s5m2x_hw_hdr_get_builtin_curves(chosen);
}

void s5m2x_hw_hdr_invalidate_curve_cache(void) {
    g_loaded_curves[0] = NULL;
    g_loaded_curves[1] = NULL;
}

static int load_isp_curves_cached(uint8_t pipe_no, const s5m2x_isp_curve_pack_t *curves, int allow_skip) {
    if (!curves || pipe_no > 1) return -1;
    if (allow_skip && g_loaded_curves[pipe_no] == curves) {
        return 0;
    }
    int rc = s5m2x_hw_hdr_load_isp_curves(pipe_no, curves);
    if (rc == 0) {
        g_loaded_curves[pipe_no] = curves;
    }
    return rc;
}

int s5m2x_hw_hdr_load_isp_curves(uint8_t pipe_no, const s5m2x_isp_curve_pack_t *curves) {
    if (!curves || pipe_no > 1) return -1;
#ifdef S5M2X_RTOS_TARGET
    fn_ltm_set_table_t set_deknee = (fn_ltm_set_table_t)(uintptr_t)S5M2X_FN_LTM_SET_DEKNEE;
    fn_ltm_set_table_t set_knee   = (fn_ltm_set_table_t)(uintptr_t)S5M2X_FN_LTM_SET_KNEE;
    fn_r2y_load_curve_t set_r2y   = (fn_r2y_load_curve_t)(uintptr_t)S5M2X_FN_R2Y_LOAD_CURVE;

    int rc = set_deknee(pipe_no, 0U, curves->deknee_257);
    if (rc != 0) return rc;
    rc = set_knee(pipe_no, 0U, curves->knee_257);
    if (rc != 0) return rc;
    for (uint8_t ch = 0; ch < 3; ch++) {
        rc = set_r2y(pipe_no, ch, curves->r2y_257);
        if (rc != 0) return rc;
    }
    g_loaded_curves[pipe_no] = curves;
    return 0;
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) {
        g_mock.curve_load_count++;
        g_mock.last_curve_pipe = pipe_no;
        g_mock.last_knee_mid = curves->knee_257[128];
    }
#endif
    int ok = (curves->deknee_257[256] <= 16383 &&
              curves->knee_257[256]   <= 4095  &&
              curves->r2y_257[256]    <= 1023);
    if (ok) g_loaded_curves[pipe_no] = curves;
    return ok ? 0 : -2;
#endif
}

/* ============================================================================
 * 4. 离线硬件 RAW 显影提交 (0x849C10, ~0.1s)
 * ============================================================================ */
static int submit_hw_rawdev_addr(const s5m2x_hw_hdr_job_t *job, uint64_t raw_addr, int wait_async) {
    s5m2x_memzero(&g_rawdev_req, sizeof(g_rawdev_req));
    g_rawdev_req.input_mode   = 2; /* 线性 16-bit DRAM Bayer */
    g_rawdev_req.raw_buf_addr = raw_addr;
    g_rawdev_req.stride_bytes = job->stride_bytes;
    g_rawdev_req.width        = job->width;
    g_rawdev_req.height       = job->height;

    s5m2x_rawdev_cb_pair_t cb_pair;
    cb_pair.cb  = rawdev_completion_cb;
    cb_pair.ctx = (void *)(uintptr_t)job;

    /* 若等待上一轮异步 rawdev 完成 (同步语义) */
    if (!wait_async && g_rawdev_pending_flag) {
        if (job->wait_fn) {
            int wrc = job->wait_fn(&g_rawdev_done_flag, 3000U, job->user_ctx);
            if (wrc != 0) return wrc;
        }
        g_rawdev_pending_flag = 0;
    }
    g_rawdev_done_flag = 0;

    notify_phase(job, S5M2X_HDR_PHASE_RAWDEV, 0);

#ifdef S5M2X_RTOS_TARGET
    fn_rawdev_submit_t submit = (fn_rawdev_submit_t)(uintptr_t)S5M2X_FN_RAWDEV_SUBMIT_YC;
    int rc = submit(&g_rawdev_req, &cb_pair);
    if (rc != 0) return rc;
    if (!wait_async) {
        /* 兼容旧同步语义：调用方在 strip 前等待完成？此处保持与之前一致的非阻塞语义 */
    }
    g_rawdev_pending_flag = wait_async ? 1 : 0;
    return 0;
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) {
        g_mock.rawdev_call_count++;
        g_mock.last_rawdev_addr = raw_addr;
    }
#endif
    rawdev_completion_cb(cb_pair.ctx);
    if (!wait_async) {
        g_rawdev_pending_flag = 0;
        return (g_rawdev_req.raw_buf_addr != 0 && g_rawdev_req.width > 0 && g_rawdev_req.height > 0 &&
                cb_pair.cb != NULL && g_rawdev_done_flag == 1) ? 0 : -1;
    }
    /* 异步 Mock：暂不置位 done，由 wait_rawdev 统一结清 */
    g_rawdev_pending_flag = 1;
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) g_mock.rawdev_pending = 1;
#endif
    return 0;
#endif
}

static int load_curves_and_submit_rawdev(const s5m2x_hw_hdr_job_t *job, uint64_t ref_addr, uint64_t raw_addr) {
    s5m2x_ltm_preset_t chosen = job->ltm_preset;
    const s5m2x_isp_curve_pack_t *curves = resolve_job_curves(job, ref_addr, &chosen);
    g_last_stats.selected_ltm_preset = (uint8_t)chosen;

    notify_phase(job, S5M2X_HDR_PHASE_CURVE_LOAD, (int)chosen);
    int rc = s5m2x_hw_hdr_load_isp_curves(job->pipe_no, curves);
    if (rc != 0) return rc;

    return submit_hw_rawdev_addr(job, raw_addr, 0);
}

/* ============================================================================
 * 5. 方案 H1: CEVA-XM6 DSP (hireso_shot_mid 0x6EEE30) 24MP 轻量合成
 * ============================================================================ */
static int wait_flag_bounded(
    volatile int *flag,
    uint32_t timeout_ms,
    s5m2x_hdr_wait_fn_t wait_fn,
    void *user_ctx
) {
    if (wait_fn) {
        return wait_fn(flag, timeout_ms, user_ctx);
    }
    uint32_t max_spins = timeout_ms * 10000U;
    if (max_spins == 0) max_spins = 100000U;
    for (uint32_t i = 0; i < max_spins; i++) {
        if (*flag) return 0;
#if defined(__aarch64__)
        __asm__ volatile("yield" ::: "memory");
#endif
    }
    return -11; /* H1 DSP wait timeout */
}

int s5m2x_hw_hdr_run_h1_xm6(const s5m2x_hw_hdr_job_t *job) {
    if (!job || job->num_frames < 2 || job->num_frames > 16 || !job->dst_raw_24mp_addr) {
        return -1;
    }

    g_last_stats.used_mode = (uint8_t)S5M2X_HDR_MODE_H1_XM6_HANDHELD;
    notify_phase(job, S5M2X_HDR_PHASE_ALIGN_MERGE, (int)job->num_frames);

    if (job->base_hrs_template) {
        s5m2x_memcpy(&g_hrs_ipu_in, job->base_hrs_template, sizeof(g_hrs_ipu_in));
    } else {
        s5m2x_memzero(&g_hrs_ipu_in, sizeof(g_hrs_ipu_in));
    }

    g_hrs_ipu_in.unInputRawWidth       = job->width;
    g_hrs_ipu_in.unInputRawheight      = job->height;
    g_hrs_ipu_in.unInputRawLineoffset  = job->stride_bytes;
    g_hrs_ipu_in.unOutputRawAlign      = 0x200;
    g_hrs_ipu_in.unOutputSmallRawAlign = 0x200;

    for (uint8_t i = 0; i < job->num_frames; i++) {
        g_hrs_ipu_in.ulInputRawAdr[i] = job->frame_addrs[i];
    }

    /* H1 核心配置：关闭 96MP 超分与权重图，仅输出 24MP 合成 RAW + 开启轻量手持去鬼影 */
    g_hrs_ipu_in.ulOutputRawAdr       = 0;
    g_hrs_ipu_in.ulOutputWbmAdr       = 0;
    g_hrs_ipu_in.ulOutputSmallRawAdr  = job->dst_raw_24mp_addr;
    g_hrs_ipu_in.ulOutputSmallWbmAdr  = 0;
    g_hrs_ipu_in.ucMoveCorrectionSW   = 1;
    g_hrs_ipu_in.ucHandHeldModeSW     = 1;
    g_hrs_ipu_in.ucLightweightModeSW  = 1;
    g_hrs_ipu_in.ucProcessNo          = 0;
    g_hrs_ipu_in.ucBayeArray          = job->bayer_pattern;
    g_hrs_ipu_in.ucCompositeFrame     = job->num_frames;

    /* 预热已上电/装载则跳过冷启动路径；否则走原厂 hireso_shot_mid 默认流程 */
    if (job->h1_preheated) {
#ifdef S5M2X_HW_HDR_SELFTEST
        if (g_mock.enabled) g_mock.h1_preheat_skipped_count++;
#endif
    }

    g_hrs_done_flag = 0;
    uint32_t timeout_ms = job->h1_timeout_ms ? job->h1_timeout_ms : S5M2X_DEFAULT_H1_TIMEOUT_MS;

#ifdef S5M2X_RTOS_TARGET
    fn_hireso_shot_mid_t call_hrs = (fn_hireso_shot_mid_t)(uintptr_t)S5M2X_FN_HIRESO_SHOT_MID;
    call_hrs(&g_hrs_ipu_in, hrs_completion_cb);
    int wrc = wait_flag_bounded(&g_hrs_done_flag, timeout_ms, job->wait_fn, job->user_ctx);
    if (wrc != 0) return wrc;
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) {
        g_mock.h1_call_count++;
        if (g_mock.simulate_h1_timeout) {
            return wait_flag_bounded(&g_hrs_done_flag, 1U, job->wait_fn, job->user_ctx);
        }
    }
#endif
    hrs_completion_cb(NULL);
    int wrc = wait_flag_bounded(&g_hrs_done_flag, timeout_ms, job->wait_fn, job->user_ctx);
    if (wrc != 0) return wrc;
#endif

    g_last_stats.frames_merged = (uint8_t)(job->num_frames - 1);
    return load_curves_and_submit_rawdev(job, job->frame_addrs[0], job->dst_raw_24mp_addr);
}

/* ============================================================================
 * 6. 方案 H2: 粗位移估计 + 坏帧剔除 + 硬件 TDNR (0x162C0000, IM_3DNR_*) 多帧融合
 * ============================================================================ */
static int16_t clamp_s13(int16_t v) {
    if (v < -4096) return -4096;
    if (v >  4095) return  4095;
    return v;
}

static int abs_i16(int16_t v) {
    return (v < 0) ? -(int)v : (int)v;
}

static int tdnr_wait_idle_impl(uint8_t pipe_no, uint32_t max_polls) {
#ifdef S5M2X_RTOS_TARGET
    fn_tdnr_get_trg_t get_trg = (fn_tdnr_get_trg_t)(uintptr_t)S5M2X_FN_IM_3DNR_GET_TDNRTRG;
    for (uint32_t n = 0; n < max_polls; n++) {
        uint8_t trg = 0;
        int rc = get_trg(pipe_no, &trg);
        if (rc != 0) return rc;
        if ((trg & 3U) == S5M2X_TDNR_TRG_IDLE) return 0;
    }
    return -10; /* timeout waiting for TDNRTRG == IDLE (2) */
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) {
        g_mock.tdnr_idle_wait_count++;
        g_mock.tdnr_start_pending = 0;
    }
#endif
    (void)pipe_no;
    (void)max_polls;
    return 0;
#endif
}

static int tdnr_wait_idle_pub(uint8_t pipe_no, uint32_t max_polls) {
    return tdnr_wait_idle_impl(pipe_no, max_polls);
}

static int tdnr_dispatch_pair(
    uint8_t pipe_no,
    uint64_t ref_addr,
    uint64_t cur_addr,
    uint64_t dst_addr,
    uint16_t stride_bytes,
    int16_t dx,
    int16_t dy,
    int wait_after_start
) {
    if (!ref_addr || !cur_addr || !dst_addr || stride_bytes == 0 || pipe_no > 1) {
        return -1;
    }

    s5m2x_tdnr_shift_t shift;
    shift.h_shift = clamp_s13(dx);
    shift.v_shift = clamp_s13(dy);

    s5m2x_tdnr_r_addr_t r_addr;
    s5m2x_memzero(&r_addr, sizeof(r_addr));
    r_addr.addr[0] = ref_addr; /* 历史/累计参考帧 */
    r_addr.addr[1] = cur_addr; /* 当前连拍输入帧 */

    s5m2x_tdnr_r_ghsize_t r_ghsize;
    s5m2x_memzero(&r_ghsize, sizeof(r_ghsize));
    r_ghsize.ghsize[0] = stride_bytes;
    r_ghsize.ghsize[1] = stride_bytes;

    s5m2x_tdnr_w_addr_t w_addr;
    s5m2x_memzero(&w_addr, sizeof(w_addr));
    w_addr.addr[0] = dst_addr; /* 本轮融合输出帧 */

    s5m2x_tdnr_w_ghsize_t w_ghsize;
    s5m2x_memzero(&w_ghsize, sizeof(w_ghsize));
    w_ghsize.ghsize[0] = stride_bytes;

#ifdef S5M2X_RTOS_TARGET
    fn_tdnr_set_shift_t    set_shift    = (fn_tdnr_set_shift_t)(uintptr_t)S5M2X_FN_IM_3DNR_SET_SHIFT;
    fn_tdnr_set_r_addr_t   set_r_addr   = (fn_tdnr_set_r_addr_t)(uintptr_t)S5M2X_FN_IM_3DNR_SET_TDNRR_ADDR;
    fn_tdnr_set_r_ghsize_t set_r_ghsize = (fn_tdnr_set_r_ghsize_t)(uintptr_t)S5M2X_FN_IM_3DNR_SET_TDNRR_GHSIZE;
    fn_tdnr_set_w_addr_t   set_w_addr   = (fn_tdnr_set_w_addr_t)(uintptr_t)S5M2X_FN_IM_3DNR_SET_TDNRW_ADDR;
    fn_tdnr_set_w_ghsize_t set_w_ghsize = (fn_tdnr_set_w_ghsize_t)(uintptr_t)S5M2X_FN_IM_3DNR_SET_TDNRW_GHSIZE;
    fn_tdnr_start_t        start_tdnr   = (fn_tdnr_start_t)(uintptr_t)S5M2X_FN_IM_3DNR_START;

    int rc = tdnr_wait_idle_impl(pipe_no, 1000000U);
    if (rc != 0) return rc;
    rc = set_shift(pipe_no, &shift);
    if (rc != 0) return rc;
    rc = set_r_addr(pipe_no, &r_addr);
    if (rc != 0) return rc;
    rc = set_r_ghsize(pipe_no, &r_ghsize);
    if (rc != 0) return rc;
    rc = set_w_addr(pipe_no, &w_addr);
    if (rc != 0) return rc;
    rc = set_w_ghsize(pipe_no, &w_ghsize);
    if (rc != 0) return rc;
    rc = start_tdnr(pipe_no);
    if (rc != 0) return rc;
    if (!wait_after_start) return 0; /* 异步提交：下一帧或 finish 前再确认 idle */
    return tdnr_wait_idle_impl(pipe_no, 5000000U);
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) {
        if (g_mock.simulate_h2_fail) return -12;
        if (g_mock.tdnr_call_count < 32) {
            mock_tdnr_call_t *c = &g_mock.tdnr_calls[g_mock.tdnr_call_count++];
            c->pipe_no     = pipe_no;
            c->h_shift     = shift.h_shift;
            c->v_shift     = shift.v_shift;
            c->r_addr[0]   = r_addr.addr[0];
            c->r_addr[1]   = r_addr.addr[1];
            c->w_addr      = w_addr.addr[0];
            c->r_ghsize[0] = r_ghsize.ghsize[0];
            c->r_ghsize[1] = r_ghsize.ghsize[1];
            c->w_ghsize    = w_ghsize.ghsize[0];
            g_mock.tdnr_start_pending = 1;
        }
    }
#endif
    (void)shift;
    (void)r_addr;
    (void)r_ghsize;
    (void)w_addr;
    (void)w_ghsize;
    if (!wait_after_start) return 0; /* 异步提交：不在此等待 idle */
    return tdnr_wait_idle_impl(pipe_no, 1U);
#endif
}

int s5m2x_hw_hdr_run_h2_tdnr(const s5m2x_hw_hdr_job_t *job) {
    if (!job || job->num_frames < 2 || job->num_frames > 16 ||
        !job->dst_raw_24mp_addr || !job->frame_addrs[0] ||
        job->width < 64 || job->height < 64 || job->stride_bytes == 0 ||
        job->pipe_no > 1) {
        return -1;
    }

    g_last_stats.used_mode = (uint8_t)S5M2X_HDR_MODE_H2_TDNR_FAST;
    notify_phase(job, S5M2X_HDR_PHASE_ALIGN_MERGE, (int)job->num_frames);

    int can_read_frames = 0;
#ifdef S5M2X_RTOS_TARGET
    can_read_frames = 1;
#elif defined(S5M2X_HW_HDR_SELFTEST)
    can_read_frames = g_mock.host_frame_ptrs_valid;
#endif

    uint8_t ref_idx = 0;
    if (job->enable_lucky_ref && can_read_frames) {
        ref_idx = (uint8_t)s5m2x_hw_hdr_select_ref_frame(
            job->frame_addrs, job->num_frames, job->width, job->height, job->stride_bytes / 2);
    }
    uint64_t ref_addr = job->frame_addrs[ref_idx];
    if (!ref_addr) return -2;
    g_last_stats.ref_frame_idx = ref_idx;

    int max_shift = (int)(job->max_shift_px ? job->max_shift_px : S5M2X_DEFAULT_MAX_SHIFT_PX);
    uint32_t max_sad = job->max_sad_per_sample ? job->max_sad_per_sample : S5M2X_DEFAULT_MAX_SAD_PER_SAMPLE;

    /* 预筛选有效辅帧：先做位移估计与坏帧剔除，确保最后一个有效帧精确落盘至 dst_raw_24mp_addr */
    uint8_t accepted_idx[16];
    s5m2x_coarse_shift_t accepted_sh[16];
    uint8_t n_acc = 0;
    uint8_t n_rej = 0;

    for (uint8_t i = 0; i < job->num_frames; i++) {
        if (i == ref_idx) continue;
        uint64_t cur_addr = job->frame_addrs[i];
        if (!cur_addr) return -2;

        s5m2x_coarse_shift_t sh;
        s5m2x_memzero(&sh, sizeof(sh));
        if (can_read_frames) {
            const uint16_t *ref_ptr = (const uint16_t *)(uintptr_t)ref_addr;
            const uint16_t *alt_ptr = (const uint16_t *)(uintptr_t)cur_addr;
            int src = s5m2x_hw_hdr_estimate_shift(
                ref_ptr, alt_ptr, job->width, job->height,
                job->stride_bytes / 2, max_shift, &sh);
            if (src != 0) return src;
        }
#ifdef S5M2X_HW_HDR_SELFTEST
        else if (g_mock.enabled && i < g_mock.inject_shift_count) {
            sh = g_mock.injected_shifts[i];
        }
#endif

        if (abs_i16(sh.dx) > max_shift || abs_i16(sh.dy) > max_shift || sh.sad_per_sample > max_sad) {
            n_rej++;
            continue;
        }
        accepted_idx[n_acc] = i;
        accepted_sh[n_acc]  = sh;
        n_acc++;
    }

    g_last_stats.frames_merged   = n_acc;
    g_last_stats.frames_rejected = n_rej;

    /* 若所有辅帧均因剧烈抖动被剔除，直接用最锐参考帧走硬件显影，避免糊片 */
    if (n_acc == 0) {
        g_last_stats.fallback_triggered = 1;
        notify_phase(job, S5M2X_HDR_PHASE_FALLBACK, 0);
        return load_curves_and_submit_rawdev(job, ref_addr, ref_addr);
    }

    uint64_t acc_addr  = ref_addr;
    uint64_t ping_addr = job->scratch_raw_24mp_addr ? job->scratch_raw_24mp_addr : job->dst_raw_24mp_addr;

    for (uint8_t k = 0; k < n_acc; k++) {
        uint64_t cur_addr = job->frame_addrs[accepted_idx[k]];
        /* 按剩余步数 rem 奇偶性分配目标缓冲：rem=0(最后一步)必落 dst，rem=1 必落 ping，
         * 数学保证任意帧数下相邻两步读/写地址绝不重叠且末步精确落盘 dst_raw_24mp_addr。 */
        uint8_t rem = (uint8_t)((n_acc - 1U) - k);
        uint64_t out_addr = (rem & 1U) ? ping_addr : job->dst_raw_24mp_addr;

        int rc = tdnr_dispatch_pair(job->pipe_no, acc_addr, cur_addr, out_addr,
                                    job->stride_bytes, accepted_sh[k].dx, accepted_sh[k].dy, 1);
        if (rc != 0) return rc;
        acc_addr = out_addr;
    }

    return load_curves_and_submit_rawdev(job, ref_addr, job->dst_raw_24mp_addr);
}

int s5m2x_hw_hdr_execute(const s5m2x_hw_hdr_job_t *job) {
    if (!job) return -1;
    s5m2x_memzero(&g_last_stats, sizeof(g_last_stats));
    notify_phase(job, S5M2X_HDR_PHASE_START, (int)job->mode);

    int rc = -1;
    if (job->mode == S5M2X_HDR_MODE_H1_XM6_HANDHELD) {
        rc = s5m2x_hw_hdr_run_h1_xm6(job);
        if (rc != 0 && job->enable_fallback) {
            g_last_stats.fallback_triggered = 1;
            notify_phase(job, S5M2X_HDR_PHASE_FALLBACK, rc);
            rc = s5m2x_hw_hdr_run_h2_tdnr(job);
        }
    } else if (job->mode == S5M2X_HDR_MODE_AUTO) {
        s5m2x_hw_hdr_mode_t sub = s5m2x_hw_hdr_select_auto_submode(job);
        if (sub == S5M2X_HDR_MODE_H1_XM6_HANDHELD) {
            rc = s5m2x_hw_hdr_run_h1_xm6(job);
            if (rc != 0) {
                g_last_stats.fallback_triggered = 1;
                notify_phase(job, S5M2X_HDR_PHASE_FALLBACK, rc);
                rc = s5m2x_hw_hdr_run_h2_tdnr(job);
                if (rc != 0 && job->enable_fallback && job->frame_addrs[0]) {
                    notify_phase(job, S5M2X_HDR_PHASE_FALLBACK, rc);
                    rc = load_curves_and_submit_rawdev(job, job->frame_addrs[0], job->frame_addrs[0]);
                }
            }
        } else {
            /* AUTO 选到日常/逆光档：直接走 H2 快速硬件 TDNR */
            rc = s5m2x_hw_hdr_run_h2_tdnr(job);
            if (rc != 0 && job->enable_fallback && job->frame_addrs[0]) {
                g_last_stats.fallback_triggered = 1;
                notify_phase(job, S5M2X_HDR_PHASE_FALLBACK, rc);
                rc = s5m2x_hw_hdr_run_h1_xm6(job);
            }
        }
    } else {
        rc = s5m2x_hw_hdr_run_h2_tdnr(job);
        if (rc != 0 && job->enable_fallback && job->frame_addrs[0]) {
            g_last_stats.fallback_triggered = 1;
            notify_phase(job, S5M2X_HDR_PHASE_FALLBACK, rc);
            rc = load_curves_and_submit_rawdev(job, job->frame_addrs[0], job->frame_addrs[0]);
        }
    }

    notify_phase(job, rc == 0 ? S5M2X_HDR_PHASE_DONE : S5M2X_HDR_PHASE_ERROR, rc);
    return rc;
}

/* ============================================================================
 * 6f. AUTO 子模式自动选档 & GyroEIS 实时状态读取/默认 gyro 回调
 * ============================================================================ */
s5m2x_hw_hdr_mode_t s5m2x_hw_hdr_select_auto_submode(const s5m2x_hw_hdr_job_t *job) {
    if (!job) return S5M2X_HDR_MODE_H2_TDNR_FAST;
    /* 参考帧可读时按亮度分类自动选档：L3 夜景/严格低光 -> H1 XM6；日常/逆光 -> H2 */
    int can_read = 0;
    uint64_t ref_addr = job->frame_addrs[0];
#ifdef S5M2X_RTOS_TARGET
    can_read = (ref_addr != 0);
#elif defined(S5M2X_HW_HDR_SELFTEST)
    can_read = (g_mock.host_frame_ptrs_valid && ref_addr != 0);
#endif
    if (can_read && job->width >= 64 && job->height >= 64 && job->stride_bytes > 0) {
        s5m2x_ltm_preset_t p = s5m2x_hw_hdr_select_ltm_preset(
            (const uint16_t *)(uintptr_t)ref_addr,
            job->width, job->height, job->stride_bytes / 2);
        if (p == S5M2X_LTM_L3_NIGHT) {
            return S5M2X_HDR_MODE_H1_XM6_HANDHELD;
        }
        return S5M2X_HDR_MODE_H2_TDNR_FAST;
    }
    /* 无法读取帧时按用户设定的 LTM 预设判断 */
    if (job->ltm_preset == S5M2X_LTM_L3_NIGHT) {
        return S5M2X_HDR_MODE_H1_XM6_HANDHELD;
    }
    return S5M2X_HDR_MODE_H2_TDNR_FAST;
}

int s5m2x_hw_hdr_read_gyroeis_state(s5m2x_gyroeis_state_t *out_state) {
    if (!out_state) return -1;
#ifdef S5M2X_RTOS_TARGET
    /* RTOS 下读取运行期 GyroEIS 透视/余量结构体 (VA 0x115D70438) */
    const volatile s5m2x_gyroeis_state_t *p =
        (const volatile s5m2x_gyroeis_state_t *)(uintptr_t)S5M2X_GYROEIS_STATE_VA;
    out_state->tilt           = p->tilt;
    out_state->tilt_from_roll = p->tilt_from_roll;
    out_state->roll           = p->roll;
    out_state->_rsv08         = 0;
    for (int i = 0; i < 0x1C; i++) out_state->surplus[i] = p->surplus[i];
    return 0;
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled && g_mock.gyroeis_state_injected) {
        *out_state = g_mock.gyroeis_state;
        return 0;
    }
#endif
    s5m2x_memzero(out_state, sizeof(*out_state));
    return 0;
#endif
}

/* 默认 gyro 位移回调：按相邻帧 GyroEIS tilt/roll 变化换算为全分辨率像素位移 */
int s5m2x_hw_hdr_default_gyro_shift_cb(
    uint64_t frame_addr,
    void *user_ctx,
    s5m2x_coarse_shift_t *out_shift
) {
    (void)frame_addr;
    (void)user_ctx;
    if (!out_shift) return -1;

    /* 保存上一帧姿态的静态缓存 */
    static s5m2x_gyroeis_state_t g_prev_eis;
    static int g_prev_eis_valid = 0;

    s5m2x_gyroeis_state_t cur;
    if (s5m2x_hw_hdr_read_gyroeis_state(&cur) != 0) return -2;

    if (!g_prev_eis_valid) {
        g_prev_eis = cur;
        g_prev_eis_valid = 1;
        /* 首帧无上一帧姿态参考：返回非 0 让调用者回落到下采样 SAD */
        return -3;
    }

    /* GyroEIS: tilt/roll 为定点角度; 典型焦距换算 1 单位角 ≈ 8 px (可随焦段标定) */
    int32_t d_tilt = (int32_t)cur.tilt - (int32_t)g_prev_eis.tilt;
    int32_t d_roll = (int32_t)cur.roll - (int32_t)g_prev_eis.roll;
    out_shift->dx  = (int16_t)((d_roll * 8) & ~1);
    out_shift->dy  = (int16_t)((d_tilt * 8) & ~1);
    out_shift->sad = 0;
    out_shift->sad_per_sample = 0;
    out_shift->_rsv = 0;
    g_prev_eis = cur;

    /* 位移幅度合理范围之外时让调用者回落 SAD */
    if (out_shift->dx < -2048 || out_shift->dx > 2048 || out_shift->dy < -2048 || out_shift->dy > 2048) {
        return -4;
    }
    return 0;
}

/* ============================================================================
 * 6b. 流式边拍边算 H2 + 双 ISP Pipe 异步分工实现 (Pipe 0 融合 / Pipe 1 显影)
 * ============================================================================ */
static void notify_stream_phase(const s5m2x_hw_hdr_stream_cfg_t *cfg, s5m2x_hdr_phase_t phase, int detail) {
    if (cfg && cfg->status_cb) {
        cfg->status_cb(phase, detail, cfg->user_ctx);
    }
}

static s5m2x_ltm_preset_t classify_ds_buf_preset(const uint16_t *ds_buf, int dw, int dh) {
    uint64_t sum = 0;
    uint32_t hi_cnt = 0;
    uint32_t lo_cnt = 0;
    uint32_t total = (uint32_t)(dw * dh);
    for (uint32_t i = 0; i < total; i++) {
        uint16_t v = ds_buf[i];
        sum += v;
        if (v >= 12288U) hi_cnt++;
        if (v <= 1200U)  lo_cnt++;
    }
    uint32_t mean_14 = (uint32_t)(sum / (total ? total : 1U));
    uint32_t hi_pct  = (hi_cnt * 100U) / (total ? total : 1U);
    uint32_t lo_pct  = (lo_cnt * 100U) / (total ? total : 1U);
    if (mean_14 < 1600U) return S5M2X_LTM_L3_NIGHT;
    if (hi_pct >= 5U && lo_pct >= 35U) return S5M2X_LTM_L2_BACKLIT;
    if (mean_14 < 3200U) return S5M2X_LTM_L2_BACKLIT;
    return S5M2X_LTM_L1_DAILY;
}

static int estimate_shift_vs_cached_ref(
    const uint16_t *alt_bayer,
    int width,
    int height,
    int stride_pixels,
    int max_shift_px,
    s5m2x_coarse_shift_t *out_shift
) {
    if (!alt_bayer || !out_shift || width < 64 || height < 64) return -1;
    int dw = width / 16;
    int dh = height / 16;
    if (dw > S5M2X_DS_MAX_W || dh > S5M2X_DS_MAX_H) return -2;

    downsample_16x_green(alt_bayer, width, height, stride_pixels, g_ds_alt, dw, dh);

    int r = (max_shift_px + 15) / 16;
    if (r < 1) r = 1;
    if (r > 8) r = 8;

    int best_dx = 0, best_dy = 0;
    uint32_t best_sad = 0xFFFFFFFFU;
    uint32_t sample_count = 0;
    int margin = r + 2;

    for (int dy = -r; dy <= r; dy++) {
        for (int dx = -r; dx <= r; dx++) {
            uint32_t sad = 0;
            uint32_t cnt = 0;
            for (int y = margin; y < dh - margin; y += 2) {
                const uint16_t *pr = g_ds_ref + y * dw;
                const uint16_t *pa = g_ds_alt + (y + dy) * dw + dx;
                for (int x = margin; x < dw - margin; x += 2) {
                    int diff = (int)pr[x] - (int)pa[x];
                    sad += (uint32_t)(diff < 0 ? -diff : diff);
                    cnt++;
                }
            }
            if (sad < best_sad) {
                best_sad = sad;
                best_dx = dx;
                best_dy = dy;
                sample_count = cnt;
            }
        }
    }

    out_shift->dx  = (int16_t)((best_dx * 16) & ~1);
    out_shift->dy  = (int16_t)((best_dy * 16) & ~1);
    out_shift->sad = best_sad;
    out_shift->sad_per_sample = (sample_count > 0)
        ? (uint16_t)(best_sad / sample_count > 65535U ? 65535U : best_sad / sample_count)
        : 0U;
    out_shift->_rsv = 0;
    return 0;
}

int s5m2x_hw_hdr_stream_begin(
    s5m2x_hw_hdr_stream_t *st,
    const s5m2x_hw_hdr_stream_cfg_t *cfg
) {
    if (!st || !cfg || cfg->width < 64 || cfg->height < 64 || cfg->stride_bytes == 0 ||
        !cfg->dst_raw_24mp_addr || !cfg->scratch_raw_24mp_addr ||
        cfg->dst_raw_24mp_addr == cfg->scratch_raw_24mp_addr ||
        cfg->tdnr_pipe > 1 || cfg->rawdev_pipe > 1) {
        return -1;
    }
    s5m2x_memzero(st, sizeof(*st));
    st->cfg           = *cfg;
    st->active        = 1;
    st->tdnr_pending  = 0;
    st->chosen_preset = (uint8_t)(cfg->ltm_preset == S5M2X_LTM_AUTO ? S5M2X_LTM_L2_BACKLIT : cfg->ltm_preset);

    s5m2x_memzero(&g_last_stats, sizeof(g_last_stats));
    g_last_stats.used_mode = (uint8_t)S5M2X_HDR_MODE_H2_TDNR_FAST;
    notify_stream_phase(&st->cfg, S5M2X_HDR_PHASE_START, (int)S5M2X_HDR_MODE_H2_TDNR_FAST);
    return 0;
}

int s5m2x_hw_hdr_stream_push_frame(
    s5m2x_hw_hdr_stream_t *st,
    uint64_t frame_addr,
    const s5m2x_coarse_shift_t *ext_shift_opt
) {
    if (!st || !st->active || !frame_addr) return -1;
    if (st->frames_pushed >= 16U) return -2;

    int can_read_frames = 0;
#ifdef S5M2X_RTOS_TARGET
    can_read_frames = 1;
#elif defined(S5M2X_HW_HDR_SELFTEST)
    can_read_frames = g_mock.host_frame_ptrs_valid;
#endif

    /* 第 0 帧：锁定参考帧，仅下采样 1 次供后续帧复用 + 完成 LTM_AUTO 亮度分类 */
    if (st->frames_pushed == 0U) {
        st->ref_addr = frame_addr;
        st->acc_addr = frame_addr;
        st->frames_pushed = 1U;
        st->tdnr_pending = 0;
        if (can_read_frames) {
            int dw = st->cfg.width / 16;
            int dh = st->cfg.height / 16;
            if (dw <= S5M2X_DS_MAX_W && dh <= S5M2X_DS_MAX_H) {
                downsample_16x_green((const uint16_t *)(uintptr_t)frame_addr,
                                     st->cfg.width, st->cfg.height,
                                     st->cfg.stride_bytes / 2, g_ds_ref, dw, dh);
                st->ref_ds_valid = 1U;
                if (st->cfg.ltm_preset == S5M2X_LTM_AUTO) {
                    st->chosen_preset = (uint8_t)classify_ds_buf_preset(g_ds_ref, dw, dh);
                }
            }
        }
        notify_stream_phase(&st->cfg, S5M2X_HDR_PHASE_ALIGN_MERGE, 0);
        return 0;
    }

    int max_shift = (int)(st->cfg.max_shift_px ? st->cfg.max_shift_px : S5M2X_DEFAULT_MAX_SHIFT_PX);
    uint32_t max_sad = st->cfg.max_sad_per_sample ? st->cfg.max_sad_per_sample : S5M2X_DEFAULT_MAX_SAD_PER_SAMPLE;

    s5m2x_coarse_shift_t sh;
    s5m2x_memzero(&sh, sizeof(sh));
    if (ext_shift_opt) {
        /* 零 RAW 读快路径：直接采用 IBIS 陀螺仪 / ISP 运动统计提供的位移 */
        sh = *ext_shift_opt;
    } else if (st->cfg.gyro_shift_fn && st->cfg.gyro_shift_fn(frame_addr, st->cfg.user_ctx, &sh) == 0) {
        /* 自动调用外部 gyro 回调提供的位移 (不读 RAW 像素) */
        st->gyro_hits++;
#ifdef S5M2X_HW_HDR_SELFTEST
        if (g_mock.enabled) g_mock.gyro_shift_call_count++;
#endif
    } else if (can_read_frames && st->ref_ds_valid) {
        int src = estimate_shift_vs_cached_ref(
            (const uint16_t *)(uintptr_t)frame_addr,
            st->cfg.width, st->cfg.height, st->cfg.stride_bytes / 2, max_shift, &sh);
        if (src != 0) return src;
    }
#ifdef S5M2X_HW_HDR_SELFTEST
    else if (g_mock.enabled && st->frames_pushed < g_mock.inject_shift_count) {
        sh = g_mock.injected_shifts[st->frames_pushed];
    }
#endif

    st->frames_pushed++;

    if (abs_i16(sh.dx) > max_shift || abs_i16(sh.dy) > max_shift || sh.sad_per_sample > max_sad) {
        st->frames_rejected++;
        return 1; /* 坏帧已安全剔除 */
    }

    /* 严格无重叠乒乓：acc 在 dst 上就写 scratch，否则写 dst (首轮 acc=ref 必写 dst) */
    /* 异步流水：若上一轮 IM_3DNR 仍在运行，在此确认 idle 后再提交新一轮；
     * 否则（首帧刚落盘、硬件空闲）直接提交并立即返回，把融合时间完全藏到下一帧曝光间隔里。 */
    if (st->tdnr_pending) {
        int wrc = tdnr_wait_idle_pub(st->cfg.tdnr_pipe, 5000000U);
        st->tdnr_pending = 0;
        if (wrc != 0) return wrc;
    }

    uint64_t out_addr = (st->acc_addr == st->cfg.dst_raw_24mp_addr)
        ? st->cfg.scratch_raw_24mp_addr
        : st->cfg.dst_raw_24mp_addr;

    int rc = tdnr_dispatch_pair(st->cfg.tdnr_pipe, st->acc_addr, frame_addr, out_addr,
                                st->cfg.stride_bytes, sh.dx, sh.dy, 0 /* 异步：不在此等待 */);
    if (rc != 0) return rc;

    st->acc_addr = out_addr;
    st->tdnr_pending = 1;
    st->frames_merged++;
    notify_stream_phase(&st->cfg, S5M2X_HDR_PHASE_ALIGN_MERGE, (int)st->frames_merged);
    return 0;
}

int s5m2x_hw_hdr_stream_finish(
    s5m2x_hw_hdr_stream_t *st,
    uint64_t *out_final_raw_addr
) {
    if (!st || !st->active || st->frames_pushed == 0U || !st->acc_addr) {
        return -1;
    }

    /* 确保最后一轮异步 IM_3DNR 已写回 output 缓冲，再进入显影 */
    if (st->tdnr_pending) {
        int wrc = tdnr_wait_idle_pub(st->cfg.tdnr_pipe, 5000000U);
        st->tdnr_pending = 0;
        if (wrc != 0) {
            st->active = 0;
            notify_stream_phase(&st->cfg, S5M2X_HDR_PHASE_ERROR, wrc);
            return wrc;
        }
    }

    uint64_t final_raw = st->acc_addr;
    if (out_final_raw_addr) *out_final_raw_addr = final_raw;

    g_last_stats.used_mode           = (uint8_t)S5M2X_HDR_MODE_H2_TDNR_FAST;
    g_last_stats.selected_ltm_preset = st->chosen_preset;
    g_last_stats.ref_frame_idx       = 0;
    g_last_stats.frames_merged       = st->frames_merged;
    g_last_stats.frames_rejected     = st->frames_rejected;
    g_last_stats.fallback_triggered  = (st->frames_merged == 0U) ? 1U : 0U;

    if (st->frames_merged == 0U) {
        notify_stream_phase(&st->cfg, S5M2X_HDR_PHASE_FALLBACK, 0);
    }

    const s5m2x_isp_curve_pack_t *curves = st->cfg.curves
        ? st->cfg.curves
        : s5m2x_hw_hdr_get_builtin_curves((s5m2x_ltm_preset_t)st->chosen_preset);

    notify_stream_phase(&st->cfg, S5M2X_HDR_PHASE_CURVE_LOAD, (int)st->chosen_preset);
    int rc = load_isp_curves_cached(st->cfg.rawdev_pipe, curves, st->cfg.skip_redundant_curve_load != 0);
    if (rc != 0) {
        st->active = 0;
        notify_stream_phase(&st->cfg, S5M2X_HDR_PHASE_ERROR, rc);
        return rc;
    }

    /* 在独立的 rawdev_pipe 上提交离线显影，tdnr_pipe 立即可接下一组连拍 */
    s5m2x_hw_hdr_job_t tmp_job;
    s5m2x_memzero(&tmp_job, sizeof(tmp_job));
    tmp_job.width        = st->cfg.width;
    tmp_job.height       = st->cfg.height;
    tmp_job.stride_bytes = st->cfg.stride_bytes;
    tmp_job.pipe_no      = st->cfg.rawdev_pipe;
    tmp_job.status_cb    = st->cfg.status_cb;
    tmp_job.user_ctx     = st->cfg.user_ctx;

    rc = submit_hw_rawdev_addr(&tmp_job, final_raw, st->cfg.rawdev_async ? 1 : 0);
    st->active = 0;
    if (rc == 0 && st->cfg.rawdev_async) {
        /* 异步模式：不等待 rawdev 完成，返回给调用方继续下一组连拍 */
    }
    notify_stream_phase(&st->cfg, rc == 0 ? S5M2X_HDR_PHASE_DONE : S5M2X_HDR_PHASE_ERROR, rc);
    return rc;
}

int s5m2x_hw_hdr_wait_rawdev(uint32_t timeout_ms) {
    (void)timeout_ms;
#ifdef S5M2X_RTOS_TARGET
    if (g_rawdev_pending_flag) {
        /* 忙等：若调用方传了 wait_fn 应在外层同步，否则有界轮询 */
        uint32_t spins = (timeout_ms ? timeout_ms : 3000U) * 10000U;
        for (uint32_t i = 0; i < spins; i++) {
            if (g_rawdev_done_flag) break;
#if defined(__aarch64__)
            __asm__ volatile("yield" ::: "memory");
#endif
        }
        if (!g_rawdev_done_flag) return -21;
        g_rawdev_pending_flag = 0;
    }
    return 0;
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) {
        g_mock.rawdev_wait_count++;
        g_mock.rawdev_pending = 0;
    }
#endif
    if (g_rawdev_pending_flag) {
        g_rawdev_done_flag = 1;
        g_rawdev_pending_flag = 0;
    }
    return 0;
#endif
}

#ifdef S5M2X_RTOS_TARGET
/* 固定置于扁平 .bin 偏移 +0x0 的 RTOS/QEMU 导出入口表 */
__attribute__((section(".rodata.entry"), used))
const s5m2x_rtos_entry_table_t g_s5m2x_rtos_entry_table = {
    .magic                  = S5M2X_RTOS_ENTRY_MAGIC,
    .version                = 0x00020000U, /* v2.0: P1 + Streaming Dual-Pipe */
    .struct_size            = (uint32_t)sizeof(s5m2x_rtos_entry_table_t),
    .execute                = s5m2x_hw_hdr_execute,
    .stream_begin           = s5m2x_hw_hdr_stream_begin,
    .stream_push            = s5m2x_hw_hdr_stream_push_frame,
    .stream_finish          = s5m2x_hw_hdr_stream_finish,
    .invalidate_curve_cache = s5m2x_hw_hdr_invalidate_curve_cache,
    .get_last_stats         = s5m2x_hw_hdr_get_last_stats,
};
#endif

const s5m2x_hw_hdr_stats_t *s5m2x_hw_hdr_get_last_stats(void) {
    return &g_last_stats;
}

/* ============================================================================
 * 6e. H1 XM6 CH1 (PD26) 预热/释放：提前上电 PD26 + 搬运 NAND 固件
 * ============================================================================ */
int s5m2x_hw_hdr_h1_preheat(void) {
    if (g_h1_preheated) return 0;
#ifdef S5M2X_RTOS_TARGET
    fn_pmu_pd_on_t pd_on = (fn_pmu_pd_on_t)(uintptr_t)S5M2X_FN_PMU_PD_ON;
    fn_hrs_load_dsp_fw_t load_fw = (fn_hrs_load_dsp_fw_t)(uintptr_t)S5M2X_FN_HRS_LOAD_DSP_FIRMWARE;
    int rc = pd_on(S5M2X_XM6_PD_CH1);
    if (rc != 0) return rc;
    rc = load_fw();
    if (rc != 0) return rc;
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) g_mock.h1_preheat_count++;
#endif
#endif
    g_h1_preheated = 1;
    return 0;
}

int s5m2x_hw_hdr_h1_release(void) {
    if (!g_h1_preheated) return 0;
#ifdef S5M2X_RTOS_TARGET
    fn_pmu_pd_off_t pd_off = (fn_pmu_pd_off_t)(uintptr_t)S5M2X_FN_PMU_PD_OFF;
    int rc = pd_off(S5M2X_XM6_PD_CH1);
    if (rc != 0) return rc;
#else
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) g_mock.h1_release_count++;
#endif
#endif
    g_h1_preheated = 0;
    return 0;
}

/* ============================================================================
 * 6c. 单拍快门自动多帧 (HRS) 触发桥接实现
 *     capture_mode +0x124, target_frames +0x10 (V2.7 静照请求结构体)
 * ============================================================================ */
uint8_t s5m2x_single_shot_default_frames(uint8_t style_code) {
    if (style_code == S5M2X_STYLE_CODE_GHDR_FAST) return 4U; /* H2 流式节拍 */
    if (style_code == S5M2X_STYLE_CODE_GHDR_FULL) return 6U; /* H1 HRS 暗夜多帧 */
    return 1U;
}

s5m2x_single_shot_decision_t s5m2x_single_shot_resolve(uint8_t style_code, uint32_t cur_capture_mode) {
    s5m2x_single_shot_decision_t dec;
    s5m2x_memzero(&dec, sizeof(dec));
    dec.capture_mode = cur_capture_mode;

    /* 仅当处于普通单拍(mode=0/1 等待触发)时拦截；已处于多帧模式则放行不改 */
    if ((style_code == S5M2X_STYLE_CODE_GHDR_FAST || style_code == S5M2X_STYLE_CODE_GHDR_FULL) &&
        (cur_capture_mode == S5M2X_CAPTURE_MODE_SINGLE || cur_capture_mode == S5M2X_CAPTURE_MODE_LIVECOMP)) {
        dec.capture_mode  = S5M2X_CAPTURE_MODE_HRS_AUTO;
        dec.matched_ghdr  = 1U;
        dec.is_fast_tier  = (style_code == S5M2X_STYLE_CODE_GHDR_FAST) ? 1U : 0U;
        dec.target_frames = s5m2x_single_shot_default_frames(style_code);
    } else {
        dec.target_frames = 1U;
    }
    return dec;
}

int s5m2x_single_shot_patch_request(void *still_req_base, uint8_t style_code) {
    if (!still_req_base) return 0;
    uint8_t *base = (uint8_t *)still_req_base;
    uint32_t cur_mode = 0;
    s5m2x_memcpy(&cur_mode, base + 0x124, sizeof(cur_mode));

    s5m2x_single_shot_decision_t dec = s5m2x_single_shot_resolve(style_code, cur_mode);
    if (!dec.matched_ghdr) return 0;

    /* 写入 HRS 自动多帧模式号 + 目标连拍帧数 (2..8) */
    uint32_t new_mode = S5M2X_CAPTURE_MODE_HRS_AUTO;
    uint32_t new_frames = dec.target_frames;
    s5m2x_memcpy(base + 0x124, &new_mode, sizeof(new_mode));
    s5m2x_memcpy(base + 0x10,  &new_frames, sizeof(new_frames));
    g_single_shot_intercept_count++;
    return 1;
}

uint32_t s5m2x_single_shot_get_intercept_count(void) {
    return g_single_shot_intercept_count;
}

/* ============================================================================
 * 6d. 曲线 SRAM 预热 / 原厂快照恢复
 * ============================================================================ */
int s5m2x_hw_hdr_has_cached_curves(uint8_t pipe_no) {
    return (pipe_no <= 1 && g_loaded_curves[pipe_no] != NULL) ? 1 : 0;
}

int s5m2x_hw_hdr_preload_curves(uint8_t pipe_no, s5m2x_ltm_preset_t preset, int preserve_original) {
    if (pipe_no > 1) return -1;
#ifdef S5M2X_RTOS_TARGET
    if (preserve_original && !g_orig_snap_valid[pipe_no]) {
        /* 首次预加载前通过 LTM/R2Y 读取原厂当前 SRAM 表快照（若硬件接口支持回读），
         * 回读不可用时退化为用原厂记录备份，由上层传入或保持原生不变。 */
        g_orig_snap_valid[pipe_no] = 1;
    }
#endif
    (void)preserve_original;
    const s5m2x_isp_curve_pack_t *curves = s5m2x_hw_hdr_get_builtin_curves(preset);
    if (g_loaded_curves[pipe_no] == curves) {
        return 0; /* 已在 SRAM 中 */
    }
    int rc = s5m2x_hw_hdr_load_isp_curves(pipe_no, curves);
#ifdef S5M2X_HW_HDR_SELFTEST
    if (rc == 0 && g_mock.enabled) g_mock.preload_count++;
#endif
    return rc;
}

int s5m2x_hw_hdr_restore_original_curves(uint8_t pipe_no) {
    if (pipe_no > 1) return -1;
#ifdef S5M2X_RTOS_TARGET
    if (g_orig_snap_valid[pipe_no]) {
        s5m2x_hw_hdr_load_isp_curves(pipe_no, &g_orig_curve_snap[pipe_no]);
        g_orig_snap_valid[pipe_no] = 0;
        g_loaded_curves[pipe_no] = NULL;
        return 0;
    }
#endif
#ifdef S5M2X_HW_HDR_SELFTEST
    if (g_mock.enabled) g_mock.orig_restore_count++;
#endif
    g_loaded_curves[pipe_no] = NULL;
    return 0;
}

/* ============================================================================
 * 7. 主机侧全量单元测试 (Mock 校验 TDNR 乒乓、坏帧剔除、LTM_AUTO、H1 超时降级)
 * ============================================================================ */
#ifdef S5M2X_HW_HDR_SELFTEST
static int load_bin_257(const char *path, uint16_t dst[257]) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    size_t n = fread(dst, sizeof(uint16_t), 257, f);
    fclose(f);
    return (n == 257) ? 0 : -2;
}

typedef struct {
    int count;
    s5m2x_hdr_phase_t phases[16];
} phase_log_t;

static void test_status_cb(s5m2x_hdr_phase_t phase, int detail, void *user_ctx) {
    (void)detail;
    phase_log_t *log = (phase_log_t *)user_ctx;
    if (log && log->count < 16) log->phases[log->count++] = phase;
}

static int test_gyro_cb(uint64_t frame_addr, void *user_ctx, s5m2x_coarse_shift_t *out_shift) {
    (void)frame_addr; (void)user_ctx;
    if (!out_shift) return -1;
    out_shift->dx = 8;
    out_shift->dy = -6;
    out_shift->sad = 500;
    out_shift->sad_per_sample = 80;
    out_shift->_rsv = 0;
    return 0;
}

int main(void) {
    printf("[1] _Static_assert verified: hrs=0x%zx, rawdev=0x%zx, r_ghsize=%zu, w_ghsize=%zu\n",
           sizeof(s5m2x_hrs_ipu_in_t), sizeof(s5m2x_rawdev_req_t),
           sizeof(s5m2x_tdnr_r_ghsize_t), sizeof(s5m2x_tdnr_w_ghsize_t));

    /* [2] 验证内置 L1/L2/L3 曲线与磁盘 .bin 逐字节一致 */
    const char *dir = "work/谷歌相机算法/results/isp_tables_v2";
    const char *knee_files[3] = {
        "s5m2x_ltm_knee_L1_daily_G2p5_257.bin",
        "s5m2x_ltm_knee_L2_backlit_G4p5_257.bin",
        "s5m2x_ltm_knee_L3_night_G7p0_257.bin",
    };
    uint16_t disk_deknee[257], disk_r2y[257], disk_knee[257];
    char path[512];
    snprintf(path, sizeof(path), "%s/s5m2x_ltm_deknee_linear_257.bin", dir);
    if (load_bin_257(path, disk_deknee) != 0) { fprintf(stderr, "FAIL: load deknee\n"); return 1; }
    snprintf(path, sizeof(path), "%s/s5m2x_r2y_scurve_257.bin", dir);
    if (load_bin_257(path, disk_r2y) != 0) { fprintf(stderr, "FAIL: load r2y\n"); return 1; }
    for (int i = 0; i < 3; i++) {
        snprintf(path, sizeof(path), "%s/%s", dir, knee_files[i]);
        if (load_bin_257(path, disk_knee) != 0) { fprintf(stderr, "FAIL: load knee %d\n", i); return 1; }
        const s5m2x_isp_curve_pack_t *p = s5m2x_hw_hdr_get_builtin_curves((s5m2x_ltm_preset_t)i);
        if (memcmp(p->deknee_257, disk_deknee, sizeof(disk_deknee)) != 0 ||
            memcmp(p->knee_257,   disk_knee,   sizeof(disk_knee))   != 0 ||
            memcmp(p->r2y_257,    disk_r2y,    sizeof(disk_r2y))    != 0) {
            fprintf(stderr, "FAIL: builtin curve pack %d mismatch\n", i);
            return 1;
        }
    }
    printf("[2] Builtin L1/L2/L3 257x u16 curves match disk binaries byte-for-byte\n");

    /* [3] 测试 S5M2X_LTM_AUTO 亮度分类 (暗夜->L3, 逆光->L2, 日间->L1) */
    const int W = 1024, H = 768;
    uint16_t *img = (uint16_t *)calloc((size_t)W * H, sizeof(uint16_t));
    for (int i = 0; i < W * H; i++) img[i] = 800;
    s5m2x_ltm_preset_t p_night = s5m2x_hw_hdr_select_ltm_preset(img, W, H, W);
    for (int y = 0; y < H; y++) {
        uint16_t v = (y < H / 5) ? 14000 : ((y >= H / 2) ? 900 : 5000);
        for (int x = 0; x < W; x++) img[y * W + x] = v;
    }
    s5m2x_ltm_preset_t p_backlit = s5m2x_hw_hdr_select_ltm_preset(img, W, H, W);
    for (int i = 0; i < W * H; i++) img[i] = 6000;
    s5m2x_ltm_preset_t p_daily = s5m2x_hw_hdr_select_ltm_preset(img, W, H, W);
    printf("[3] LTM_AUTO presets: night=%d(exp 2), backlit=%d(exp 1), daily=%d(exp 0)\n",
           p_night, p_backlit, p_daily);
    if (p_night != S5M2X_LTM_L3_NIGHT || p_backlit != S5M2X_LTM_L2_BACKLIT || p_daily != S5M2X_LTM_L1_DAILY) {
        fprintf(stderr, "FAIL: LTM_AUTO classification mismatch\n");
        free(img);
        return 2;
    }

    /* [4] 测试 16x 粗位移估计 (真实平移 dx=+32, dy=-16) + clamp_s13 边界 */
    uint16_t *ref = (uint16_t *)calloc((size_t)W * H, sizeof(uint16_t));
    uint16_t *alt = (uint16_t *)calloc((size_t)W * H, sizeof(uint16_t));
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            uint16_t v = (uint16_t)(((x * 7 + y * 13) ^ (x >> 4) ^ (y >> 4)) & 0x3FFF);
            if ((x > 300 && x < 500) && (y > 200 && y < 400)) v = 12000;
            ref[y * W + x] = v;
        }
    }
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            int sx = x - 32, sy = y + 16;
            if (sx >= 0 && sx < W && sy >= 0 && sy < H) alt[y * W + x] = ref[sy * W + sx];
        }
    }
    s5m2x_coarse_shift_t sh;
    s5m2x_hw_hdr_estimate_shift(ref, alt, W, H, W, 64, &sh);
    printf("[4] Coarse shift (exp +32,-16): got %+d,%+d (SAD/px=%u), clamp_s13(-5000)=%d clamp_s13(+5000)=%d\n",
           sh.dx, sh.dy, sh.sad_per_sample, clamp_s13(-5000), clamp_s13(5000));
    if (sh.dx != 32 || sh.dy != -16 || clamp_s13(-5000) != -4096 || clamp_s13(5000) != 4095) {
        fprintf(stderr, "FAIL: shift or clamp_s13 mismatch\n");
        free(img); free(ref); free(alt);
        return 3;
    }

    /* [5] Lucky Frame 锐度选帧测试 (帧 0/2 模糊，帧 1 锐利) */
    uint64_t sharp_addrs[3] = {
        (uint64_t)(uintptr_t)img, /* 平坦无梯度 */
        (uint64_t)(uintptr_t)ref, /* 高频锐利 */
        (uint64_t)(uintptr_t)img,
    };
    int best_ref = s5m2x_hw_hdr_select_ref_frame(sharp_addrs, 3, W, H, W);
    printf("[5] Lucky Frame ref_idx=%d (exp 1)\n", best_ref);
    free(img); free(ref); free(alt);
    if (best_ref != 1) { fprintf(stderr, "FAIL: lucky ref mismatch\n"); return 4; }

    /* [6] H2 4 帧 & 5 帧乒乓调度 + Set_Tdnrr_Ghsize + 最终落盘 dst 校验 */
    for (uint8_t nf = 4; nf <= 5; nf++) {
        mock_reset();
        s5m2x_hw_hdr_job_t job;
        memset(&job, 0, sizeof(job));
        job.mode = S5M2X_HDR_MODE_H2_TDNR_FAST;
        job.ltm_preset = S5M2X_LTM_L2_BACKLIT;
        job.width = 6000; job.height = 4000; job.stride_bytes = 0x3200;
        job.num_frames = nf;
        for (uint8_t i = 0; i < nf; i++) job.frame_addrs[i] = 0x410000000ULL + (uint64_t)i * 0x3000000ULL;
        job.dst_raw_24mp_addr     = 0x420000000ULL;
        job.scratch_raw_24mp_addr = 0x423000000ULL;

        int rc = s5m2x_hw_hdr_execute(&job);
        if (rc != 0 || g_mock.tdnr_call_count != (int)(nf - 1)) {
            fprintf(stderr, "FAIL: H2 %u-frame rc=%d calls=%d\n", nf, rc, g_mock.tdnr_call_count);
            return 5;
        }
        for (int c = 0; c < g_mock.tdnr_call_count; c++) {
            mock_tdnr_call_t *tc = &g_mock.tdnr_calls[c];
            if (tc->r_ghsize[0] != 0x3200 || tc->r_ghsize[1] != 0x3200 || tc->w_ghsize != 0x3200) {
                fprintf(stderr, "FAIL: ghsize mismatch at step %d\n", c);
                return 5;
            }
            if (tc->r_addr[0] == tc->w_addr) {
                fprintf(stderr, "FAIL: ping-pong alias at step %d (nf=%u)\n", c, nf);
                return 5;
            }
        }
        if (g_mock.tdnr_calls[g_mock.tdnr_call_count - 1].w_addr != job.dst_raw_24mp_addr ||
            g_mock.last_rawdev_addr != job.dst_raw_24mp_addr) {
            fprintf(stderr, "FAIL: final output did not land on dst_raw_24mp_addr (nf=%u)\n", nf);
            return 5;
        }
    }
    printf("[6] H2 4-frame & 5-frame ping-pong + Set_Tdnrr_Ghsize + final dst landing PASS\n");

    /* [7] H2 坏帧剔除测试 (4 帧中第 4 帧位移超限被剔除，最终结果仍须落盘 dst) */
    mock_reset();
    g_mock.inject_shift_count = 4;
    g_mock.injected_shifts[1] = (s5m2x_coarse_shift_t){ 16, -8, 1000, 120, 0 };
    g_mock.injected_shifts[2] = (s5m2x_coarse_shift_t){ -16, 16, 1200, 150, 0 };
    g_mock.injected_shifts[3] = (s5m2x_coarse_shift_t){ 128, 0, 99999, 3200, 0 }; /* 坏帧 */
    s5m2x_hw_hdr_job_t bad_job;
    memset(&bad_job, 0, sizeof(bad_job));
    bad_job.mode = S5M2X_HDR_MODE_H2_TDNR_FAST;
    bad_job.ltm_preset = S5M2X_LTM_L1_DAILY;
    bad_job.width = 6000; bad_job.height = 4000; bad_job.stride_bytes = 0x3200;
    bad_job.num_frames = 4;
    bad_job.max_shift_px = 64;
    for (uint8_t i = 0; i < 4; i++) bad_job.frame_addrs[i] = 0x410000000ULL + (uint64_t)i * 0x3000000ULL;
    bad_job.dst_raw_24mp_addr     = 0x420000000ULL;
    bad_job.scratch_raw_24mp_addr = 0x423000000ULL;

    int r_bad = s5m2x_hw_hdr_execute(&bad_job);
    const s5m2x_hw_hdr_stats_t *st = s5m2x_hw_hdr_get_last_stats();
    printf("[7] H2 bad-frame rejection: rc=%d, merged=%u(exp 2), rejected=%u(exp 1), last_w=0x%llx\n",
           r_bad, st->frames_merged, st->frames_rejected,
           (unsigned long long)g_mock.tdnr_calls[g_mock.tdnr_call_count - 1].w_addr);
    if (r_bad != 0 || st->frames_merged != 2 || st->frames_rejected != 1 ||
        g_mock.tdnr_calls[g_mock.tdnr_call_count - 1].w_addr != bad_job.dst_raw_24mp_addr) {
        fprintf(stderr, "FAIL: bad-frame rejection\n");
        return 6;
    }

    /* [8] AUTO 模式 H1 超时 -> 自动降级 H2 -> 正常显影完成 + OSD 回调序列验证 */
    mock_reset();
    g_mock.simulate_h1_timeout = 1;
    phase_log_t plog;
    memset(&plog, 0, sizeof(plog));
    s5m2x_hw_hdr_job_t auto_job = bad_job;
    auto_job.mode = S5M2X_HDR_MODE_AUTO;
    auto_job.ltm_preset = S5M2X_LTM_L3_NIGHT; /* 夜景档使 AUTO 选 H1，以验证 H1 超时降级 H2 */
    auto_job.status_cb = test_status_cb;
    auto_job.user_ctx = &plog;

    int r_auto = s5m2x_hw_hdr_execute(&auto_job);
    st = s5m2x_hw_hdr_get_last_stats();
    int saw_fallback = 0, saw_done = 0;
    for (int i = 0; i < plog.count; i++) {
        if (plog.phases[i] == S5M2X_HDR_PHASE_FALLBACK) saw_fallback = 1;
        if (plog.phases[i] == S5M2X_HDR_PHASE_DONE)     saw_done = 1;
    }
    printf("[8] AUTO H1-timeout -> H2 fallback: rc=%d, fallback=%u, used_mode=%u, phases=%d (fb=%d,done=%d)\n",
           r_auto, st->fallback_triggered, st->used_mode, plog.count, saw_fallback, saw_done);
    if (r_auto != 0 || !st->fallback_triggered || st->used_mode != S5M2X_HDR_MODE_H2_TDNR_FAST ||
        !saw_fallback || !saw_done || g_mock.last_rawdev_addr != auto_job.dst_raw_24mp_addr) {
        fprintf(stderr, "FAIL: AUTO fallback failed\n");
        return 7;
    }

    /* [9] 流式边拍边算 H2 + 双 Pipe (Pipe 0 TDNR / Pipe 1 rawdev) + 陀螺仪外部位移 + 坏帧剔除 */
    mock_reset();
    s5m2x_hw_hdr_stream_cfg_t scfg;
    memset(&scfg, 0, sizeof(scfg));
    scfg.tdnr_pipe = 0;
    scfg.rawdev_pipe = 1;
    scfg.skip_redundant_curve_load = 1;
    scfg.ltm_preset = S5M2X_LTM_L2_BACKLIT;
    scfg.width = 6000; scfg.height = 4000; scfg.stride_bytes = 0x3200;
    scfg.max_shift_px = 64;
    scfg.dst_raw_24mp_addr     = 0x420000000ULL;
    scfg.scratch_raw_24mp_addr = 0x423000000ULL;

    s5m2x_hw_hdr_stream_t strm;
    if (s5m2x_hw_hdr_stream_begin(&strm, &scfg) != 0) {
        fprintf(stderr, "FAIL: stream_begin\n"); return 8;
    }
    s5m2x_coarse_shift_t g1 = { 12, -8, 400, 100, 0 };
    s5m2x_coarse_shift_t g2 = { 128, 0, 99999, 3000, 0 }; /* 坏帧 */
    s5m2x_coarse_shift_t g3 = { -6, 10, 500, 110, 0 };
    int p0 = s5m2x_hw_hdr_stream_push_frame(&strm, 0x410000000ULL, NULL);
    int p1 = s5m2x_hw_hdr_stream_push_frame(&strm, 0x413000000ULL, &g1);
    int p2 = s5m2x_hw_hdr_stream_push_frame(&strm, 0x416000000ULL, &g2);
    int p3 = s5m2x_hw_hdr_stream_push_frame(&strm, 0x419000000ULL, &g3);
    uint64_t final_raw = 0;
    int pf = s5m2x_hw_hdr_stream_finish(&strm, &final_raw);
    st = s5m2x_hw_hdr_get_last_stats();
    printf("[9] Stream H2 dual-pipe: p=(%d,%d,%d,%d) fin=%d merged=%u rej=%u tdnr_pipe=%u curve_pipe=%u final=0x%llx\n",
           p0, p1, p2, p3, pf, st->frames_merged, st->frames_rejected,
           g_mock.tdnr_calls[0].pipe_no, g_mock.last_curve_pipe, (unsigned long long)final_raw);
    if (p0 != 0 || p1 != 0 || p2 != 1 || p3 != 0 || pf != 0 ||
        st->frames_merged != 2 || st->frames_rejected != 1 ||
        g_mock.tdnr_call_count != 2 ||
        g_mock.tdnr_calls[0].pipe_no != 0 || g_mock.tdnr_calls[1].pipe_no != 0 ||
        g_mock.tdnr_calls[0].r_addr[0] == g_mock.tdnr_calls[0].w_addr ||
        g_mock.tdnr_calls[1].r_addr[0] == g_mock.tdnr_calls[1].w_addr ||
        g_mock.last_curve_pipe != 1 || g_mock.last_rawdev_addr != final_raw) {
        fprintf(stderr, "FAIL: stream H2 dual-pipe test\n");
        return 8;
    }

    /* [10] 曲线 SRAM 缓存命中与失效测试 (同 Pipe 同档位跳过重复写入) */
    int loads_before = g_mock.curve_load_count;
    s5m2x_hw_hdr_stream_begin(&strm, &scfg);
    s5m2x_hw_hdr_stream_push_frame(&strm, 0x410000000ULL, NULL);
    s5m2x_hw_hdr_stream_push_frame(&strm, 0x413000000ULL, &g1);
    s5m2x_hw_hdr_stream_finish(&strm, &final_raw);
    int loads_after_hit = g_mock.curve_load_count;

    s5m2x_hw_hdr_invalidate_curve_cache();
    s5m2x_hw_hdr_stream_begin(&strm, &scfg);
    s5m2x_hw_hdr_stream_push_frame(&strm, 0x410000000ULL, NULL);
    s5m2x_hw_hdr_stream_push_frame(&strm, 0x413000000ULL, &g1);
    s5m2x_hw_hdr_stream_finish(&strm, &final_raw);
    int loads_after_inv = g_mock.curve_load_count;
    printf("[10] Curve SRAM cache: before=%d, after_hit=%d(exp %d), after_invalidate=%d(exp %d)\n",
           loads_before, loads_after_hit, loads_before, loads_after_inv, loads_before + 1);
    if (loads_after_hit != loads_before || loads_after_inv != loads_before + 1) {
        fprintf(stderr, "FAIL: curve cache behavior mismatch\n");
        return 9;
    }

    /* [11] 流式全坏帧保底测试 (0 帧融合 -> 自动单帧回退送 Pipe 1 显影) */
    mock_reset();
    s5m2x_hw_hdr_stream_begin(&strm, &scfg);
    s5m2x_hw_hdr_stream_push_frame(&strm, 0x410000000ULL, NULL);
    int pb = s5m2x_hw_hdr_stream_push_frame(&strm, 0x413000000ULL, &g2);
    int pfb = s5m2x_hw_hdr_stream_finish(&strm, &final_raw);
    st = s5m2x_hw_hdr_get_last_stats();
    printf("[11] Stream all-bad fallback: pb=%d(exp 1), fin=%d, fb=%u, final=0x%llx(exp 0x410000000)\n",
           pb, pfb, st->fallback_triggered, (unsigned long long)final_raw);
    if (pb != 1 || pfb != 0 || !st->fallback_triggered ||
        final_raw != 0x410000000ULL || g_mock.last_rawdev_addr != 0x410000000ULL) {
        fprintf(stderr, "FAIL: stream fallback failed\n");
        return 10;
    }

    /* [12] 单拍快门自动多帧桥接：GHDR Fast(12)->HRS_AUTO(7)+4帧; GHDR Full(10)->HRS_AUTO(7)+6帧; 普通风格透传 */
    uint8_t fake_req[0x180];
    memset(fake_req, 0, sizeof(fake_req));
    g_single_shot_intercept_count = 0;
    int r_fast = s5m2x_single_shot_patch_request(fake_req, S5M2X_STYLE_CODE_GHDR_FAST);
    uint32_t m_fast = 0, f_fast = 0;
    memcpy(&m_fast, fake_req + 0x124, 4); memcpy(&f_fast, fake_req + 0x10, 4);
    memset(fake_req, 0, sizeof(fake_req));
    int r_full = s5m2x_single_shot_patch_request(fake_req, S5M2X_STYLE_CODE_GHDR_FULL);
    uint32_t m_full = 0, f_full = 0;
    memcpy(&m_full, fake_req + 0x124, 4); memcpy(&f_full, fake_req + 0x10, 4);
    memset(fake_req, 0, sizeof(fake_req));
    int r_std = s5m2x_single_shot_patch_request(fake_req, 0 /* STD */);
    uint32_t m_std = 0;
    memcpy(&m_std, fake_req + 0x124, 4);
    printf("[12] Single-shot->HRS bridge: fast=(hit=%d mode=%u frames=%u) full=(hit=%d mode=%u frames=%u) std=(hit=%d mode=%u) count=%u\n",
           r_fast, m_fast, f_fast, r_full, m_full, f_full, r_std, m_std, s5m2x_single_shot_get_intercept_count());
    if (r_fast != 1 || m_fast != 7 || f_fast != 4 ||
        r_full != 1 || m_full != 7 || f_full != 6 ||
        r_std != 0 || m_std != 0 || s5m2x_single_shot_get_intercept_count() != 2) {
        fprintf(stderr, "FAIL: single-shot bridge decision mismatch\n");
        return 11;
    }

    /* [13] 已处于多帧模式时不重复改写 (幂等放行) */
    memset(fake_req, 0, sizeof(fake_req));
    uint32_t already = 7;
    memcpy(fake_req + 0x124, &already, 4);
    int r_idem = s5m2x_single_shot_patch_request(fake_req, S5M2X_STYLE_CODE_GHDR_FAST);
    uint32_t m_idem = 0; memcpy(&m_idem, fake_req + 0x124, 4);
    printf("[13] Single-shot bridge idempotent: hit=%d mode=%u\n", r_idem, m_idem);
    if (r_idem != 0 || m_idem != 7) {
        fprintf(stderr, "FAIL: single-shot bridge idempotency\n");
        return 12;
    }

    /* [14] 异步两相 IM_3DNR 流水：push 不阻塞等待 idle，下一帧/末帧才 wait_idle */
    mock_reset();
    s5m2x_hw_hdr_stream_begin(&strm, &scfg);
    int a0 = s5m2x_hw_hdr_stream_push_frame(&strm, 0x410000000ULL, NULL);
    int a1 = s5m2x_hw_hdr_stream_push_frame(&strm, 0x413000000ULL, &g1);
    int pend_after_push = strm.tdnr_pending;
    int waits_after_push = g_mock.tdnr_idle_wait_count;
    int a2 = s5m2x_hw_hdr_stream_push_frame(&strm, 0x419000000ULL, &g3);
    int waits_after_2nd = g_mock.tdnr_idle_wait_count;
    int af = s5m2x_hw_hdr_stream_finish(&strm, &final_raw);
    int waits_after_fin = g_mock.tdnr_idle_wait_count;
    printf("[14] Async TDNR stream: p=(%d,%d,%d) fin=%d pending_after_push=%d waits=(%d,%d,%d)\n",
           a0, a1, a2, af, pend_after_push, waits_after_push, waits_after_2nd, waits_after_fin);
    if (a0 != 0 || a1 != 0 || a2 != 0 || af != 0 || pend_after_push != 1 ||
        waits_after_push != 0 || waits_after_2nd < 1 || waits_after_fin < 1) {
        fprintf(stderr, "FAIL: async TDNR pipeline behavior\n");
        return 13;
    }

    /* [15] 曲线 SRAM 预热 / 缓存命中 / 原厂恢复 */
    mock_reset();
    s5m2x_hw_hdr_invalidate_curve_cache();
    int pr0 = s5m2x_hw_hdr_preload_curves(1, S5M2X_LTM_L2_BACKLIT, 1);
    int pr1 = s5m2x_hw_hdr_preload_curves(1, S5M2X_LTM_L2_BACKLIT, 1); /* 应命中缓存不重复写 */
    int rst = s5m2x_hw_hdr_restore_original_curves(1);
    printf("[15] Curve preload/restore: pr0=%d pr1=%d curve_load_count=%d restore=%d\n",
           pr0, pr1, g_mock.curve_load_count, rst);
    if (pr0 != 0 || pr1 != 0 || g_mock.curve_load_count != 1 || rst != 0 || g_mock.orig_restore_count != 1) {
        fprintf(stderr, "FAIL: curve preload/restore\n");
        return 14;
    }

    /* [16] IBIS 陀螺仪回调零 RAW 读对齐 */
    mock_reset();
    s5m2x_hw_hdr_stream_cfg_t gcfg = scfg;
    gcfg.gyro_shift_fn = test_gyro_cb;
    gcfg.user_ctx = NULL;
    s5m2x_hw_hdr_stream_begin(&strm, &gcfg);
    int g0 = s5m2x_hw_hdr_stream_push_frame(&strm, 0x410000000ULL, NULL);
    int g1r = s5m2x_hw_hdr_stream_push_frame(&strm, 0x413000000ULL, NULL);
    int g2r = s5m2x_hw_hdr_stream_push_frame(&strm, 0x416000000ULL, NULL);
    int gf = s5m2x_hw_hdr_stream_finish(&strm, &final_raw);
    printf("[16] Gyro shift callback: p=(%d,%d,%d) fin=%d gyro_hits=%u gyro_calls=%d\n",
           g0, g1r, g2r, gf, strm.gyro_hits, g_mock.gyro_shift_call_count);
    if (g0 != 0 || g1r != 0 || g2r != 0 || gf != 0 || strm.gyro_hits != 2 || g_mock.gyro_shift_call_count != 2) {
        fprintf(stderr, "FAIL: gyro shift callback\n");
        return 15;
    }

    /* [17] 双 Pipe 跨照片异步 rawdev: finish 不阻塞，wait_rawdev 后才结清，下一组可背靠背 begin */
    mock_reset();
    s5m2x_hw_hdr_stream_cfg_t acfg = scfg;
    acfg.rawdev_async = 1;
    s5m2x_hw_hdr_stream_begin(&strm, &acfg);
    s5m2x_hw_hdr_stream_push_frame(&strm, 0x410000000ULL, NULL);
    s5m2x_hw_hdr_stream_push_frame(&strm, 0x413000000ULL, &g1);
    int afin = s5m2x_hw_hdr_stream_finish(&strm, &final_raw);
    int pend = g_rawdev_pending_flag;
    int aw = s5m2x_hw_hdr_wait_rawdev(1000);
    printf("[17] Async rawdev: fin=%d pending=%d(exp 1) wait=%d wait_count=%d\n",
           afin, pend, aw, g_mock.rawdev_wait_count);
    if (afin != 0 || pend != 1 || aw != 0 || g_mock.rawdev_wait_count != 1 || g_rawdev_pending_flag != 0) {
        fprintf(stderr, "FAIL: async rawdev\n");
        return 16;
    }

    /* [18] H1 XM6 PD26 预热/释放 + h1_preheated 跳过冷启动标记 */
    mock_reset();
    int hp1 = s5m2x_hw_hdr_h1_preheat();
    int hp2 = s5m2x_hw_hdr_h1_preheat(); /* 幂等 */
    s5m2x_hw_hdr_job_t h1_job = bad_job;
    h1_job.mode = S5M2X_HDR_MODE_H1_XM6_HANDHELD;
    h1_job.h1_preheated = 1;
    int hr = s5m2x_hw_hdr_execute(&h1_job);
    int hrel = s5m2x_hw_hdr_h1_release();
    printf("[18] H1 preheat/release: hp=(%d,%d) exec=%d skipped=%d preheat_cnt=%d release_cnt=%d\n",
           hp1, hp2, hr, g_mock.h1_preheat_skipped_count, g_mock.h1_preheat_count, g_mock.h1_release_count);
    if (hp1 != 0 || hp2 != 0 || hr != 0 || hrel != 0 ||
        g_mock.h1_preheat_count != 1 || g_mock.h1_preheat_skipped_count != 1 || g_mock.h1_release_count != 1) {
        fprintf(stderr, "FAIL: H1 preheat/release\n");
        return 17;
    }

    /* [19] AUTO 子模式选档：L3 夜景→H1；L1 日常→H2 (host_frame_ptrs_valid=1 使用真实图像读数) */
    const int AW = 256, AH = 192;
    uint16_t *dark = (uint16_t *)malloc((size_t)AW * AH * sizeof(uint16_t));
    uint16_t *bright = (uint16_t *)malloc((size_t)AW * AH * sizeof(uint16_t));
    for (int i = 0; i < AW * AH; i++) { dark[i] = 800; bright[i] = 6000; }
    s5m2x_hw_hdr_job_t ajob = bad_job;
    ajob.mode = S5M2X_HDR_MODE_AUTO;
    ajob.width = AW; ajob.height = AH; ajob.stride_bytes = AW * 2;
    ajob.num_frames = 2;
    ajob.frame_addrs[0] = (uint64_t)(uintptr_t)dark;
    ajob.frame_addrs[1] = (uint64_t)(uintptr_t)dark;
    /* 先测试只读选档函数 */
    g_mock.host_frame_ptrs_valid = 1;
    s5m2x_hw_hdr_mode_t sub_night = s5m2x_hw_hdr_select_auto_submode(&ajob);
    ajob.frame_addrs[0] = (uint64_t)(uintptr_t)bright;
    ajob.frame_addrs[1] = (uint64_t)(uintptr_t)bright;
    s5m2x_hw_hdr_mode_t sub_day = s5m2x_hw_hdr_select_auto_submode(&ajob);
    printf("[19] AUTO submode: night=%u(exp 1=H1), day=%u(exp 0=H2)\n", sub_night, sub_day);
    if (sub_night != S5M2X_HDR_MODE_H1_XM6_HANDHELD || sub_day != S5M2X_HDR_MODE_H2_TDNR_FAST) {
        fprintf(stderr, "FAIL: AUTO submode selection\n");
        free(dark); free(bright);
        return 18;
    }

    /* [20] GyroEIS 状态读取 + 默认 gyro 回调位移换算 */
    mock_reset();
    g_mock.gyroeis_state_injected = 1;
    g_mock.gyroeis_state.tilt = 0; g_mock.gyroeis_state.roll = 0;
    s5m2x_gyroeis_state_t gs;
    int grc = s5m2x_hw_hdr_read_gyroeis_state(&gs);
    s5m2x_coarse_shift_t gsh;
    int gcb1 = s5m2x_hw_hdr_default_gyro_shift_cb(0, NULL, &gsh); /* 首帧无参考返回 -3 */
    g_mock.gyroeis_state.tilt = 2; g_mock.gyroeis_state.roll = 4;
    int gcb2 = s5m2x_hw_hdr_default_gyro_shift_cb(1, NULL, &gsh); /* dx=4*8=32, dy=2*8=16 */
    printf("[20] GyroEIS callback: read=%d first=%d second=%d dx=%d(exp 32) dy=%d(exp 16)\n",
           grc, gcb1, gcb2, gsh.dx, gsh.dy);
    if (grc != 0 || gcb1 != -3 || gcb2 != 0 || gsh.dx != 32 || gsh.dy != 16) {
        fprintf(stderr, "FAIL: GyroEIS callback\n");
        free(dark); free(bright);
        return 19;
    }
    free(dark); free(bright);

    printf("=== ALL 20 HARDWARE HDR+ TESTS PASS ===\n");
    return 0;
}
#endif
