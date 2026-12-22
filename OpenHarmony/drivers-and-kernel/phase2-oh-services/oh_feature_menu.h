// SPDX-License-Identifier: GPL-2.0
/*
 * oh_feature_menu.h — Default-OFF Feature Switch Menu Registry for DC-S5M2X OH-6.6.
 *
 * Every OpenHarmony & RTOS-extension feature starts DISABLED (0) by default
 * to minimize power consumption, thermal load, and attack surface.
 * Users explicitly toggle features ON/OFF via the Web Menu (/), REST API
 * (GET /api/menu, POST /api/menu/toggle), or TCP 37025 (MENU_LIST / MENU_SET).
 */
#ifndef OH_FEATURE_MENU_H
#define OH_FEATURE_MENU_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OH_MENU_CONF "/tmp/oh_features.conf"

struct oh_feature_item {
    const char *key;
    const char *label;
    const char *category;
    int enabled; /* ALWAYS 0 (OFF) by default */
};

static struct oh_feature_item g_features[] = {
    { "dsoftbus_coap",    "DSoftBus CoAP 局域网发现 (UDP:5684)",     "network",   0 },
    { "webdav_sd1",       "分布式文件 SD1 网络盘 (/dav/)",           "storage",   0 },
    { "nas_auto_sync",    "飞牛 NAS WebDAV 直传 (s5m2x-nas-sync)",   "storage",   0 },
    { "liveview_mjpeg",   "无线实时取景流 (/api/liveview.mjpeg)",    "media",     0 },
    { "rtos_remote_ctrl", "RTOS 远程控拍 (快门/追焦/焦点堆栈/录屏)", "rtos",      0 },
    { "osd_overlay",      "LCD/EVF 屏幕 OSD 状态与二维码叠加",       "display",   0 },
    { "gyro_logger",      "IBIS 陀螺仪 Gyroflow (.gcsv) 录制",       "sensor",    0 },
    { "hwmap_probe",      "443 硬件全景只读采集 (CCU/PMU/DISP/AVIO)", "diag",      0 },
    { "hdcd_debug",       "OpenHarmony hdcd 调试服务 (TCP:8710)",    "debug",     0 },
};

#define OH_FEATURE_COUNT ((int)(sizeof(g_features) / sizeof(g_features[0])))

static int oh_feat_is_on(const char *key)
{
    for (int i = 0; i < OH_FEATURE_COUNT; i++) {
        if (strcmp(g_features[i].key, key) == 0)
            return g_features[i].enabled;
    }
    return 0;
}

static void oh_feat_save(void)
{
    FILE *fp = fopen(OH_MENU_CONF, "w");
    if (!fp) return;
    for (int i = 0; i < OH_FEATURE_COUNT; i++)
        fprintf(fp, "%s=%d\n", g_features[i].key, g_features[i].enabled);
    fclose(fp);
}

static void oh_feat_load(void)
{
    FILE *fp = fopen(OH_MENU_CONF, "r");
    if (!fp) return;
    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        char k[64] = {0};
        int v = 0;
        if (sscanf(line, "%63[^=]=%d", k, &v) == 2) {
            for (int i = 0; i < OH_FEATURE_COUNT; i++) {
                if (strcmp(g_features[i].key, k) == 0)
                    g_features[i].enabled = v ? 1 : 0;
            }
        }
    }
    fclose(fp);
}

static int oh_feat_set(const char *key, int on)
{
    for (int i = 0; i < OH_FEATURE_COUNT; i++) {
        if (strcmp(g_features[i].key, key) == 0) {
            g_features[i].enabled = on ? 1 : 0;
            oh_feat_save();
            /* Dynamically start/stop oh_hdcd_lite when hdcd_debug is toggled */
            if (strcmp(key, "hdcd_debug") == 0) {
                if (on)
                    (void)system("pidof oh_hdcd_lite >/dev/null 2>&1 || /usr/sbin/oh_hdcd_lite &");
                else
                    (void)system("killall oh_hdcd_lite 2>/dev/null || true");
            }
            return 1;
        }
    }
    return 0;
}

static void oh_feat_dump_json(char *buf, size_t sz)
{
    size_t pos = (size_t)snprintf(buf, sz, "{\"defaultPolicy\":\"all_off\",\"features\":[");
    for (int i = 0; i < OH_FEATURE_COUNT; i++) {
        int n = snprintf(buf + pos, sz - pos,
                         "%s{\"key\":\"%s\",\"label\":\"%s\",\"category\":\"%s\",\"enabled\":%s}",
                         i ? "," : "",
                         g_features[i].key, g_features[i].label, g_features[i].category,
                         g_features[i].enabled ? "true" : "false");
        if (n > 0 && pos + (size_t)n < sz - 8)
            pos += (size_t)n;
    }
    snprintf(buf + pos, sz - pos, "]}\n");
}

#endif /* OH_FEATURE_MENU_H */
