/* hdrplus.h — 完整版 Google HDR+ C99 引擎（零外部依赖，支持 Mac Native / S5M2X aarch64）
 *
 * 严格按照 Hasinoff et al. (SIGGRAPH Asia 2016) + IPOL 2021 + libgcam_jni.so 参数体系设计：
 *   Stage 1 (align.c)  : Bayer 2x2 灰度 → 4 层金字塔 (1/2/4/4) → 逐 tile L1/L2 块匹配 + 亚像素精修
 *   Stage 2 (merge.c)  : Poisson-Gaussian 噪声模型 → 4 通道 16x16 50% 重叠 2D DFT Pairwise Wiener
 *                        → 频域 Spatial Wiener → Modified Raised-Cosine 窗无缝重建
 *   Stage 3 (finish.c) : 黑电平 → 白平衡 → Malvar-He-Cutler Demosaic → Chroma 去噪 → 色彩矩阵
 *                        → 自动增益 Mertens 拉普拉斯金字塔 LTM → GTM S 曲线 → sRGB Gamma
 *                        → 3 层多尺度高斯 Unsharp Mask 锐化
 *   Stage 4 (io_dng_lut.c): RAW/Burst 读取、16-bit 线性 DNG 写出、PPM 写出、17^3 .cube 3D LUT 导出
 */
#ifndef HDRPLUS_H
#define HDRPLUS_H

#include <stdint.h>
#include <stddef.h>

/* Bayer CFA 模式 (0=RGGB, 1=GRBG, 2=GBRG, 3=BGGR) */
typedef enum {
    CFA_RGGB = 0,
    CFA_GRBG = 1,
    CFA_GBRG = 2,
    CFA_BGGR = 3
} cfa_pattern_t;

/* 机内阶段提示回调（用于在连拍结束、不再需要稳定相机的瞬间立即弹出 OSD 提示） */
typedef enum {
    HDRPLUS_PHASE_CAPTURE_DONE = 0, /* 连拍已落入 DRAM，不再需要稳定相机 -> 触发 SET_OSDMSG */
    HDRPLUS_PHASE_ALIGN_DONE   = 1, /* 逐 tile 对齐完成 */
    HDRPLUS_PHASE_MERGE_DONE   = 2, /* 频域融合完成 */
    HDRPLUS_PHASE_DONE         = 3  /* 全流程完成并落盘 -> 触发 CLEAR_OSDMSG */
} hdrplus_phase_t;

typedef void (*hdrplus_status_cb_t)(hdrplus_phase_t phase, const char *msg, void *user_ctx);

/* Google Ultra HDR (ISO 21496-1 / hdrgm v1.0) 对数增益图 */
typedef struct {
    int width;
    int height;
    uint8_t *data;          /* [width * height] 8-bit 归一化 log2 Gain Map */
    float gain_map_min;     /* log2(min_gain), 通常 0.0 */
    float gain_map_max;     /* log2(max_gain), 如 1.0 ~ 2.585 (+1 ~ +2.6 stops) */
    float gamma;            /* 默认 1.0 */
    float offset_sdr;       /* 默认 1/64 = 0.015625 */
    float offset_hdr;       /* 默认 1/64 = 0.015625 */
    float hdr_capacity_min; /* 默认 0.0 */
    float hdr_capacity_max; /* 默认 = gain_map_max */
} hdrplus_gainmap_t;

