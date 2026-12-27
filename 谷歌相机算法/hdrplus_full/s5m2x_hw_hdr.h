/*
 * s5m2x_hw_hdr.h — Panasonic LUMIX DC-S5M2X (MC8223X, V2.7) 纯硬件 ~1s Google HDR+ 调度层
 *
 * 目标：将 24MP 4~6 帧欠曝连拍的后台合成 + 色调映射 + 显影压缩至 <= 1 秒：
 *   - 方案 H1 (高质量手持档, ~0.6-1.2s): CEVA-XM6 DSP (hireso_shot_mid 0x6EEE30, Lightweight+SmallRaw 24MP)
 *                                        + 硬件 LTM/R2Y (0x16A40000 / 0x16B00000) + rawdev (0x849C10)
 *   - 方案 H2 (极速抓拍档,   ~0.25-0.45s): 16x 粗位移估计 (~5ms) + 硬件 Bayer TDNR (0x162C0000)
 *                                        + 硬件 LTM/R2Y + rawdev (0x849C10)
 *
 * 所有地址与结构体偏移均基于 V2.7 compress_pr_app.bin (BASE_VA = 0x11CA36000)
 * 及 443-S5M2X_V27_交付包 指令级静态直证。
 */
#ifndef S5M2X_HW_HDR_H
#define S5M2X_HW_HDR_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * 1. S5M2X V2.7 RTOS 固件函数入口与 MMIO 基址 (BASE_VA = 0x11CA36000)
 * ============================================================================ */
#define S5M2X_APP_BASE_VA            0x11CA36000ULL

/* CEVA-XM6 高像素/多帧 RAW 融合引擎 (hireso_shot_mid.c / hireso_shot_mid_ddw_V11.c) */
#define S5M2X_FN_HIRESO_SHOT_MID     (S5M2X_APP_BASE_VA + 0x06EEE30ULL) /* cmd=0: x0=ipu_in*, x1=cb */
#define S5M2X_FN_HRS_BUILD_IPU_IN    (S5M2X_APP_BASE_VA + 0x08A4300ULL) /* 原生 ipu_in 装配器 */
#define S5M2X_FN_HRS_TUNE_TABLE      (S5M2X_APP_BASE_VA + 0x0995580ULL) /* 0x268B 调优表查询 */

/* 硬件 ISP 离线 RAW 显影与曲线装载器 (V2.7 序言与参数个数直证) */
#define S5M2X_FN_RAWDEV_SUBMIT_YC    (S5M2X_APP_BASE_VA + 0x0849C10ULL) /* int(req*, cb_pair*) 离线 RAW->JPEG (~0.1s) */
#define S5M2X_FN_LTM_SET_DEKNEE      (S5M2X_APP_BASE_VA + 0x107AF00ULL) /* int(u8 pipe, u8 bank, const u16 *t257) -> 0x16A48000 */
#define S5M2X_FN_LTM_SET_KNEE        (S5M2X_APP_BASE_VA + 0x107B170ULL) /* int(u8 pipe, u8 bank, const u16 *t257) -> 0x16A49000 */
#define S5M2X_FN_R2Y_LOAD_CURVE      (S5M2X_APP_BASE_VA + 0x10AD4A0ULL) /* int(u8 pipe, u8 ch(0..2), const u16 *t257) -> 0x16B6A000 */

/* 硬件 TDNR 底层 IM_3DNR 驱动入口 (V2.7 指令级静态直证) */
#define S5M2X_FN_IM_3DNR_START            (S5M2X_APP_BASE_VA + 0x1047730ULL) /* int(u8 pipe_no) */
#define S5M2X_FN_IM_3DNR_GET_TDNRTRG      (S5M2X_APP_BASE_VA + 0x1047C30ULL) /* int(u8 pipe_no, u8 *trg) */
#define S5M2X_FN_IM_3DNR_SET_SHIFT        (S5M2X_APP_BASE_VA + 0x1048270ULL) /* int(u8 pipe_no, const s5m2x_tdnr_shift_t *) */
#define S5M2X_FN_IM_3DNR_SET_TDNRR_ADDR   (S5M2X_APP_BASE_VA + 0x10488D0ULL) /* int(u8 pipe_no, const s5m2x_tdnr_r_addr_t *) */
#define S5M2X_FN_IM_3DNR_SET_TDNRR_GHSIZE (S5M2X_APP_BASE_VA + 0x10489D0ULL) /* int(u8 pipe_no, const s5m2x_tdnr_r_ghsize_t *) */
#define S5M2X_FN_IM_3DNR_SET_TDNRW_ADDR   (S5M2X_APP_BASE_VA + 0x1048AE0ULL) /* int(u8 pipe_no, const s5m2x_tdnr_w_addr_t *) */
#define S5M2X_FN_IM_3DNR_SET_TDNRW_GHSIZE (S5M2X_APP_BASE_VA + 0x1048BC0ULL) /* int(u8 pipe_no, const s5m2x_tdnr_w_ghsize_t *) */

