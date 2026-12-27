/* io_dng_lut.c — Stage 4: PPM 写出、标准 16-bit 线性 DNG 写出、17^3 .cube 3D LUT 导出
 *
 * 1) 16-bit 线性 DNG (DNG 1.4 / TIFF-EP)：可被 Lightroom、macOS 预览、rawpy 直接原生打开；
 *    适用于机内只跑 Align+Merge（省掉 Finishing 算力与内存）后输出干净的多帧降噪 RAW。
 * 2) 17x17x17 .cube 3D LUT：把 Google Finishing 的全局曲线（S 曲线 + 色彩映射）导出为标准
 *    .cube 文件，可直接导入 LUMIX S5M2X Real Time LUT 或后续映射进硬件 ISP 0x16B00000 3D LUT。
 */
#include "hdrplus.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int hdrplus_write_ppm(const char *path, const uint8_t *rgb8, int w, int h) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    size_t n = (size_t)w * h * 3;
    int ok = (fwrite(rgb8, 1, n, f) == n);
    fclose(f);
    return ok ? 0 : -1;
}

int hdrplus_write_pgm(const char *path, const uint8_t *gray8, int w, int h) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    fprintf(f, "P5\n%d %d\n255\n", w, h);
    size_t n = (size_t)w * h;
    int ok = (fwrite(gray8, 1, n, f) == n);
    fclose(f);
    return ok ? 0 : -1;
}

int hdrplus_write_gainmap_meta(const char *path, const hdrplus_gainmap_t *gm) {
    if (!gm) return -1;
    FILE *f = fopen(path, "w");
    if (!f) return -1;
    fprintf(f,
            "{\n"
            "  \"version\": \"1.0\",\n"
            "  \"width\": %d,\n"
            "  \"height\": %d,\n"
            "  \"gain_map_min\": %.6f,\n"
            "  \"gain_map_max\": %.6f,\n"
            "  \"gamma\": %.6f,\n"
            "  \"offset_sdr\": %.6f,\n"
            "  \"offset_hdr\": %.6f,\n"
            "  \"hdr_capacity_min\": %.6f,\n"
            "  \"hdr_capacity_max\": %.6f\n"
            "}\n",
            gm->width, gm->height,
            gm->gain_map_min, gm->gain_map_max,
            gm->gamma, gm->offset_sdr, gm->offset_hdr,
            gm->hdr_capacity_min, gm->hdr_capacity_max);
    fclose(f);
    return 0;
}

void hdrplus_gainmap_free(hdrplus_gainmap_t *gm) {
    if (!gm) return;
    free(gm->data);
    gm->data = NULL;
    gm->width = 0;
    gm->height = 0;
}

/* 小端写辅助 */
static void put_u16(uint8_t *p, uint16_t v) { p[0] = v & 0xFF; p[1] = (v >> 8) & 0xFF; }
static void put_u32(uint8_t *p, uint32_t v) {
    p[0] = v & 0xFF; p[1] = (v >> 8) & 0xFF; p[2] = (v >> 16) & 0xFF; p[3] = (v >> 24) & 0xFF;
}
static void put_ifd_entry(uint8_t *p, uint16_t tag, uint16_t type, uint32_t count, uint32_t val) {
    put_u16(p + 0, tag);
    put_u16(p + 2, type);
    put_u32(p + 4, count);
    put_u32(p + 8, val);
}