/* 对应 libgcam_jni.so 的 RawMergeParams + RawFinishParams */
typedef struct {
    int width;                  /* Bayer 宽度（偶数） */
    int height;                 /* Bayer 高度（偶数） */
    int num_frames;             /* 帧数 */
    int ref_idx;                /* 参考帧索引（0..num_frames-1） */
    cfa_pattern_t cfa;          /* CFA 排列 */

    /* 传感器元数据 */
    float black_level[4];       /* R, Gr, Gb, B 或 [TL, TR, BL, BR] 对应黑电平 */
    float white_level;          /* 白电平（如 1023 / 16383） */
    float wb_gains[3];          /* R, G, B 白平衡乘数（G=1.0） */
    float ccm[9];               /* 3x3 Camera RGB -> Linear sRGB 色彩矩阵（行优先） */
    int iso;                    /* ISO（用于无 NoiseProfile 时的噪声估计） */
    float lambda_s;             /* Poisson 噪声斜率（ADU 域，<=0 时按 ISO 自动算） */
    float lambda_r;             /* Read 噪声方差（ADU 域，<=0 时按 ISO 自动算） */

    /* RawMergeParams */
    int tile_size;              /* 单通道 merge tile 大小（固定 16，对应 Bayer 32x32） */
    float temporal_factor;      /* 时域 Wiener 强度（默认 8.0） */
    float spatial_factor;       /* 空间 Wiener 强度（默认 1.0） */

    /* RawFinishParams */
    float ltm_gain;             /* <=0 为自动搜索（Google auto gain），>0 为指定合成长曝光增益 */
    float gtm_contrast;         /* S 曲线对比度增益（默认 0.075） */
    float sharpen_sigma[3];     /* 默认 {1.0, 2.0, 4.0} */
    float sharpen_amount[3];    /* 默认 {1.0, 0.5, 0.5} */
    float sharpen_thresh[3];    /* 默认 {0.02, 0.04, 0.06} */
    int chroma_denoise_passes;  /* 色度 3x3 保边去噪遍数（默认 2） */
    int do_finish;              /* 1=执行完整 finishing，0=仅 align+merge（省内存/机内 DNG 模式） */
    int num_threads;            /* 并行线程数（默认 1，Mac 可设 8，机内 RTOS 可设 3） */
    int write_ref_finish;       /* 1=额外对参考帧再跑一遍 finishing 作对照（默认 0，省一半 finishing 时间） */
    float frame_ev[64];         /* 每帧曝光偏移 EV（默认全 0.0；如 -3.0 表示短曝 3 档保高光） */
    int superres_scale;         /* 0=关闭(常规 Bayer 合并), 1=1x 真彩多帧去马赛克, 2=2x 手持超分辨率 */
    int use_fp32_fft;           /* 0=默认 ARM64 NEON int16x8_t 定点正变换 FFT; 1=强制 float32x4_t FFT */
    hdrplus_status_cb_t status_cb; /* 可选阶段回调（机内映射 SET_OSDMSG / CLEAR_OSDMSG） */
    void *status_ctx;           /* 回调上下文 */
    hdrplus_gainmap_t *gainmap_out; /* 可选：非空时在 Finishing 中同步生成 Ultra HDR Gain Map */
} hdrplus_params_t;

/* 逐 tile 对齐位移场（单通道灰度坐标，对应 Bayer 像素位移 = 2*dx, 2*dy） */
typedef struct {
    int ntx;                    /* 横向 tile 数（50% 重叠） */
    int nty;                    /* 纵向 tile 数（50% 重叠） */
    int tile_step;              /* 灰度域 tile 步长（默认 8，对应 Bayer 16） */
    int tile_size;              /* 灰度域 tile 大小（默认 16，对应 Bayer 32） */
    int16_t *dx;                /* [num_frames * nty * ntx] 灰度像素级位移（保证 Bayer 相位对齐） */
    int16_t *dy;                /* [num_frames * nty * ntx] */
    float   *sub_dx;            /* [num_frames * nty * ntx] 亚像素级 Bayer 浮点位移 (用于 Super Res Zoom) */
    float   *sub_dy;            /* [num_frames * nty * ntx] */
} align_field_t;

/* 初始化默认参数（对齐 IPOL/Google 2016 论文默认值） */
void hdrplus_default_params(hdrplus_params_t *p);

/* 工具函数：计时（秒） */
double hdrplus_now_s(void);

/* Lucky Imaging: 自动从基准曝光帧中挑选最锐利的一帧作为参考帧 */
int hdrplus_select_ref_frame(const uint16_t *const *frames,
                             const hdrplus_params_t *p);

/* 噪声模型估计：支持 S5M2X 14-bit 双原生 ISO (640/4000) 与 10-bit IPOL 兼容模式 */
void hdrplus_estimate_noise(const hdrplus_params_t *p,
                            float *out_lambda_s,
                            float *out_lambda_r);