#define S5M2X_TDNR_TRG_RUNNING            1U
#define S5M2X_TDNR_TRG_IDLE               2U

/* 主 ISP MMIO 与表 RAM 基址 (443 交付包直证) */
#define S5M2X_MMIO_B2B_BASE          0x16200000UL
#define S5M2X_MMIO_B2R_BASE          0x16220000UL
#define S5M2X_MMIO_LTM_BASE          0x16240000UL
#define S5M2X_MMIO_TDNR_BASE         0x162C0000UL
#define S5M2X_MMIO_R2Y_BASE          0x16300000UL
#define S5M2X_MMIO_CNR_BASE          0x16400000UL
#define S5M2X_MMIO_LTM_RAM_BASE      0x16A40000UL
#define S5M2X_MMIO_R2Y_LUT_RAM_BASE  0x16B00000UL

/* ============================================================================
 * 2. CEVA-XM6 hireso_shot_mid 输入结构体 (sizeof == 0x940 = 2368 B)
 * ============================================================================ */
typedef struct __attribute__((packed)) {
    uint16_t unInputRawWidth;          /* +0x00: 有效宽度 (去左右 margin) */
    uint16_t unInputRawheight;         /* +0x02: 有效高度 (去上下 margin) */
    uint16_t unInputRawMarginTop;      /* +0x04 */
    uint16_t unInputRawMarginBottom;   /* +0x06 */
    uint16_t unInputRawMarginLeft;     /* +0x08 */
    uint16_t unInputRawMarginRight;    /* +0x0A */
    uint16_t unInputRawLineoffset;     /* +0x0C: 行跨度 (字节) */
    uint16_t _pad0e;                   /* +0x0E */

    uint64_t ulInputRawAdr[16];        /* +0x10..+0x88: 最多 16 帧 RAW 地址 */

    uint16_t unOutputRawAlign;         /* +0x90: 0x80 或 0x200 */
    uint16_t unOutputWbmAlign;         /* +0x92 */
    uint32_t _pad94;                   /* +0x94 */
    uint64_t ulOutputRawAdr;           /* +0x98: 96MP 输出 (H1 传 0 跳过超分) */
    uint64_t ulOutputWbmAdr;           /* +0xA0: 权重图输出 (传 0 关闭) */
    uint16_t unOutputWbmCutW;          /* +0xA8 */
    uint16_t unOutputWbmCutH;          /* +0xAA */
    uint16_t unOutputSmallRawAlign;    /* +0xAC: 0x80 或 0x200 */
    uint16_t unOutputSmallWbmAlign;    /* +0xAE */
    uint64_t ulOutputSmallRawAdr;      /* +0xB0: 24MP 合成 RAW 输出地址 */
    uint64_t ulOutputSmallWbmAdr;      /* +0xB8: 0 */

    uint8_t  ucMoveCorrectionSW;       /* +0xC0: 1 = 动体去鬼影 (Mode 2) */
    uint8_t  ucHandHeldModeSW;         /* +0xC1: 1 = 手持 3 级块匹配+旋转+亚像素 */
    uint8_t  ucLightweightModeSW;      /* +0xC2: 1 = 轻量模式 (XM6 预留开关) */
    uint8_t  ucProcessNo;              /* +0xC3: 0 (实机可枚举 0/1/2) */

    uint16_t ob_and_wb[6];             /* +0xC4..+0xCE: OB R/G/B + WB Gain R/G/B */
    uint8_t  ucBayeArray;              /* +0xD0: Bayer 排列 */
    uint8_t  _tune_head[0x4B];         /* +0xD1..+0x11B: SV/BM/Lmdet 调优参数 */
    uint8_t  ucCompositeFrame;         /* +0x11C: 实际合成帧数 (4 或 6) */
    uint8_t  _tune_tail[0x823];        /* +0x11D..+0x93F: 其余块匹配与混合参数 */
} s5m2x_hrs_ipu_in_t;