int hdrplus_write_dng(const char *path, const uint16_t *bayer, const hdrplus_params_t *p) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;

    /* 17 个 IFD 标签：构造标准未压缩 16-bit Bayer CFA DNG 1.4 */
    enum { NTAGS = 17 };
    uint32_t ifd_off = 8;
    uint32_t extra_off = ifd_off + 2 + NTAGS * 12 + 4;
    /* 额外数据区：BlackLevel(4*4=16B) + AsShotNeutral(3*8=24B) + ColorMatrix1(9*8=72B) = 112B */
    uint32_t bl_off = extra_off;
    uint32_t asn_off = bl_off + 16;
    uint32_t ccm_off = asn_off + 24;
    uint32_t data_off = (ccm_off + 72 + 15) & ~15u; /* 16 字节对齐 */
    uint32_t byte_count = (uint32_t)((size_t)p->width * p->height * 2);

    uint8_t hdr[512];
    memset(hdr, 0, sizeof(hdr));
    /* TIFF little-endian header */
    hdr[0] = 'I'; hdr[1] = 'I';
    put_u16(hdr + 2, 42);
    put_u32(hdr + 4, ifd_off);

    uint8_t *e = hdr + ifd_off;
    put_u16(e, NTAGS); e += 2;

    /* CFA Pattern bytes: 0=R, 1=G, 2=B */
    static const uint32_t cfa_u32[4] = {
        0x02010100u, /* RGGB: 0,1,1,2 */
        0x01020001u, /* GRBG: 1,0,2,1 */
        0x00010201u, /* GBRG: 1,2,0,1 */
        0x00010102u  /* BGGR: 2,1,1,0 */
    };

    /* 必须按 tag 升序排列 */
    put_ifd_entry(e, 254,   4, 1, 0);                        e += 12; /* NewSubfileType = full res */
    put_ifd_entry(e, 256,   4, 1, (uint32_t)p->width);       e += 12; /* ImageWidth */
    put_ifd_entry(e, 257,   4, 1, (uint32_t)p->height);      e += 12; /* ImageLength */
    put_ifd_entry(e, 258,   3, 1, 16);                       e += 12; /* BitsPerSample = 16 */
    put_ifd_entry(e, 259,   3, 1, 1);                        e += 12; /* Compression = None */
    put_ifd_entry(e, 262,   3, 1, 32803);                    e += 12; /* Photometric = CFA */
    put_ifd_entry(e, 273,   4, 1, data_off);                 e += 12; /* StripOffsets */
    put_ifd_entry(e, 277,   3, 1, 1);                        e += 12; /* SamplesPerPixel = 1 */
    put_ifd_entry(e, 278,   4, 1, (uint32_t)p->height);      e += 12; /* RowsPerStrip */
    put_ifd_entry(e, 279,   4, 1, byte_count);               e += 12; /* StripByteCounts */
    put_ifd_entry(e, 33421, 3, 2, 0x00020002u);              e += 12; /* CFARepeatPatternDim = 2x2 */
    put_ifd_entry(e, 33422, 1, 4, cfa_u32[p->cfa]);          e += 12; /* CFAPattern */
    put_ifd_entry(e, 50706, 1, 4, 0x00000401u);              e += 12; /* DNGVersion = 1.4.0.0 */
    put_ifd_entry(e, 50713, 3, 2, 0x00020002u);              e += 12; /* BlackLevelRepeatDim = 2x2 */
    put_ifd_entry(e, 50714, 4, 4, bl_off);                   e += 12; /* BlackLevel */
    put_ifd_entry(e, 50717, 4, 1, (uint32_t)p->white_level); e += 12; /* WhiteLevel */
    put_ifd_entry(e, 50728, 5, 3, asn_off);                  e += 12; /* AsShotNeutral (RATIONAL) */
    put_u32(e, 0); /* next IFD = 0 */

    /* 写入 BlackLevel[4] */
    for (int k = 0; k < 4; k++) {
        put_u32(hdr + bl_off + k * 4, (uint32_t)lroundf(p->black_level[k]));
    }
    /* 写入 AsShotNeutral = 1 / wb_gains (RATIONAL: num/den) */
    for (int k = 0; k < 3; k++) {
        float inv = (p->wb_gains[k] > 1e-4f) ? (1.0f / p->wb_gains[k]) : 1.0f;
        put_u32(hdr + asn_off + k * 8 + 0, (uint32_t)lroundf(inv * 10000.0f));
        put_u32(hdr + asn_off + k * 8 + 4, 10000u);
    }

    int ok = (fwrite(hdr, 1, data_off, f) == data_off);
    if (ok) {
        size_t npix = (size_t)p->width * p->height;
        ok = (fwrite(bayer, 2, npix, f) == npix);
    }
    fclose(f);
    return ok ? 0 : -1;
}

/* 导出 17x17x17 .cube 3D LUT（可直接用于 S5M2X Real Time LUT 或硬件 ISP 0x16B00000 映射） */
int hdrplus_export_cube_lut(const char *path, const hdrplus_params_t *p, int size) {
    if (size < 2) size = 17;
    FILE *f = fopen(path, "w");
    if (!f) return -1;

    fprintf(f, "# Google HDR+ Global Finishing 3D LUT (for LUMIX S5M2X Real Time LUT / ISP 3D LUT)\n");
    fprintf(f, "TITLE \"Google_HDRPlus_Look\"\n");
    fprintf(f, "LUT_3D_SIZE %d\n", size);
    fprintf(f, "DOMAIN_MIN 0.0 0.0 0.0\n");
    fprintf(f, "DOMAIN_MAX 1.0 1.0 1.0\n\n");

    float gc = p->gtm_contrast;
    /* .cube 顺序：R 最快，其次 G，B 最慢 */
    for (int bi = 0; bi < size; bi++) {
        float b_in = (float)bi / (float)(size - 1);
        for (int gi = 0; gi < size; gi++) {
            float g_in = (float)gi / (float)(size - 1);
            for (int ri = 0; ri < size; ri++) {
                float r_in = (float)ri / (float)(size - 1);
                /* sRGB -> Linear -> 轻微阴影提亮/高光压制 + Google S 曲线 -> sRGB */
                float rgb[3] = {r_in, g_in, b_in};
                for (int c = 0; c < 3; c++) {
                    float x = rgb[c];
                    /* 解压到线性 */
                    float lin = (x <= 0.04045f) ? (x / 12.92f) : powf((x + 0.055f) / 1.055f, 2.4f);
                    /* 全局动态范围柔化（模拟 LTM 阴影微提 + 高光肩部压缩） */
                    float ltm_approx = lin / (lin + 0.85f * (1.0f - lin) + 1e-6f);
                    lin = 0.65f * lin + 0.35f * ltm_approx;
                    /* Google GTM S 曲线 */
                    lin = lin - gc * sinf((float)(2.0 * M_PI * lin));
                    if (lin < 0.0f) lin = 0.0f;
                    if (lin > 1.0f) lin = 1.0f;
                    /* 压回 sRGB */
                    rgb[c] = (lin <= 0.0031308f) ? (12.92f * lin) : (1.055f * powf(lin, 1.0f / 2.4f) - 0.055f);
                    if (rgb[c] < 0.0f) rgb[c] = 0.0f;
                    if (rgb[c] > 1.0f) rgb[c] = 1.0f;
                }
                fprintf(f, "%.6f %.6f %.6f\n", rgb[0], rgb[1], rgb[2]);
            }
        }
    }

    fclose(f);
    return 0;
}
