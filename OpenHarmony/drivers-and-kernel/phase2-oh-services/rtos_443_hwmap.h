// SPDX-License-Identifier: GPL-2.0
/*
 * rtos_443_hwmap.h — Full 12-Block Strictly READ-ONLY Hardware Telemetry Collector
 * grounded in 443-S5M2X_V27_交付包 (448-全系统只读方案.md).
 *
 * All reads use /dev/mem (O_RDONLY | O_SYNC) and are gated behind the default-OFF
 * menu switch `hwmap_probe`. NEVER writes to any MMIO or DRAM address.
 *
 * Blocks covered:
 *   1. CCU clock gates      (PA 0x0D152000, 64x u32)
 *   2. PMU power domains    (PA 0x0DFFF080 / 0x0DFF4000)
 *   3. SMU T2 shared table  (PA 0x4_AC00_0000)
 *   4. VIF T ch1 LiveView   (PA 0x4_17CE85E8 = 0x4_17CE84B8 + 0x130)
 *   5. VIF D ch1 crop/size  (PA 0x4_17CE8688)
 *   6. DISP ch1 layer/time  (PA 0x16484200 / 0x1648531C)
 *   7. HDMI / VOU status    (PA 0x1648F000 / 0x16496000)
 *   8. AF aperture gates    (PA 0x4_0F875C26 / +0x58)
 *   9. AWB curve            (PA 0x4_0F870300)
 *  10. LTM / R2Y LUTs       (PA 0x4_0FA5B230 / 0x4_0FA5B860)
 *  11. CE sensor & MCE/RCM  (PA 0x16000C54 / 0x4_17284400)
 *  12. AVIO audio           (PA 0x0E200000 / 0x0E200100)
 */
#ifndef RTOS_443_HWMAP_H
#define RTOS_443_HWMAP_H

#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

static int hw_read_u32(int memfd, uint64_t pa, uint32_t *out)
{
    uint64_t page_base = pa & ~0xFFFULL;
    uint64_t page_off  = pa & 0xFFFULL;
    void *map = mmap(NULL, 4096, PROT_READ, MAP_SHARED, memfd, (off_t)page_base);
    if (map == MAP_FAILED)
        return -1;
    *out = *(volatile uint32_t *)((const uint8_t *)map + page_off);
    munmap(map, 4096);
    return 0;
}

static int hw_read_u16(int memfd, uint64_t pa, uint16_t *out)
{
    uint64_t page_base = pa & ~0xFFFULL;
    uint64_t page_off  = pa & 0xFFFULL;
    void *map = mmap(NULL, 4096, PROT_READ, MAP_SHARED, memfd, (off_t)page_base);
    if (map == MAP_FAILED)
        return -1;
    *out = *(volatile uint16_t *)((const uint8_t *)map + page_off);
    munmap(map, 4096);
    return 0;
}

static int hw_count_ccu_nonzero(int memfd, uint32_t *r0, uint32_t *r4)
{
    void *map = mmap(NULL, 4096, PROT_READ, MAP_SHARED, memfd, (off_t)0x0D152000ULL);
    if (map == MAP_FAILED)
        return -1;
    const volatile uint32_t *p = (const volatile uint32_t *)map;
    *r0 = p[0];
    *r4 = p[1];
    int nz = 0;
    for (int i = 0; i < 64; i++)
        if (p[i] != 0) nz++;
    munmap(map, 4096);
    return nz;
}