_Static_assert(sizeof(s5m2x_hrs_ipu_in_t) == 0x940, "s5m2x_hrs_ipu_in_t size must be 0x940");
_Static_assert(offsetof(s5m2x_hrs_ipu_in_t, ulInputRawAdr) == 0x10, "ulInputRawAdr offset");
_Static_assert(offsetof(s5m2x_hrs_ipu_in_t, ulOutputRawAdr) == 0x98, "ulOutputRawAdr offset");
_Static_assert(offsetof(s5m2x_hrs_ipu_in_t, ulOutputSmallRawAdr) == 0xB0, "ulOutputSmallRawAdr offset");
_Static_assert(offsetof(s5m2x_hrs_ipu_in_t, ucMoveCorrectionSW) == 0xC0, "ucMoveCorrectionSW offset");
_Static_assert(offsetof(s5m2x_hrs_ipu_in_t, ucLightweightModeSW) == 0xC2, "ucLightweightModeSW offset");
_Static_assert(offsetof(s5m2x_hrs_ipu_in_t, ucBayeArray) == 0xD0, "ucBayeArray offset");
_Static_assert(offsetof(s5m2x_hrs_ipu_in_t, ucCompositeFrame) == 0x11C, "ucCompositeFrame offset");

/* ============================================================================
 * 3. 离线硬件 RAW 显影请求结构体 (rawdev_submit_get_yc @ 0x849C10, 0x1E0 B)
 * ============================================================================ */
typedef struct __attribute__((packed)) {
    uint32_t input_mode;               /* +0x00: 2 = 线性 16-bit DRAM Bayer */
    uint32_t _rsv04[3];                /* +0x04..+0x0F */
    uint64_t raw_buf_addr;             /* +0x10: 合成后的 24MP Bayer RAW 地址 */
    uint8_t  _rsv18[0x140];            /* +0x18..+0x157: 显影/风格/色彩上下文 */
    uint32_t stride_bytes;             /* +0x158: 行跨度 (如 0x3200 = 12800 B) */
    uint32_t width;                    /* +0x15C: 6000 */
    uint32_t height;                   /* +0x160: 4000 */
    uint8_t  _rsv164[0x7C];            /* +0x164..+0x1DF */
} s5m2x_rawdev_req_t;

typedef struct {
    void (*cb)(void *ctx);             /* +0x00: 显影完成回调 (对应 0x849C44 ldr x0, [x20]) */
    void *ctx;                         /* +0x08: 回调上下文   (对应 0x849C4C ldr x0, [x20, #8]) */
} s5m2x_rawdev_cb_pair_t;

_Static_assert(sizeof(s5m2x_rawdev_req_t) == 0x1E0, "s5m2x_rawdev_req_t size must be 0x1E0");
_Static_assert(sizeof(s5m2x_rawdev_cb_pair_t) == 16, "s5m2x_rawdev_cb_pair_t size must be 16");
_Static_assert(offsetof(s5m2x_rawdev_req_t, raw_buf_addr) == 0x10, "raw_buf_addr offset");
_Static_assert(offsetof(s5m2x_rawdev_req_t, stride_bytes) == 0x158, "stride_bytes offset");
_Static_assert(offsetof(s5m2x_rawdev_req_t, width) == 0x15C, "width offset");
_Static_assert(offsetof(s5m2x_rawdev_req_t, height) == 0x160, "height offset");

/* ============================================================================
 * 4. 硬件 HDR+ 调度模式、LTM 预设、回调与高层接口
 * ============================================================================ */
typedef enum {
    S5M2X_HDR_MODE_H2_TDNR_FAST    = 0, /* 0.25~0.45s: 硬件 Bayer TDNR + 粗位移补偿 */
    S5M2X_HDR_MODE_H1_XM6_HANDHELD = 1, /* 0.60~1.20s: CEVA-XM6 Lightweight + SmallRaw */
    S5M2X_HDR_MODE_AUTO            = 2, /* 优先 H1，超时/失败自动降级 H2 -> 单帧显影 */
} s5m2x_hw_hdr_mode_t;

typedef enum {
    S5M2X_LTM_L1_DAILY   = 0, /* -1.0 EV, G=2.5 */
    S5M2X_LTM_L2_BACKLIT = 1, /* -2.0 EV, G=4.5 */
    S5M2X_LTM_L3_NIGHT   = 2, /* -2.6 EV, G=7.0 */
    S5M2X_LTM_AUTO       = 3, /* 由 16x 下采样参考帧亮度统计自动选择 L1/L2/L3 */
} s5m2x_ltm_preset_t;

typedef enum {
    S5M2X_HDR_PHASE_START        = 0,
    S5M2X_HDR_PHASE_ALIGN_MERGE  = 1,
    S5M2X_HDR_PHASE_CURVE_LOAD   = 2,
    S5M2X_HDR_PHASE_RAWDEV       = 3,
    S5M2X_HDR_PHASE_FALLBACK     = 4,
    S5M2X_HDR_PHASE_DONE         = 5,
    S5M2X_HDR_PHASE_ERROR        = 6,
} s5m2x_hdr_phase_t;

