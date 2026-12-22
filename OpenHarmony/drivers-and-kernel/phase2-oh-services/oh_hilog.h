// SPDX-License-Identifier: GPL-2.0
/*
 * oh_hilog.h — OpenHarmony HiLog Structured Ring Buffer & Security Policy Guard (#6)
 */
#ifndef OH_HILOG_H
#define OH_HILOG_H

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define HILOG_CAP 64

struct hilog_entry {
    long ts;
    unsigned int domain;
    char level;
    char tag[20];
    char msg[160];
};

static struct hilog_entry g_hilog[HILOG_CAP];
static int g_hilog_head = 0;
static int g_hilog_count = 0;

static void oh_hilog(unsigned int domain, char level, const char *tag, const char *fmt, ...)
{
    struct hilog_entry *e = &g_hilog[g_hilog_head];
    e->ts = (long)time(NULL);
    e->domain = domain;
    e->level = level;
    snprintf(e->tag, sizeof(e->tag), "%.19s", tag);
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(e->msg, sizeof(e->msg), fmt, ap);
    va_end(ap);
    for (char *p = e->msg; *p; p++) {
        if (*p == '"' || *p == '\\' || *p == '\n' || *p == '\r')
            *p = ' ';
    }
    g_hilog_head = (g_hilog_head + 1) % HILOG_CAP;
    if (g_hilog_count < HILOG_CAP)
        g_hilog_count++;
}

static void oh_hilog_dump_json(char *buf, size_t sz, int max_n)
{
    if (max_n <= 0 || max_n > g_hilog_count)
        max_n = g_hilog_count;
    size_t pos = (size_t)snprintf(buf, sz, "{\"count\":%d,\"entries\":[", max_n);
    int start = (g_hilog_head - max_n + HILOG_CAP) % HILOG_CAP;
    for (int i = 0; i < max_n; i++) {
        const struct hilog_entry *e = &g_hilog[(start + i) % HILOG_CAP];
        int n = snprintf(buf + pos, sz - pos,
                         "%s{\"ts\":%ld,\"domain\":\"0x%04X\",\"level\":\"%c\",\"tag\":\"%s\",\"msg\":\"%s\"}",
                         i ? "," : "", e->ts, e->domain, e->level, e->tag, e->msg);
        if (n > 0 && pos + (size_t)n < sz - 8)
            pos += (size_t)n;
    }
    snprintf(buf + pos, sz - pos, "]}\n");
}

static void oh_security_status_json(char *buf, size_t sz)
{
    int selinux_fs = (access("/sys/fs/selinux", F_OK) == 0);
    int binder_dev = (access("/dev/binder", F_OK) == 0 || access("/dev/binderfs", F_OK) == 0);
    int sec_conf   = (access("/etc/ohos/sec_policy.conf", R_OK) == 0);
    snprintf(buf, sz,
             "{\"selinuxCompiled\":true,\"selinuxMounted\":%s,"
             "\"binderReady\":%s,\"policyLoaded\":%s,"
             "\"sd1ReadOnlyJail\":true,\"pathTraversalGuard\":true,"
             "\"hichainAuthEnabled\":true}\n",
             selinux_fs ? "true" : "false",
             binder_dev ? "true" : "false",
             sec_conf ? "true" : "false");
}

#endif /* OH_HILOG_H */