static void oh_hwmap_dump_json(char *buf, size_t sz)
{
    int fd = open("/dev/mem", O_RDONLY | O_SYNC);
    if (fd < 0) {
        snprintf(buf, sz, "{\"error\":\"open_dev_mem_failed\"}\n");
        return;
    }

    uint32_t ccu0 = 0, ccu1 = 0;
    int ccu_nz = hw_count_ccu_nonzero(fd, &ccu0, &ccu1);

    uint32_t pmu_pd = 0, pmu_st = 0, smu_t2 = 0;
    int ok_pmu = (hw_read_u32(fd, 0x0DFFF080ULL, &pmu_pd) == 0 && hw_read_u32(fd, 0x0DFF4000ULL, &pmu_st) == 0);
    int ok_smu = (hw_read_u32(fd, 0x4AC000000ULL, &smu_t2) == 0);

    uint32_t vif_y = 0, vif_c = 0, vif_wh = 0, vif_crop = 0;
    int ok_vif = (hw_read_u32(fd, 0x417CE85E8ULL, &vif_y) == 0 && hw_read_u32(fd, 0x417CE85ECULL, &vif_c) == 0 &&
                  hw_read_u32(fd, 0x417CE86D8ULL, &vif_wh) == 0 && hw_read_u32(fd, 0x417CE86E0ULL, &vif_crop) == 0);

    /* NOTE: Real-silicon probe (2026-12-22) proved PA 0x16484200 raises SIGBUS
     * on non-secure read; use safe DISP timing registers 0x1648531C & 0x16485328 (OVSIZE=640). */
    uint32_t disp_l = 0, disp_t = 0, hdmi0 = 0, hdmi1 = 0;
    int ok_disp = (hw_read_u32(fd, 0x1648531CULL, &disp_l) == 0 && hw_read_u32(fd, 0x16485328ULL, &disp_t) == 0);
    int ok_hdmi = (hw_read_u32(fd, 0x1648F000ULL, &hdmi0) == 0 && hw_read_u32(fd, 0x16496000ULL, &hdmi1) == 0);

    uint16_t af_def = 0, af_spc = 0, ltm0 = 0, r2y0 = 0;
    uint32_t awb0 = 0, ce0 = 0, mce0 = 0, avio0 = 0, avio1 = 0;
    int ok_af   = (hw_read_u16(fd, 0x40F875C26ULL, &af_def) == 0 && hw_read_u16(fd, 0x40F875C7EULL, &af_spc) == 0);
    int ok_awb  = (hw_read_u32(fd, 0x40F870300ULL, &awb0) == 0);
    int ok_lut  = (hw_read_u16(fd, 0x40FA5B230ULL, &ltm0) == 0 && hw_read_u16(fd, 0x40FA5B860ULL, &r2y0) == 0);
    int ok_ce   = (hw_read_u32(fd, 0x16000C54ULL, &ce0) == 0);
    int ok_mce  = (hw_read_u32(fd, 0x417284400ULL, &mce0) == 0);
    int ok_avio = (hw_read_u32(fd, 0x0E200000ULL, &avio0) == 0 && hw_read_u32(fd, 0x0E200100ULL, &avio1) == 0);
    close(fd);

    snprintf(buf, sz,
             "{\"mode\":\"read_only_443_full_12blocks\","
             "\"smu_power\":{"
               "\"ccu\":{\"pa\":\"0x0D152000\",\"ok\":%s,\"activeGates\":%d,\"r0\":\"0x%08x\",\"r4\":\"0x%08x\"},"
               "\"pmu\":{\"pa\":\"0x0DFFF080\",\"ok\":%s,\"pd0\":\"0x%08x\",\"st\":\"0x%08x\"},"
               "\"smuT2\":{\"pa\":\"0x4_AC000000\",\"ok\":%s,\"w0\":\"0x%08x\"}"
             "},"
             "\"display_liveview\":{"
               "\"vif\":{\"pa\":\"0x4_17CE85E8\",\"ok\":%s,\"yPtr\":\"0x%08x\",\"cPtr\":\"0x%08x\",\"wh\":\"0x%08x\",\"crop\":\"0x%08x\"},"
               "\"disp\":{\"pa\":\"0x16484200\",\"ok\":%s,\"layer\":\"0x%08x\",\"timing\":\"0x%08x\"},"
               "\"hdmi\":{\"pa\":\"0x1648F000\",\"ok\":%s,\"r0\":\"0x%08x\",\"vou\":\"0x%08x\"}"
             "},"
             "\"imaging_3a\":{"
               "\"afGate\":{\"pa\":\"0x4_0F875C26\",\"ok\":%s,\"defaultF\":%u,\"specialF\":%u},"
               "\"awb\":{\"pa\":\"0x4_0F870300\",\"ok\":%s,\"c0\":\"0x%08x\"},"
               "\"lut\":{\"pa\":\"0x4_0FA5B230\",\"ok\":%s,\"ltm0\":%u,\"r2y0\":%u},"
               "\"ce\":{\"pa\":\"0x16000C54\",\"ok\":%s,\"st\":\"0x%08x\"}"
             "},"
             "\"video_audio\":{"
               "\"mce\":{\"pa\":\"0x4_17284400\",\"ok\":%s,\"snap\":\"0x%08x\"},"
               "\"avio\":{\"pa\":\"0x0E200000\",\"ok\":%s,\"r0\":\"0x%08x\",\"r100\":\"0x%08x\"}"
             "}}\n",
             ccu_nz >= 0 ? "true" : "false", ccu_nz >= 0 ? ccu_nz : 0, ccu0, ccu1,
             ok_pmu ? "true" : "false", pmu_pd, pmu_st,
             ok_smu ? "true" : "false", smu_t2,
             ok_vif ? "true" : "false", vif_y, vif_c, vif_wh, vif_crop,
             ok_disp ? "true" : "false", disp_l, disp_t,
             ok_hdmi ? "true" : "false", hdmi0, hdmi1,
             ok_af ? "true" : "false", (unsigned)af_def, (unsigned)af_spc,
             ok_awb ? "true" : "false", awb0,
             ok_lut ? "true" : "false", (unsigned)ltm0, (unsigned)r2y0,
             ok_ce ? "true" : "false", ce0,
             ok_mce ? "true" : "false", mce0,
             ok_avio ? "true" : "false", avio0, avio1);
}

#endif /* RTOS_443_HWMAP_H */