typedef void (*s5m2x_hdr_status_cb_t)(s5m2x_hdr_phase_t phase, int detail, void *user_ctx);
/* 可选 RTOS 等待回调 (如信号量/事件标志)；返回 0 表示已置位，非 0 表示超时或错误 */
typedef int  (*s5m2x_hdr_wait_fn_t)(volatile int *done_flag, uint32_t timeout_ms, void *user_ctx);

typedef struct {
    uint16_t deknee_257[257]; /* 0..16383 (514 B) */
    uint16_t knee_257[257];   /* 0..4095  (514 B) */
    uint16_t r2y_257[257];    /* 0..1023  (514 B) */
} s5m2x_isp_curve_pack_t;

/* 硬件 TDNR IM_3DNR_* 参数结构体 (与 0x1048270 / 0x10488D0 / 0x10489D0 / 0x1048AE0 / 0x1048BC0 对齐) */
typedef struct {
    int16_t h_shift; /* +0x00: 13-bit 水平位移 -> SHIFT[12:0] (+0x4C) */
    int16_t v_shift; /* +0x02: 13-bit 垂直位移 -> SHIFT[28:16] (+0x4C) */
} s5m2x_tdnr_shift_t;

typedef struct {
    uint64_t addr[5]; /* +0x00..+0x20 -> TDNRR_ADDR[0..4] (+0x100..+0x120) */
} s5m2x_tdnr_r_addr_t;

typedef struct {
    uint16_t ghsize[5]; /* +0x00..+0x08 -> TDNRR_GHSIZE[0..2] (+0x140..+0x148) */
} s5m2x_tdnr_r_ghsize_t;

typedef struct {
    uint64_t addr[3]; /* +0x00..+0x10 -> TDNRW_ADDR[0..2] (+0x160..+0x170) */
} s5m2x_tdnr_w_addr_t;

typedef struct {
    uint16_t ghsize[3]; /* +0x00..+0x04 -> TDNRW_GHSIZE[0..1] (+0x180..+0x184) */
} s5m2x_tdnr_w_ghsize_t;

_Static_assert(sizeof(s5m2x_tdnr_shift_t) == 4, "s5m2x_tdnr_shift_t size must be 4");
_Static_assert(sizeof(s5m2x_tdnr_r_addr_t) == 40, "s5m2x_tdnr_r_addr_t size must be 40");
_Static_assert(sizeof(s5m2x_tdnr_r_ghsize_t) == 10, "s5m2x_tdnr_r_ghsize_t size must be 10");
_Static_assert(sizeof(s5m2x_tdnr_w_addr_t) == 24, "s5m2x_tdnr_w_addr_t size must be 24");
_Static_assert(sizeof(s5m2x_tdnr_w_ghsize_t) == 6, "s5m2x_tdnr_w_ghsize_t size must be 6");

typedef struct {
    s5m2x_hw_hdr_mode_t mode;
    s5m2x_ltm_preset_t  ltm_preset;
    uint16_t width;
    uint16_t height;
    uint16_t stride_bytes;
    uint8_t  bayer_pattern;
    uint8_t  num_frames;            /* 2..16 帧 (推荐 4..6) */
    uint8_t  pipe_no;               /* ISP pipe 编号 (0 或 1, 默认 0) */
    uint8_t  enable_lucky_ref;      /* 1 = H2 融合前按 16x 梯度选最锐参考帧 */
    uint8_t  enable_fallback;       /* 1 = H1/H2 失败时允许自动降级至下一级/单帧 */
    uint8_t  h1_preheated;          /* 1 = 跳过 PD26 上电/固件加载冷启动 (已调用 preheat) */
    uint16_t max_shift_px;          /* H2 允许的最大全局位移 (0 = 默认 64px) */
    uint32_t max_sad_per_sample;    /* H2 坏帧平均 SAD 阈值 (0 = 默认 1800, 14-bit) */
    uint32_t h1_timeout_ms;         /* H1 DSP 完成等待超时 (0 = 默认 3000ms) */
    uint64_t frame_addrs[16];       /* 欠曝连拍 RAW 缓冲区地址 */
    uint64_t dst_raw_24mp_addr;     /* 24MP 合成输出 RAW 缓冲区地址 */
    uint64_t scratch_raw_24mp_addr; /* 可选：H2 多帧乒乓缓冲地址 (num_frames > 2 推荐提供) */
    const s5m2x_isp_curve_pack_t *curves;            /* NULL 时自动使用内置 L1/L2/L3 曲线 */
    const s5m2x_hrs_ipu_in_t     *base_hrs_template; /* 可选：由 0x8A4300 预填的基准模板 */
    s5m2x_hdr_wait_fn_t           wait_fn;           /* 可选：RTOS 信号量/事件等待钩子 */
    s5m2x_hdr_status_cb_t         status_cb;         /* 可选：OSD 状态阶段回调 */
    void                         *user_ctx;          /* 透传给 wait_fn / status_cb */
} s5m2x_hw_hdr_job_t;