/* Stage 1: 多尺度金字塔逐 tile 对齐 */
int hdrplus_align(const uint16_t *const *frames,
                  const hdrplus_params_t *p,
                  align_field_t *out_field);
void hdrplus_align_free(align_field_t *f);

/* Stage 2: 16x16 2D DFT Pairwise Temporal Wiener + Spatial Wiener + Raised-Cosine 合并
 * 支持从内存 frames 数组合并；若 frames==NULL 且 raw_fp!=NULL，则按条带从文件流式读取（极低内存模式）
 */
int hdrplus_merge(const uint16_t *const *frames,
                  const align_field_t *field,
                  const hdrplus_params_t *p,
                  uint16_t *out_merged_bayer);

/* 专供 LiveComposite 流式核的高速单对累加接口（零 uint16 往返量化 + 双实数打包单次 FFT + 直接累加进 float 缓冲） */
int hdrplus_merge_pair_accum(const uint16_t *ref_bayer,
                             const uint16_t *alt_bayer,
                             const align_field_t *field,
                             const hdrplus_params_t *p,
                             float *accum_bayer);

/* Stage 2B: 手持多帧真彩超分辨率 (Google Super Res Zoom, Wronski et al. SIGGRAPH 2019)
 * 直接从 N 帧 RAW Bayer + 亚像素位移场重建 scale*W x scale*H 线性 RGB 图像（绕过单帧去马赛克），
 * 再走完整 Google Finishing（WB/CCM/LTM/GTM/sRGB/USM）输出 8-bit sRGB！
 */
int hdrplus_superres_finish(const uint16_t *const *frames,
                            const align_field_t *field,
                            const hdrplus_params_t *p,
                            int scale,
                            uint8_t *out_rgb8,
                            float *out_ltm_gain_used);

/* Stage 3: 完整 Google Finishing 管线（输入 16-bit Bayer，输出 8-bit sRGB RGB 图像） */
int hdrplus_finish(const uint16_t *bayer,
                   const hdrplus_params_t *p,
                   uint8_t *out_rgb8,
                   float *out_ltm_gain_used);

/* 从已重建好的线性 RGB (0..1) 执行完整 Google Finishing（供 SuperRes 共用） */
int hdrplus_finish_linear_rgb(float *rgb, int w, int h,
                              const hdrplus_params_t *p,
                              uint8_t *out_rgb8,
                              float *out_ltm_gain_used);

/* Stage 4: I/O 与导出 */
int hdrplus_write_ppm(const char *path, const uint8_t *rgb8, int w, int h);
int hdrplus_write_pgm(const char *path, const uint8_t *gray8, int w, int h);
int hdrplus_write_gainmap_meta(const char *path, const hdrplus_gainmap_t *gm);
void hdrplus_gainmap_free(hdrplus_gainmap_t *gm);
int hdrplus_write_dng(const char *path, const uint16_t *bayer, const hdrplus_params_t *p);
int hdrplus_export_cube_lut(const char *path, const hdrplus_params_t *p, int size);

/* Stage 5: S5M2X LiveComposite (file 0x4DF480 / 0x4DF4D0) 1:1 流式借壳接口 */
typedef struct {
    void     *src_a;      /* +0x00 参考 RAW 缓冲 (16-bit 线性 Bayer) */
    void     *src_b;      /* +0x08 新拍 RAW 帧缓冲 */
    void     *dst;        /* +0x10 输出融合 RAW 缓冲 */
    uint32_t  width;      /* +0x18 */
    uint32_t  height;     /* +0x1C */
    uint32_t  stride;     /* +0x20 行跨度字节数 (如 0x3200 = 12800 B) */
    void     *user_ctx;   /* +0x28 */
    void    (*callback)(void *user_ctx); /* +0x30 完成回调 (AtBlendComplete) */
} s5m2x_lighten_blend_req_t;

void s5m2x_livecomp_hdrplus_reset(int total_frames, const hdrplus_params_t *p);
int  s5m2x_livecomp_hdrplus_on_frame(const s5m2x_lighten_blend_req_t *req);
void s5m2x_livecomp_hdrplus_free(void);

#endif /* HDRPLUS_H */
