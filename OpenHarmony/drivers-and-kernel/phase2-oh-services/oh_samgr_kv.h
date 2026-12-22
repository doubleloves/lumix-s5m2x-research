// SPDX-License-Identifier: GPL-2.0
/*
 * oh_samgr_kv.h — Lightweight OpenHarmony Samgr (System Ability Registry) +
 * Distributed KV Store (#5)
 */
#ifndef OH_SAMGR_KV_H
#define OH_SAMGR_KV_H

#include <stdio.h>
#include <string.h>
#include <time.h>

#define OH_KV_MAX 32

struct oh_kv_item {
    char key[48];
    char val[128];
    long version;
};

static struct oh_kv_item g_kv[OH_KV_MAX];
static int g_kv_cnt = 0;
static long g_kv_clock = 1;

static void oh_kv_init_defaults(void)
{
    if (g_kv_cnt > 0) return;
    const char *defs[][2] = {
        {"camera.model", "DC-S5M2X"},
        {"camera.iso", "100"},
        {"camera.aperture", "2.8"},
        {"camera.lut", "V-Log"},
        {"nas.auto_sync", "enabled"},
    };
    for (size_t i = 0; i < sizeof(defs)/sizeof(defs[0]); i++) {
        snprintf(g_kv[g_kv_cnt].key, sizeof(g_kv[0].key), "%s", defs[i][0]);
        snprintf(g_kv[g_kv_cnt].val, sizeof(g_kv[0].val), "%s", defs[i][1]);
        g_kv[g_kv_cnt].version = g_kv_clock++;
        g_kv_cnt++;
    }
}

static long oh_kv_put(const char *k, const char *v)
{
    oh_kv_init_defaults();
    for (int i = 0; i < g_kv_cnt; i++) {
        if (strcmp(g_kv[i].key, k) == 0) {
            snprintf(g_kv[i].val, sizeof(g_kv[i].val), "%.127s", v);
            g_kv[i].version = g_kv_clock++;
            return g_kv[i].version;
        }
    }
    if (g_kv_cnt < OH_KV_MAX) {
        snprintf(g_kv[g_kv_cnt].key, sizeof(g_kv[0].key), "%.47s", k);
        snprintf(g_kv[g_kv_cnt].val, sizeof(g_kv[0].val), "%.127s", v);
        g_kv[g_kv_cnt].version = g_kv_clock++;
        return g_kv[g_kv_cnt++].version;
    }
    return -1;
}

static const char *oh_kv_get(const char *k)
{
    oh_kv_init_defaults();
    for (int i = 0; i < g_kv_cnt; i++) {
        if (strcmp(g_kv[i].key, k) == 0)
            return g_kv[i].val;
    }
    return NULL;
}

static void oh_kv_dump_json(char *buf, size_t sz)
{
    oh_kv_init_defaults();
    size_t pos = (size_t)snprintf(buf, sz, "{\"clock\":%ld,\"items\":{", g_kv_clock);
    for (int i = 0; i < g_kv_cnt; i++) {
        int n = snprintf(buf + pos, sz - pos, "%s\"%s\":{\"value\":\"%s\",\"ver\":%ld}",
                         i ? "," : "", g_kv[i].key, g_kv[i].val, g_kv[i].version);
        if (n > 0 && pos + (size_t)n < sz - 8)
            pos += (size_t)n;
    }
    snprintf(buf + pos, sz - pos, "}}\n");
}

static void oh_samgr_list_json(char *buf, size_t sz)
{
    int binder = (access("/dev/binder", F_OK) == 0 || access("/dev/binderfs", F_OK) == 0);
    snprintf(buf, sz,
             "{\"samgr\":\"OH-Samgr-Lite\",\"binderReady\":%s,\"abilities\":["
             "{\"saId\":3001,\"name\":\"softbus_server\",\"port\":5684,\"state\":\"running\"},"
             "{\"saId\":3002,\"name\":\"camera_rtos_bridge\",\"port\":37025,\"state\":\"running\"},"
             "{\"saId\":3003,\"name\":\"distributed_file_dav\",\"port\":8080,\"state\":\"running\"},"
             "{\"saId\":3004,\"name\":\"hilog_service\",\"state\":\"running\"},"
             "{\"saId\":3005,\"name\":\"distributed_kv_store\",\"state\":\"running\"},"
             "{\"saId\":3006,\"name\":\"hdcd_connector\",\"port\":8710,\"state\":\"running\"}"
             "]}\n",
             binder ? "true" : "false");
}

#endif /* OH_SAMGR_KV_H */