typedef struct {
    int16_t  dx;             /* 全局水平位移 (全分辨率像素, 偶数对齐 Bayer) */
    int16_t  dy;             /* 全局垂直位移 (全分辨率像素, 偶数对齐 Bayer) */
    uint32_t sad;            /* 累积 SAD */
    uint16_t sad_per_sample; /* 单采样点平均 SAD (14-bit 刻度, 用于坏帧剔除) */
    uint16_t _rsv;
} s5m2x_coarse_shift_t;

typedef struct {
    uint8_t used_mode;           /* 实际生效模式 (s5m2x_hw_hdr_mode_t) */
    uint8_t selected_ltm_preset; /* 实际选用的 LTM 档位 (L1/L2/L3) */
    uint8_t ref_frame_idx;       /* H2 选用的参考帧索引 */
    uint8_t frames_merged;       /* H2 实际参与 TDNR 融合的辅帧数 */
    uint8_t frames_rejected;     /* H2 剔除的坏帧数 (位移/SAD 超限) */
    uint8_t fallback_triggered;  /* 1 = 触发了 H1->H2 或单帧降级 */
} s5m2x_hw_hdr_stats_t;

/* 获取内置已验证 257x u16 硬件 ISP 曲线包 (L1/L2/L3) */
const s5m2x_isp_curve_pack_t *s5m2x_hw_hdr_get_builtin_curves(s5m2x_ltm_preset_t preset);

/* 基于 16x 下采样参考帧 14-bit 亮度统计自动选择 L1/L2/L3 预设 */
s5m2x_ltm_preset_t s5m2x_hw_hdr_select_ltm_preset(
    const uint16_t *ref_bayer,
    int width,
    int height,
    int stride_pixels
);

/* Lucky Frame: 基于 16x 下采样中心 ROI 梯度能量选最锐参考帧索引 */
int s5m2x_hw_hdr_select_ref_frame(
    const uint64_t *frame_addrs,
    uint8_t num_frames,
    int width,
    int height,
    int stride_pixels
);

/* 16x 下采样全局平移估计 (给方案 H2 IM_3DNR_Set_Shift 使用, A53 上约 3~5ms/帧) */
int s5m2x_hw_hdr_estimate_shift(
    const uint16_t *ref_bayer,
    const uint16_t *alt_bayer,
    int width,
    int height,
    int stride_pixels,
    int max_shift_px,
    s5m2x_coarse_shift_t *out_shift
);

/* 装载 Google HDR+ 257x u16 曲线表到 S5M2X 硬件 LTM + R2Y */
int s5m2x_hw_hdr_load_isp_curves(uint8_t pipe_no, const s5m2x_isp_curve_pack_t *curves);

/* 清空曲线 SRAM 缓存 (ISP 复位/休眠唤醒后调用) */
void s5m2x_hw_hdr_invalidate_curve_cache(void);

/* 执行方案 H1 (CEVA-XM6 24MP 轻量合成 + 硬件显影) */
int s5m2x_hw_hdr_run_h1_xm6(const s5m2x_hw_hdr_job_t *job);

/* 执行方案 H2 (粗位移估计 + 坏帧剔除 + 硬件 Bayer TDNR 多帧融合 + 硬件显影) */
int s5m2x_hw_hdr_run_h2_tdnr(const s5m2x_hw_hdr_job_t *job);

/* 统一入口 (支持 H1 / H2 / AUTO 与自动降级) */
int s5m2x_hw_hdr_execute(const s5m2x_hw_hdr_job_t *job);

/* 查询最近一次执行的诊断统计信息 */
const s5m2x_hw_hdr_stats_t *s5m2x_hw_hdr_get_last_stats(void);

/* ============================================================================
 * 5. 流式边拍边算 H2 + 双 ISP Pipe 异步分工接口 (拍完到成片 ~0.15~0.20s)
 *    - tdnr_pipe   (默认 Pipe 0): 连拍落内存即逐帧触发 IM_3DNR 乒乓融合
 *    - rawdev_pipe (默认 Pipe 1): 末帧完成后在独立 Pipe 装载 LTM/R2Y 并显影，
 *                                 使下一组连拍可立刻复用 Pipe 0 零等待接力
 * ============================================================================ */
typedef struct {
    uint8_t  tdnr_pipe;                 /* IM_3DNR 融合管线 (0 或 1, 默认 0) */
    uint8_t  rawdev_pipe;               /* LTM/R2Y + rawdev 显影管线 (0 或 1, 推荐 1) */
    uint8_t  skip_redundant_curve_load; /* 1 = 同 Pipe 同曲线包命中缓存时跳过重复写 SRAM */
    uint8_t  rawdev_async;              /* 1 = finish 提交 rawdev 后立即返回，下组连拍背靠背 */
    s5m2x_ltm_preset_t ltm_preset;      /* L1 / L2 / L3 / AUTO (AUTO 在第 0 帧即完成分类) */
    uint16_t width;
    uint16_t height;
    uint16_t stride_bytes;
    uint16_t max_shift_px;              /* 0 = 默认 64px */
    uint32_t max_sad_per_sample;        /* 0 = 默认 1800 */
    uint64_t dst_raw_24mp_addr;         /* 乒乓缓冲 A (24MP RAW) */
    uint64_t scratch_raw_24mp_addr;     /* 乒乓缓冲 B (必须与 A 不同地址) */
    const s5m2x_isp_curve_pack_t *curves; /* NULL 时使用内置曲线 */
    s5m2x_hdr_status_cb_t status_cb;
    void                 *user_ctx;
    /* 可选：IBIS 陀螺仪 / ISP 运动统计粗位移回调 (返回 0 表示有效)，
     * 若 stream_push_frame 未传 ext_shift_opt 则自动调用，实现零 RAW 读取对齐。 */
    int (*gyro_shift_fn)(
        uint64_t frame_addr,
        void *user_ctx,
        s5m2x_coarse_shift_t *out_shift
    );
} s5m2x_hw_hdr_stream_cfg_t;

typedef struct {
    s5m2x_hw_hdr_stream_cfg_t cfg;
    uint8_t  active;
    uint8_t  ref_ds_valid;
    uint8_t  frames_pushed;
    uint8_t  frames_merged;
    uint8_t  frames_rejected;
    uint8_t  chosen_preset;
    uint8_t  tdnr_pending;  /* 1 = 上一轮 IM_3DNR 已 start 但尚未确认 idle */
    uint8_t  rawdev_pending; /* 1 = 上一组照片 rawdev 提交尚未确认完成 (异步模式) */
    uint8_t  gyro_hits;      /* 通过 gyro 回调成功命中外部对齐的帧数 */
    uint8_t  rawdev_pending_pipe;
    uint16_t _pad;
    uint64_t ref_addr;
    uint64_t acc_addr;
} s5m2x_hw_hdr_stream_t;

/* 启动一组流式边拍边算 H2 会话 (零堆分配，状态由调用方持有) */
int s5m2x_hw_hdr_stream_begin(
    s5m2x_hw_hdr_stream_t *st,
    const s5m2x_hw_hdr_stream_cfg_t *cfg
);

/* 每落盘 1 帧连拍 RAW 立即调用:
 *   - 第 0 帧: 锁定参考帧并缓存 16x 下采样图 + LTM_AUTO 亮度分类
 *   - 第 k>=1 帧: 若提供 ext_shift_opt (如 IBIS 陀螺仪位移) 则零 RAW 读直接融合;
 *                 否则仅对新帧做 16x 下采样并与缓存参考帧匹配。
 * 返回: 0 = 融合/参考帧成功; 1 = 该帧判定为坏帧已安全剔除; <0 = 错误码 */
int s5m2x_hw_hdr_stream_push_frame(
    s5m2x_hw_hdr_stream_t *st,
    uint64_t frame_addr,
    const s5m2x_coarse_shift_t *ext_shift_opt
);

/* 结束连拍并在 rawdev_pipe 上执行曲线装载(带缓存)与离线硬件显影。
 * out_final_raw_addr (可选) 返回最终送入 rawdev 的 24MP RAW 地址。 */
int s5m2x_hw_hdr_stream_finish(
    s5m2x_hw_hdr_stream_t *st,
    uint64_t *out_final_raw_addr
);

/* QEMU / RTOS 扁平 .bin 固定偏移 (+0x0) 导出表头，便于定址注入直接查表调用 */
#define S5M2X_RTOS_ENTRY_MAGIC 0x53354D3258484452ULL /* "S5M2XHDR" */
typedef struct {
    uint64_t magic;
    uint32_t version;
    uint32_t struct_size;
    int (*execute)(const s5m2x_hw_hdr_job_t *job);
    int (*stream_begin)(s5m2x_hw_hdr_stream_t *st, const s5m2x_hw_hdr_stream_cfg_t *cfg);
    int (*stream_push)(s5m2x_hw_hdr_stream_t *st, uint64_t frame_addr, const s5m2x_coarse_shift_t *ext_shift_opt);
    int (*stream_finish)(s5m2x_hw_hdr_stream_t *st, uint64_t *out_final_raw_addr);
    void (*invalidate_curve_cache)(void);
    const s5m2x_hw_hdr_stats_t *(*get_last_stats)(void);
} s5m2x_rtos_entry_table_t;

/* ============================================================================
 * 6. 单拍快门自动多帧（HRS）触发桥接 (V2.7 指令级静态直证)
 *
 * 固件静态链路（compress_pr_app.bin, BASE_VA = 0x11CA36000）：
 *   - 静照前端事件循环 +0x84ee88: ldr w0,[x19,#0x124] 分发拍照模式
 *       mode=0  -> sfw_FrontStill_Main (+0x8c4240)         普通单拍（1 帧）
 *       mode=7  -> +0x8c2080 (HRS 自动多帧前端循环, 帧号 +0xb8, 总帧数 +0x10)
 *       mode=1  -> LiveComposite (+0x8c28d0), mode=2 -> +0x8c7c50 等
 *   - 模式选择器 +0x84ec70: bl +0x8a54d0 -> 读全局运行模式对象 [0x11cf20350]
 *       若 *(u32*)obj ∈ {0x501, 0x502} -> +0x84a500 返回真 -> 写 mode=7 (自动多帧)
 *       (0x8a54d0 是 thunk: bl 0x4ea340 返回 obj 指针, b 0x84a500)
 *   - 单拍请求结构体字段 +0x124 为 capture_mode, +0x10 为目标连拍总帧数(如 4/6)。
 *
 * 桥接器：单拍模式 + PhotoStyle 选中 GHDR Fast(12) / GHDR Full(10) 时，自动改写
 * capture_mode -> 7 (HRS 自动多帧) 并把帧数夹到目标范围；非 GHDR 原样放行。
 * ============================================================================ */
#define S5M2X_STYLE_CODE_GHDR_FULL 10U /* entry[15] (原隐藏槽) */
#define S5M2X_STYLE_CODE_GHDR_FAST 12U /* entry[17] (原隐藏槽) */

#define S5M2X_FN_STILL_MODE_DISPATCH_LOOP   (S5M2X_APP_BASE_VA + 0x084EE88ULL) /* 读 [x19,#0x124] */
#define S5M2X_FN_HRS_MODE_FRONTEND          (S5M2X_APP_BASE_VA + 0x08C2080ULL) /* mode=7 自动多帧前端 */
#define S5M2X_FN_SFW_FRONT_STILL_MAIN       (S5M2X_APP_BASE_VA + 0x08C4240ULL) /* mode=0 普通单拍 */
#define S5M2X_FN_HRS_PREDICATE_THUNK        (S5M2X_APP_BASE_VA + 0x08A54D0ULL) /* 运行模式 0x501/0x502 */
#define S5M2X_FN_RUNMODE_OBJ_GETTER         (S5M2X_APP_BASE_VA + 0x04EA340ULL) /* -> [0x11cf20350] */
#define S5M2X_FN_RUNMODE_IS_HRS             (S5M2X_APP_BASE_VA + 0x084A500ULL) /* obj[0] in {0x501,0x502} */

/* XM6 PD26 预热/冷启动相关固件入口 (V2.7 指令级直证) */
#define S5M2X_FN_PMU_PD_ON                  (S5M2X_APP_BASE_VA + 0x0AF38B0ULL) /* DD_PMU_PD_On(pd) */
#define S5M2X_FN_PMU_PD_OFF                 (S5M2X_APP_BASE_VA + 0x0AF3610ULL) /* DD_PMU_PD_Off(pd) */
#define S5M2X_FN_HRS_LOAD_DSP_FIRMWARE      (S5M2X_APP_BASE_VA + 0x06F0130ULL) /* 从 NAND 搬 hr_c_prog/hr_d_prog/hr_c_ddr */
#define S5M2X_XM6_PD_CH1                    0x1AU                            /* PD26 = DSP-XM6 CH1 */

#define S5M2X_CAPTURE_MODE_SINGLE           0U
#define S5M2X_CAPTURE_MODE_LIVECOMP         1U
#define S5M2X_CAPTURE_MODE_HRS_AUTO         7U

typedef struct {
    uint32_t capture_mode;  /* +0x00: 命中 GHDR 时改写为 7 (HRS_AUTO)；否则保持原值 */
    uint8_t  target_frames; /* +0x04: 自动连拍目标帧数 (夹到 2..8, 默认 4) */
    uint8_t  matched_ghdr;  /* +0x05: 1=命中 GHDR Fast/Full */
    uint8_t  is_fast_tier;  /* +0x06: 1=GHDR Fast(H2), 0=GHDR Full(H1 HRS) */
    uint8_t  _pad;
} s5m2x_single_shot_decision_t;

/* 单拍快门触发决策：输入当前 PhotoStyle 原始 code (0xE27 位置)，输出应走的 capture_mode 与建议帧数 */
s5m2x_single_shot_decision_t s5m2x_single_shot_resolve(uint8_t style_code, uint32_t cur_capture_mode);

/* 在静照请求结构体内就地改写 capture_mode (+0x124) 与目标帧数 (+0x10)，返回 1=已拦截至多帧，0=放行 */
int s5m2x_single_shot_patch_request(void *still_req_base, uint8_t style_code);

/* 根据单拍档位返回本次连拍帧数（GHDR Fast 默认 4 帧，GHDR Full 默认 6 帧） */
uint8_t s5m2x_single_shot_default_frames(uint8_t style_code);

/* 查询已拦截单拍→多帧次数 (诊断用) */
uint32_t s5m2x_single_shot_get_intercept_count(void);

/* 实时 GyroEIS 透视/余量结构体 (V2.7 运行期 VA 0x115D70438) 与读取辅助 */
#define S5M2X_GYROEIS_STATE_VA      0x115D70438ULL
typedef struct {
    int16_t  tilt;          /* +0x00: 俯仰姿态 */
    int16_t  tilt_from_roll;/* +0x02: 横滚耦合俯仰 */
    int16_t  roll;          /* +0x06: 横滚角 */
    int16_t  _rsv08;
    uint16_t surplus[0x1C]; /* +0x20 起: 裁切余量等 */
} s5m2x_gyroeis_state_t;

/* 读取实时 GyroEIS 状态 (RTOS 直接读 VA；主机自测返回注入的 mock 值) */
int s5m2x_hw_hdr_read_gyroeis_state(s5m2x_gyroeis_state_t *out_state);

/* 默认 gyro_shift 回调：按相邻帧 GyroEIS tilt/roll 变化换算粗位移 (dx/dy, 全分辨率像素) */
int s5m2x_hw_hdr_default_gyro_shift_cb(
    uint64_t frame_addr,
    void *user_ctx,
    s5m2x_coarse_shift_t *out_shift
);

/* AUTO 模式子模式选择：
 *   返回 S5M2X_HDR_MODE_H2_TDNR_FAST (日常/逆光，优先流式 TBDR)
 *     或 S5M2X_HDR_MODE_H1_XM6_HANDHELD (夜景 L3 或严格低光，优先 XM6) */
s5m2x_hw_hdr_mode_t s5m2x_hw_hdr_select_auto_submode(const s5m2x_hw_hdr_job_t *job);

/* 等待异步 rawdev 显影完成 (仅 rawdev_async=1 时需要) */
int s5m2x_hw_hdr_wait_rawdev(uint32_t timeout_ms);

/* 提前预热 XM6 CH1 (PD26): 上电并搬运 hr_c/hrs 固件，省 ~80-150ms 冷启动 */
int s5m2x_hw_hdr_h1_preheat(void);
int s5m2x_hw_hdr_h1_release(void);

/* ============================================================================
 * 7. 曲线 SRAM 预热 / 原厂快照恢复 (无重复写入开销，切入/退出 GHDR 零抖动)
 * ============================================================================ */
/* 预加载指定预设曲线到 pipe 的 LTM/R2Y SRAM；若 preserve_original!=0 会先快照原厂表，
 * 可通过 s5m2x_hw_hdr_restore_original_curves(pipe) 一键恢复原厂色调。 */
int s5m2x_hw_hdr_preload_curves(uint8_t pipe_no, s5m2x_ltm_preset_t preset, int preserve_original);

/* 恢复此前快照的原厂 LTM/R2Y 曲线 (切回原厂风格 / 退出拍照界面时调用) */
int s5m2x_hw_hdr_restore_original_curves(uint8_t pipe_no);

/* 查询指定 pipe 是否已安装过 GHDR 曲线 (命中缓存则 stream_finish 跳过写 SRAM) */
int s5m2x_hw_hdr_has_cached_curves(uint8_t pipe_no);

#ifdef __cplusplus
}
#endif
#endif /* S5M2X_HW_HDR_H */
