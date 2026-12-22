// SPDX-License-Identifier: GPL-2.0
/*
 * oh_dsoftbus_lite.c — Complete OpenHarmony DSoftBus + LUMIX Lab Camera API Server
 * for DC-S5M2X Clean Linux 6.6 LTS.
 *
 * Ports:
 *   - UDP 5684  : OpenHarmony DSoftBus CoAP LAN Discovery
 *   - TCP 37025 : Line/Binary Control Plane:
 *       PING | INFO | ICC_STATUS | CAM_PARAMS | SD_LIST
 *       SD_GET <relpath>             -> OK <bytes>\n<raw bytes>
 *       SHUTTER [press|half|release] -> sends ICC cmd 0x1001 + JSON reply
 *       SET_PARAM <key> <val>        -> sends ICC cmd 0x1002 + JSON reply
 *       LUT_LIST                     -> JSON list of /tmp/luts/
 *       LUT_PUT <name> <bytes>       -> receives raw .cube/.vlt LUT into /tmp/luts/
 *       NAS_SYNC <url> [user:pass]   -> triggers s5m2x-nas-sync WebDAV upload
 *       QUIT
 *   - TCP 8080  : Lightweight Embedded HTTP REST & Media Server (CORS enabled):
 *       GET  /api/info
 *       GET  /api/params
 *       GET  /api/sd/list
 *       GET  /api/sd/file/<DCIM/...>  (zero-copy 64KB chunked streaming from /mnt/sd1)
 *       GET  /api/luts
 *       POST /api/shutter
 */

#include <arpa/inet.h>
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <unistd.h>
#include "rtos_cap_engine.h"
#include "oh_hilog.h"
#include "oh_hichain_coap.h"
#include "oh_samgr_kv.h"
#include "oh_feature_menu.h"
#include "rtos_443_hwmap.h"

#define DSOFTBUS_COAP_PORT    5684
#define DSOFTBUS_SESSION_PORT 37025
#define HTTP_API_PORT         8080
#define LUT_DIR               "/tmp/luts"
#define MAX_LUT_BYTES         (4 * 1024 * 1024)

static volatile sig_atomic_t g_running = 1;
static void on_sig(int sig) { (void)sig; g_running = 0; }

/* Shadow camera parameters (synced to RTOS via /dev/icc0) */
static struct {
    char iso[32];
    char aperture[32];
    char shutter[32];
    char wb[32];
    char active_lut[64];
    int shutter_count;
} g_cam = {
    .iso = "100",
    .aperture = "2.8",
    .shutter = "1/125",
    .wb = "auto",
    .active_lut = "V-Log",
    .shutter_count = 0,
};

static int file_exists(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0;
}

static int is_safe_relpath(const char *p)
{
    if (!p || !p[0] || p[0] == '/' || strstr(p, "..") != NULL)
        return 0;
    for (const char *c = p; *c; c++) {
        if (*c == '\\' || *c == '\'' || *c == '"' || *c == ';')
            return 0;
    }
    return 1;
}

static int write_all(int fd, const void *buf, size_t len)
{
    size_t off = 0;
    while (off < len) {
        ssize_t w = write(fd, (const unsigned char *)buf + off, len - off);
        if (w <= 0) return -1;
        off += (size_t)w;
    }
    return 0;
}

/* Send an ICC message frame (8B hdr + payload) into /dev/icc0 -> 16-slot ring + SGI 15 */
static int send_icc_cmd(uint16_t type, const char *payload)
{
    int fd = open("/dev/icc0", O_RDWR);
    if (fd < 0)
        return 0;
    size_t plen = payload ? strlen(payload) : 0;
    if (plen > 120) plen = 120;
    unsigned char frame[136];
    memset(frame, 0, sizeof(frame));
    uint16_t t = type;
    uint32_t l = (uint32_t)plen;
    memcpy(frame + 0, &t, 2);
    memcpy(frame + 4, &l, 4);
    if (plen > 0)
        memcpy(frame + 8, payload, plen);
    ssize_t w = write(fd, frame, 8 + plen);
    close(fd);
    return (w == (ssize_t)(8 + plen)) ? 1 : 0;
}

static int count_sd_files(void)
{
    int cnt = 0;
    DIR *dcim = opendir("/mnt/sd1/DCIM");
    if (!dcim) return 0;
    struct dirent *d1;
    while ((d1 = readdir(dcim)) != NULL) {
        if (d1->d_name[0] == '.') continue;
        char subdir[300];
        snprintf(subdir, sizeof(subdir), "/mnt/sd1/DCIM/%.240s", d1->d_name);
        DIR *sub = opendir(subdir);
        if (!sub) continue;
        struct dirent *d2;
        while ((d2 = readdir(sub)) != NULL) {
            if (d2->d_name[0] != '.') cnt++;
        }
        closedir(sub);
    }
    closedir(dcim);
    return cnt;
}

static void build_discovery_json(char *buf, size_t sz)
{
    struct utsname u;
    memset(&u, 0, sizeof(u));
    uname(&u);
    snprintf(buf, sz,
             "{\"protocol\":\"OH-DSoftBus-Lite\","
             "\"deviceId\":\"S5M2X-MC8223X\","
             "\"deviceName\":\"LUMIX-DC-S5M2X\","
             "\"deviceType\":\"CAMERA\","
             "\"kernel\":\"%s\","
             "\"sessionPort\":%d,"
             "\"httpPort\":%d,"
             "\"rtosIcc\":%s,"
             "\"rtosIcsm\":%s,"
             "\"wifi\":\"ath10k_sdio\","
             "\"bt\":\"hci_qca_5.0\"}\n",
             u.release, DSOFTBUS_SESSION_PORT, HTTP_API_PORT,
             file_exists("/dev/icc0") ? "true" : "false",
             file_exists("/dev/icsm") ? "true" : "false");
}

static void build_cam_params_json(char *buf, size_t sz)
{
    struct utsname u;
    int fd = open("/dev/icc0", O_RDWR);
    int icc_open = (fd >= 0);
    if (fd >= 0) close(fd);
    memset(&u, 0, sizeof(u));
    uname(&u);
    snprintf(buf, sz,
             "{\"schema\":\"flow_ptp_v1\","
             "\"model\":\"DC-S5M2X\","
             "\"machineCode\":\"MC8223X\","
             "\"kernel\":\"%s\","
             "\"iso\":\"%s\","
             "\"aperture\":\"%s\","
             "\"shutter\":\"%s\","
             "\"wb\":\"%s\","
             "\"activeLut\":\"%s\","
             "\"shutterCount\":%d,"
             "\"rtosIccOpen\":%s,"
             "\"rtosIcsmPresent\":%s,"
             "\"sd1Mounted\":%s,"
             "\"sd1FileCount\":%d,"
             "\"httpApiPort\":%d}\n",
             u.release, g_cam.iso, g_cam.aperture, g_cam.shutter,
             g_cam.wb, g_cam.active_lut, g_cam.shutter_count,
             icc_open ? "true" : "false",
             file_exists("/dev/icsm") ? "true" : "false",
             file_exists("/mnt/sd1/DCIM") ? "true" : "false",
             count_sd_files(), HTTP_API_PORT);
}

static void build_sd_list_json(char *buf, size_t sz)
{
    DIR *dcim = opendir("/mnt/sd1/DCIM");
    if (!dcim) {
        snprintf(buf, sz, "{\"mounted\":false,\"files\":[]}\n");
        return;
    }
    size_t pos = (size_t)snprintf(buf, sz, "{\"mounted\":true,\"files\":[");
    int first = 1;
    struct dirent *d1;
    while ((d1 = readdir(dcim)) != NULL) {
        if (d1->d_name[0] == '.') continue;
        char subdir[300];
        snprintf(subdir, sizeof(subdir), "/mnt/sd1/DCIM/%.240s", d1->d_name);
        DIR *sub = opendir(subdir);
        if (!sub) continue;
        struct dirent *d2;
        while ((d2 = readdir(sub)) != NULL) {
            if (d2->d_name[0] == '.') continue;
            char full[560];
            struct stat st;
            snprintf(full, sizeof(full), "%s/%.240s", subdir, d2->d_name);
            if (stat(full, &st) == 0 && S_ISREG(st.st_mode)) {
                int n = snprintf(buf + pos, sz - pos,
                                 "%s{\"path\":\"DCIM/%s/%s\",\"size\":%lld,\"url\":\"/api/sd/file/DCIM/%s/%s\",\"thumbUrl\":\"/api/sd/thumb/DCIM/%s/%s\"}",
                                 first ? "" : ",",
                                 d1->d_name, d2->d_name, (long long)st.st_size,
                                 d1->d_name, d2->d_name,
                                 d1->d_name, d2->d_name);
                if (n > 0 && pos + (size_t)n < sz - 8) {
                    pos += (size_t)n;
                    first = 0;
                }
            }
        }
        closedir(sub);
    }
    closedir(dcim);
    snprintf(buf + pos, sz - pos, "]}\n");
}

static void build_lut_list_json(char *buf, size_t sz)
{
    mkdir(LUT_DIR, 0755);
    DIR *d = opendir(LUT_DIR);
    if (!d) {
        snprintf(buf, sz, "{\"luts\":[]}\n");
        return;
    }
    size_t pos = (size_t)snprintf(buf, sz, "{\"luts\":[");
    int first = 1;
    struct dirent *de;
    while ((de = readdir(d)) != NULL) {
        if (de->d_name[0] == '.') continue;
        char full[300];
        struct stat st;
        snprintf(full, sizeof(full), "%s/%.240s", LUT_DIR, de->d_name);
        if (stat(full, &st) == 0 && S_ISREG(st.st_mode)) {
            int n = snprintf(buf + pos, sz - pos, "%s{\"name\":\"%s\",\"size\":%lld}",
                             first ? "" : ",", de->d_name, (long long)st.st_size);
            if (n > 0 && pos + (size_t)n < sz - 8) {
                pos += (size_t)n;
                first = 0;
            }
        }
    }
    closedir(d);
    snprintf(buf + pos, sz - pos, "]}\n");
}

/* Extract embedded EXIF / JpgFromRaw JPEG thumbnail (zero-decode, reads <=512KB head) */
static int extract_embedded_thumb(const char *fullpath, unsigned char **out_buf, size_t *out_len)
{
    int fd = open(fullpath, O_RDONLY);
    if (fd < 0) return -1;
    size_t cap = 512 * 1024;
    unsigned char *buf = malloc(cap);
    if (!buf) { close(fd); return -1; }
    ssize_t n = read(fd, buf, cap);
    close(fd);
    if (n < 4) { free(buf); return -1; }

    /* Search for embedded JPEG (start > 2 for JPG EXIF thumb or RW2 JpgFromRaw) */
    size_t start = (size_t)-1, end = (size_t)-1;
    for (size_t i = 2; i + 3 < (size_t)n; i++) {
        if (buf[i] == 0xFF && buf[i + 1] == 0xD8 && buf[i + 2] == 0xFF) {
            for (size_t j = i + 4; j + 1 < (size_t)n; j++) {
                if (buf[j] == 0xFF && buf[j + 1] == 0xD9) {
                    start = i;
                    end = j + 2;
                    break;
                }
            }
            if (start != (size_t)-1) break;
        }
    }
    /* Fallback: if file itself is a JPEG (no separate EXIF thumb), return the JPEG itself */
    if (start == (size_t)-1 && buf[0] == 0xFF && buf[1] == 0xD8) {
        start = 0;
        end = (size_t)n;
    }
    if (start == (size_t)-1 || end <= start) {
        free(buf);
        return -1;
    }
    size_t tlen = end - start;
    unsigned char *res = malloc(tlen);
    if (!res) { free(buf); return -1; }
    memcpy(res, buf + start, tlen);
    free(buf);
    *out_buf = res;
    *out_len = tlen;
    return 0;
}

static void sanitize_json_str(char *s)
{
    for (; s && *s; s++) {
        if (*s == '"' || *s == '\\' || *s == '\n' || *s == '\r')
            *s = ' ';
    }
}

static void handle_sd_get(int cfd, const char *rel)
{
    if (!is_safe_relpath(rel)) {
        write_all(cfd, "ERR invalid_path\n", 17);
        return;
    }
    char full[600];
    snprintf(full, sizeof(full), "/mnt/sd1/%.510s", rel);
    struct stat st;
    if (stat(full, &st) != 0 || !S_ISREG(st.st_mode)) {
        write_all(cfd, "ERR not_found\n", 14);
        return;
    }
    int fd = open(full, O_RDONLY);
    if (fd < 0) {
        write_all(cfd, "ERR open_failed\n", 16);
        return;
    }
    char hdr[64];
    int hlen = snprintf(hdr, sizeof(hdr), "OK %lld\n", (long long)st.st_size);
    write_all(cfd, hdr, (size_t)hlen);
    static unsigned char buf[65536];
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        if (write_all(cfd, buf, (size_t)n) != 0)
            break;
    }
    close(fd);
}

static void handle_lut_put(int cfd, FILE *fp, const char *args)
{
    char name[128] = {0};
    long long sz = 0;
    if (sscanf(args, "%127s %lld", name, &sz) < 2 || !is_safe_relpath(name) ||
        strchr(name, '/') != NULL || sz <= 0 || sz > MAX_LUT_BYTES) {
        write_all(cfd, "{\"error\":\"invalid_lut_args\"}\n", 29);
        return;
    }
    mkdir(LUT_DIR, 0755);
    char full[300];
    snprintf(full, sizeof(full), "%s/%s", LUT_DIR, name);
    int fd = open(full, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        write_all(cfd, "{\"error\":\"create_failed\"}\n", 26);
        return;
    }
    unsigned char buf[4096];
    long long rem = sz;
    while (rem > 0) {
        size_t want = (rem > (long long)sizeof(buf)) ? sizeof(buf) : (size_t)rem;
        size_t got = fread(buf, 1, want, fp);
        if (got == 0) break;
        if (write_all(fd, buf, got) != 0) break;
        rem -= (long long)got;
    }
    close(fd);
    if (rem != 0) {
        unlink(full);
        write_all(cfd, "{\"error\":\"short_read\"}\n", 23);
        return;
    }
    snprintf(g_cam.active_lut, sizeof(g_cam.active_lut), "%s", name);
    char resp[384];
    int len = snprintf(resp, sizeof(resp),
                       "{\"ok\":true,\"lut\":\"%s\",\"size\":%lld,\"path\":\"%s\"}\n",
                       name, sz, full);
    write_all(cfd, resp, (size_t)len);
}

static void run_nas_sync_cmd(int cfd, const char *args)
{
    char url[256] = {0}, userpass[128] = {0};
    int n = sscanf(args, "%255s %127s", url, userpass);
    if (n < 1 || (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0)) {
        write_all(cfd, "{\"error\":\"usage: NAS_SYNC <http(s)://host:port/prefix> [user:pass]\"}\n", 69);
        return;
    }
    int pfd[2];
    if (pipe(pfd) != 0) {
        write_all(cfd, "{\"error\":\"pipe_failed\"}\n", 24);
        return;
    }
    pid_t pid = fork();
    if (pid < 0) {
        close(pfd[0]); close(pfd[1]);
        write_all(cfd, "{\"error\":\"fork_failed\"}\n", 24);
        return;
    }
    if (pid == 0) {
        close(pfd[0]);
        dup2(pfd[1], STDOUT_FILENO);
        dup2(pfd[1], STDERR_FILENO);
        close(pfd[1]);
        char *argv[8];
        int ac = 0;
        argv[ac++] = (char *)"/usr/bin/s5m2x-nas-sync";
        argv[ac++] = (char *)"/mnt/sd1/DCIM";
        argv[ac++] = url;
        if (n >= 2 && userpass[0]) {
            argv[ac++] = (char *)"--user";
            argv[ac++] = userpass;
        }
        argv[ac++] = (char *)"--by-month";
        argv[ac] = NULL;
        execv(argv[0], argv);
        _exit(127);
    }
    close(pfd[1]);
    char out[512];
    ssize_t rn;
    while ((rn = read(pfd[0], out, sizeof(out))) > 0)
        write_all(cfd, out, (size_t)rn);
    close(pfd[0]);
    waitpid(pid, NULL, 0);
}

static void handle_tcp_client(int cfd)
{
    char line[512];
    static char resp[16384];
    FILE *fp = fdopen(cfd, "r");
    if (!fp) { close(cfd); return; }

    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t n = strlen(line);
        while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r'))
            line[--n] = '\0';
        if (n == 0) continue;

        if (strcmp(line, "PING") == 0) {
            write_all(cfd, "PONG\n", 5);
        } else if (strcmp(line, "INFO") == 0) {
            build_discovery_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strcmp(line, "ICC_STATUS") == 0) {
            int icc_ok = file_exists("/dev/icc0");
            int icsm_ok = file_exists("/dev/icsm");
            int fd = open("/dev/icc0", O_RDWR);
            int open_ok = (fd >= 0);
            if (fd >= 0) close(fd);
            snprintf(resp, sizeof(resp), "{\"icc0\":%s,\"icsm\":%s,\"icc0_open\":%s}\n",
                     icc_ok ? "true" : "false", icsm_ok ? "true" : "false",
                     open_ok ? "true" : "false");
            write_all(cfd, resp, strlen(resp));
        } else if (strcmp(line, "CAM_PARAMS") == 0) {
            build_cam_params_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strcmp(line, "SD_LIST") == 0) {
            build_sd_list_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "SD_GET ", 7) == 0) {
            handle_sd_get(cfd, line + 7);
        } else if (strncmp(line, "SD_THUMB ", 9) == 0) {
            const char *rel = line + 9;
            if (!is_safe_relpath(rel)) { write_all(cfd, "ERR invalid_path\n", 17); continue; }
            char full[560]; snprintf(full, sizeof(full), "/mnt/sd1/%s", rel);
            unsigned char *tb = NULL; size_t tl = 0;
            if (extract_embedded_thumb(full, &tb, &tl) == 0) {
                char hdr[64]; int hl = snprintf(hdr, sizeof(hdr), "OK %zu\n", tl);
                write_all(cfd, hdr, (size_t)hl);
                write_all(cfd, tb, tl);
                free(tb);
            } else {
                write_all(cfd, "ERR no_thumb\n", 13);
            }
        } else if (strcmp(line, "SHUTTER") == 0 || strncmp(line, "SHUTTER ", 8) == 0) {
            if (!oh_feat_is_on("rtos_remote_ctrl")) {
                write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"rtos_remote_ctrl\"}\n", 58);
                continue;
            }
            const char *act = (line[7] == ' ') ? (line + 8) : "press";
            int sent = send_icc_cmd(0x1001, act);
            if (strcmp(act, "press") == 0) g_cam.shutter_count++;
            snprintf(resp, sizeof(resp),
                     "{\"ok\":true,\"action\":\"%s\",\"iccSent\":%s,\"shutterCount\":%d}\n",
                     act, sent ? "true" : "false", g_cam.shutter_count);
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "SET_PARAM ", 10) == 0) {
            char k[32] = {0}, v[64] = {0};
            if (sscanf(line + 10, "%31s %63s", k, v) == 2) {
                if (strcmp(k, "iso") == 0) snprintf(g_cam.iso, sizeof(g_cam.iso), "%s", v);
                else if (strcmp(k, "aperture") == 0) snprintf(g_cam.aperture, sizeof(g_cam.aperture), "%s", v);
                else if (strcmp(k, "shutter") == 0) snprintf(g_cam.shutter, sizeof(g_cam.shutter), "%s", v);
                else if (strcmp(k, "wb") == 0) snprintf(g_cam.wb, sizeof(g_cam.wb), "%s", v);
                else if (strcmp(k, "lut") == 0) snprintf(g_cam.active_lut, sizeof(g_cam.active_lut), "%s", v);
                char kv[100];
                snprintf(kv, sizeof(kv), "%s=%s", k, v);
                int sent = send_icc_cmd(0x1002, kv);
                snprintf(resp, sizeof(resp), "{\"ok\":true,\"key\":\"%s\",\"value\":\"%s\",\"iccSent\":%s}\n",
                         k, v, sent ? "true" : "false");
                write_all(cfd, resp, strlen(resp));
            } else {
                write_all(cfd, "{\"error\":\"usage: SET_PARAM <key> <value>\"}\n", 43);
            }
        } else if (strcmp(line, "LUT_LIST") == 0) {
            build_lut_list_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "LUT_PUT ", 8) == 0) {
            handle_lut_put(cfd, fp, line + 8);
        } else if (strncmp(line, "AF_POINT ", 9) == 0) {
            if (!oh_feat_is_on("rtos_remote_ctrl")) { write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"rtos_remote_ctrl\"}\n", 58); continue; }
            int x = 500, y = 500;
            if (sscanf(line + 9, "%d %d", &x, &y) == 2) {
                g_cap.af_x = x; g_cap.af_y = y;
                char p[32]; snprintf(p, sizeof(p), "%d,%d", x, y);
                int sent = send_icc_cmd(ICC_CMD_AF_POINT, p);
                snprintf(resp, sizeof(resp), "{\"ok\":true,\"afPoint\":[%d,%d],\"iccSent\":%s}\n", x, y, sent ? "true" : "false");
                write_all(cfd, resp, strlen(resp));
            }
        } else if (strncmp(line, "FOCUS_STACK ", 12) == 0) {
            if (!oh_feat_is_on("rtos_remote_ctrl")) { write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"rtos_remote_ctrl\"}\n", 58); continue; }
            int shots = 5, step = 10;
            sscanf(line + 12, "%d %d", &shots, &step);
            cap_run_focus_stack(cfd, shots, step);
        } else if (strncmp(line, "TIMELAPSE ", 10) == 0) {
            if (!oh_feat_is_on("rtos_remote_ctrl")) { write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"rtos_remote_ctrl\"}\n", 58); continue; }
            int shots = 3, ms = 100;
            sscanf(line + 10, "%d %d", &shots, &ms);
            cap_run_timelapse(cfd, shots, ms);
        } else if (strncmp(line, "REC ", 4) == 0) {
            if (!oh_feat_is_on("rtos_remote_ctrl")) { write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"rtos_remote_ctrl\"}\n", 58); continue; }
            g_cap.recording = (strcmp(line + 4, "start") == 0) ? 1 : 0;
            int sent = send_icc_cmd(ICC_CMD_REC_CTRL, g_cap.recording ? "start" : "stop");
            snprintf(resp, sizeof(resp), "{\"ok\":true,\"recording\":%s,\"iccSent\":%s}\n",
                     g_cap.recording ? "true" : "false", sent ? "true" : "false");
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "OSD_SET ", 8) == 0) {
            if (!oh_feat_is_on("osd_overlay")) { write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"osd_overlay\"}\n", 53); continue; }
            char text[128] = {0}, qr[192] = {0};
            const char *sep = strchr(line + 8, '|');
            if (sep) {
                size_t tl = (size_t)(sep - (line + 8));
                if (tl >= sizeof(text)) tl = sizeof(text) - 1;
                memcpy(text, line + 8, tl);
                snprintf(qr, sizeof(qr), "%s", sep + 1);
            } else {
                snprintf(text, sizeof(text), "%.127s", line + 8);
            }
            sanitize_json_str(text);
            sanitize_json_str(qr);
            cap_set_osd(cfd, text, qr);
        } else if (strcmp(line, "TELEMETRY") == 0) {
            cap_build_telemetry_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "FN_BIND ", 8) == 0) {
            snprintf(g_cap.fn1_action, sizeof(g_cap.fn1_action), "%.60s", line + 8);
            snprintf(resp, sizeof(resp), "{\"ok\":true,\"fn1Action\":\"%s\"}\n", g_cap.fn1_action);
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "WIFI_POWER ", 11) == 0) {
            g_cap.wifi_powered = (strcmp(line + 11, "on") == 0) ? 1 : 0;
            int sent = send_icc_cmd(ICC_CMD_WIFI_POWER, g_cap.wifi_powered ? "on" : "off");
            snprintf(resp, sizeof(resp), "{\"ok\":true,\"wifiPowered\":%s,\"iccSent\":%s}\n",
                     g_cap.wifi_powered ? "true" : "false", sent ? "true" : "false");
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "SD_ARB ", 7) == 0) {
            cap_sd_arbitrate(cfd, line + 7);
        } else if (strncmp(line, "GYRO_CAPTURE", 12) == 0) {
            if (!oh_feat_is_on("gyro_logger")) { write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"gyro_logger\"}\n", 53); continue; }
            int samples = 50;
            if (line[12] == ' ') samples = atoi(line + 13);
            cap_gyro_capture(cfd, samples);
            oh_hilog(0xD006, 'I', "Gyro", "Captured %d IBIS samples", samples);
        } else if (strncmp(line, "PAIR_REQ ", 9) == 0) {
            char peer[64] = {0}, pin[32] = {0};
            if (sscanf(line + 9, "%63s %31s", peer, pin) == 2) {
                int ok = hichain_pair(peer, pin, resp, sizeof(resp));
                oh_hilog(0xD001, ok ? 'I' : 'W', "HiChain", "Pair peer=%s ok=%d", peer, ok);
                write_all(cfd, resp, strlen(resp));
            } else {
                write_all(cfd, "{\"error\":\"usage: PAIR_REQ <peerId> <pin>\"}\n", 43);
            }
        } else if (strncmp(line, "AUTH ", 5) == 0) {
            int ok = hichain_verify_token(line + 5);
            oh_hilog(0xD001, ok ? 'I' : 'W', "HiChain", "Token verify ok=%d", ok);
            snprintf(resp, sizeof(resp), "{\"authenticated\":%s}\n", ok ? "true" : "false");
            write_all(cfd, resp, strlen(resp));
        } else if (strcmp(line, "SAMGR") == 0) {
            oh_samgr_list_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "KV_PUT ", 7) == 0) {
            char k[48] = {0}, v[128] = {0};
            if (sscanf(line + 7, "%47s %127s", k, v) == 2) {
                sanitize_json_str(k);
                sanitize_json_str(v);
                long ver = oh_kv_put(k, v);
                oh_hilog(0xD005, 'I', "DistKV", "PUT %s=%s (v%ld)", k, v, ver);
                snprintf(resp, sizeof(resp), "{\"ok\":true,\"key\":\"%s\",\"value\":\"%s\",\"ver\":%ld}\n", k, v, ver);
                write_all(cfd, resp, strlen(resp));
            }
        } else if (strncmp(line, "KV_GET ", 7) == 0) {
            const char *v = oh_kv_get(line + 7);
            if (v) snprintf(resp, sizeof(resp), "{\"found\":true,\"key\":\"%s\",\"value\":\"%s\"}\n", line + 7, v);
            else   snprintf(resp, sizeof(resp), "{\"found\":false,\"key\":\"%s\"}\n", line + 7);
            write_all(cfd, resp, strlen(resp));
        } else if (strcmp(line, "KV_SYNC") == 0) {
            oh_kv_dump_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "HILOG", 5) == 0) {
            int n = (line[5] == ' ') ? atoi(line + 6) : 20;
            oh_hilog_dump_json(resp, sizeof(resp), n);
            write_all(cfd, resp, strlen(resp));
        } else if (strcmp(line, "SECURITY") == 0) {
            oh_security_status_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strcmp(line, "MENU_LIST") == 0) {
            oh_feat_dump_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "MENU_SET ", 9) == 0) {
            char k[64] = {0}; int v = 0;
            if (sscanf(line + 9, "%63s %d", k, &v) == 2 && oh_feat_set(k, v)) {
                oh_hilog(0xD000, 'I', "Menu", "Feature %s -> %s", k, v ? "ON" : "OFF");
                snprintf(resp, sizeof(resp), "{\"ok\":true,\"key\":\"%s\",\"enabled\":%s}\n", k, v ? "true" : "false");
                write_all(cfd, resp, strlen(resp));
            } else {
                write_all(cfd, "{\"error\":\"unknown_feature\"}\n", 28);
            }
        } else if (strcmp(line, "HWMAP") == 0) {
            if (!oh_feat_is_on("hwmap_probe")) { write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"hwmap_probe\"}\n", 53); continue; }
            oh_hwmap_dump_json(resp, sizeof(resp));
            write_all(cfd, resp, strlen(resp));
        } else if (strncmp(line, "NAS_SYNC ", 9) == 0) {
            if (!oh_feat_is_on("nas_auto_sync")) { write_all(cfd, "{\"error\":\"feature_disabled\",\"feature\":\"nas_auto_sync\"}\n", 55); continue; }
            run_nas_sync_cmd(cfd, line + 9);
        } else if (strcmp(line, "QUIT") == 0) {
            break;
        } else {
            write_all(cfd, "{\"error\":\"unknown_cmd\"}\n", 24);
        }
    }
    fclose(fp);
}

static const char *http_reason(int code)
{
    switch (code) {
    case 200: return "OK";
    case 204: return "No Content";
    case 400: return "Bad Request";
    case 403: return "Forbidden";
    case 404: return "Not Found";
    case 405: return "Method Not Allowed";
    default:  return "Internal Server Error";
    }
}

/* Lightweight Embedded HTTP REST & Media Server on TCP:8080 */
static void send_http_json(int cfd, int code, const char *body)
{
    char hdr[512];
    int hlen = snprintf(hdr, sizeof(hdr),
                        "HTTP/1.1 %d %s\r\n"
                        "Content-Type: application/json\r\n"
                        "Access-Control-Allow-Origin: *\r\n"
                        "Content-Length: %zu\r\n"
                        "Connection: close\r\n\r\n",
                        code, http_reason(code), strlen(body));
    write_all(cfd, hdr, (size_t)hlen);
    write_all(cfd, body, strlen(body));
}

static void handle_webdav_sd1(int cfd, const char *method, const char *path)
{
    /* Distributed File Server (#2): read-only WebDAV at /dav/ -> /mnt/sd1/ */
    const char *rel = path + 4; /* after "/dav" */
    while (*rel == '/') rel++;
    if (rel[0] && !is_safe_relpath(rel)) {
        send_http_json(cfd, 403, "{\"error\":\"forbidden\"}\n");
        return;
    }
    char full[560];
    if (rel[0]) snprintf(full, sizeof(full), "/mnt/sd1/%s", rel);
    else        snprintf(full, sizeof(full), "/mnt/sd1");

    if (strcmp(method, "OPTIONS") == 0) {
        const char *o = "HTTP/1.1 200 OK\r\nDAV: 1,2\r\nAllow: OPTIONS, PROPFIND, GET, HEAD\r\n"
                        "MS-Author-Via: DAV\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
        write_all(cfd, o, strlen(o));
        return;
    }
    struct stat st;
    if (stat(full, &st) != 0) {
        send_http_json(cfd, 404, "{\"error\":\"not_found\"}\n");
        return;
    }
    if (strcmp(method, "PROPFIND") == 0) {
        static char xml[32768];
        size_t pos = (size_t)snprintf(xml, sizeof(xml),
            "<?xml version=\"1.0\" encoding=\"utf-8\"?><D:multistatus xmlns:D=\"DAV:\">");
        pos += (size_t)snprintf(xml + pos, sizeof(xml) - pos,
            "<D:response><D:href>%s</D:href><D:propstat><D:prop>"
            "<D:resourcetype>%s</D:resourcetype><D:getcontentlength>%lld</D:getcontentlength>"
            "</D:prop><D:status>HTTP/1.1 200 OK</D:status></D:propstat></D:response>",
            path, S_ISDIR(st.st_mode) ? "<D:collection/>" : "", (long long)st.st_size);
        if (S_ISDIR(st.st_mode)) {
            DIR *d = opendir(full);
            if (d) {
                struct dirent *de;
                while ((de = readdir(d)) != NULL) {
                    if (de->d_name[0] == '.') continue;
                    char cf[900];
                    struct stat cst;
                    snprintf(cf, sizeof(cf), "%s/%.240s", full, de->d_name);
                    if (stat(cf, &cst) != 0) continue;
                    const char *sep = (path[strlen(path)-1] == '/') ? "" : "/";
                    int n = snprintf(xml + pos, sizeof(xml) - pos,
                        "<D:response><D:href>%s%s%s%s</D:href><D:propstat><D:prop>"
                        "<D:resourcetype>%s</D:resourcetype><D:getcontentlength>%lld</D:getcontentlength>"
                        "</D:prop><D:status>HTTP/1.1 200 OK</D:status></D:propstat></D:response>",
                        path, sep, de->d_name, S_ISDIR(cst.st_mode) ? "/" : "",
                        S_ISDIR(cst.st_mode) ? "<D:collection/>" : "", (long long)cst.st_size);
                    if (n > 0 && pos + (size_t)n < sizeof(xml) - 64) pos += (size_t)n;
                }
                closedir(d);
            }
        }
        pos += (size_t)snprintf(xml + pos, sizeof(xml) - pos, "</D:multistatus>");
        char hdr[256];
        int hlen = snprintf(hdr, sizeof(hdr),
            "HTTP/1.1 207 Multi-Status\r\nContent-Type: application/xml; charset=utf-8\r\n"
            "Content-Length: %zu\r\nConnection: close\r\n\r\n", pos);
        write_all(cfd, hdr, (size_t)hlen);
        write_all(cfd, xml, pos);
        oh_hilog(0xD003, 'I', "DistFile", "PROPFIND %s", path);
        return;
    }
    if ((strcmp(method, "GET") == 0 || strcmp(method, "HEAD") == 0) && S_ISREG(st.st_mode)) {
        if (strcmp(method, "GET") == 0) {
            if (fork() == 0) {
                char hdr[256];
                int hlen = snprintf(hdr, sizeof(hdr),
                    "HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\n"
                    "Content-Length: %lld\r\nConnection: close\r\n\r\n", (long long)st.st_size);
                write_all(cfd, hdr, (size_t)hlen);
                int fd = open(full, O_RDONLY);
                if (fd >= 0) {
                    static unsigned char b[65536];
                    ssize_t rn;
                    while ((rn = read(fd, b, sizeof(b))) > 0)
                        if (write_all(cfd, b, (size_t)rn) != 0) break;
                    close(fd);
                }
                close(cfd);
                _exit(0);
            }
            return;
        }
        char hdr[256];
        int hlen = snprintf(hdr, sizeof(hdr),
            "HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\n"
            "Content-Length: %lld\r\nConnection: close\r\n\r\n", (long long)st.st_size);
        write_all(cfd, hdr, (size_t)hlen);
        return;
    }
    send_http_json(cfd, 405, "{\"error\":\"read_only_distributed_fs\"}\n");
}

static void handle_http_client(int cfd)
{
    char req[1024];
    ssize_t n = read(cfd, req, sizeof(req) - 1);
    if (n <= 0) { close(cfd); return; }
    req[n] = '\0';

    char method[16] = {0}, path[512] = {0};
    sscanf(req, "%15s %511s", method, path);

    static char body[16384];
    if (strncmp(path, "/dav", 4) == 0 && (path[4] == '\0' || path[4] == '/')) {
        if (!oh_feat_is_on("webdav_sd1")) {
            send_http_json(cfd, 403, "{\"error\":\"feature_disabled\",\"feature\":\"webdav_sd1\"}\n");
            close(cfd);
            return;
        }
        handle_webdav_sd1(cfd, method, path);
        close(cfd);
        return;
    }
    if (strcmp(method, "OPTIONS") == 0) {
        const char *opt = "HTTP/1.1 204 No Content\r\nAccess-Control-Allow-Origin: *\r\n"
                          "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\nConnection: close\r\n\r\n";
        write_all(cfd, opt, strlen(opt));
    } else if (strcmp(path, "/") == 0) {
        const char *html =
            "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\n\r\n"
            "<!doctype html><html><head><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
            "<title>LUMIX DC-S5M2X OH-6.6 功能菜单</title>"
            "<style>body{font-family:system-ui;background:#111;color:#eee;max-width:760px;margin:20px auto;padding:0 16px}"
            ".row{display:flex;justify-content:space-between;align-items:center;padding:10px 12px;border:1px solid #2a2a2a;border-radius:8px;margin-bottom:8px;background:#181818}"
            ".tag{font-size:11px;color:#999;margin-left:6px}button{border:0;padding:6px 14px;border-radius:6px;cursor:pointer;font-weight:600}"
            ".on{background:#22c55e;color:#000}.off{background:#333;color:#ccc}a{color:#4ade80}"
            "pre{background:#181818;padding:12px;border-radius:8px;overflow:auto;font-size:12px}</style></head><body>"
            "<h2>LUMIX DC-S5M2X · OpenHarmony 功能开关菜单</h2>"
            "<p style='color:#aaa;font-size:13px'>所有鸿蒙侧扩展功能默认关闭，按需开启以省电并收窄攻击面。</p>"
            "<div id=menu>Loading...</div>"
            "<p style='margin-top:14px;font-size:13px'><button class=on onclick=\"fetch('/api/hwmap').then(r=>r.json()).then(d=>document.getElementById('out').textContent=JSON.stringify(d,null,2))\">刷新 443 全硬件全景 (12域)</button> "
            "<a href='/api/menu'>/api/menu</a> · <a href='/api/hwmap'>/api/hwmap</a> · "
            "<a href='/api/telemetry'>/api/telemetry</a> · <a href='/api/samgr'>/api/samgr</a> · <a href='/api/hilog'>/api/hilog</a> · "
            "<a href='/dav/'>/dav/</a></p><pre id=out></pre>"
            "<script>"
            "async function load(){const d=await(await fetch('/api/menu')).json();const el=document.getElementById('menu');el.innerHTML='';"
            "d.features.forEach(f=>{const r=document.createElement('div');r.className='row';"
            "r.innerHTML=`<div><b>${f.label}</b><span class=tag>[${f.key}]</span></div>"
            "<button class='${f.enabled?'on':'off'}' onclick=\"tog('${f.key}',${f.enabled?0:1})\">${f.enabled?'已开启':'已关闭'}</button>`;el.appendChild(r);});}"
            "async function tog(k,v){const r=await(await fetch(`/api/menu/toggle?key=${k}&on=${v}`,{method:'POST'})).json();"
            "document.getElementById('out').textContent=JSON.stringify(r,null,2);load();}load();"
            "</script></body></html>";
        write_all(cfd, html, strlen(html));
    } else if (strcmp(path, "/api/menu") == 0) {
        oh_feat_dump_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strncmp(path, "/api/menu/toggle?", 17) == 0) {
        char key[64] = {0}; int on = 0;
        const char *kp = strstr(path, "key=");
        const char *op = strstr(path, "on=");
        if (kp && op) {
            sscanf(kp + 4, "%63[^&]", key);
            on = atoi(op + 3) ? 1 : 0;
            if (oh_feat_set(key, on)) {
                oh_hilog(0xD000, 'I', "Menu", "HTTP toggle %s -> %s", key, on ? "ON" : "OFF");
                snprintf(body, sizeof(body), "{\"ok\":true,\"key\":\"%s\",\"enabled\":%s}\n", key, on ? "true" : "false");
                send_http_json(cfd, 200, body);
            } else {
                send_http_json(cfd, 404, "{\"error\":\"unknown_feature\"}\n");
            }
        } else {
            send_http_json(cfd, 400, "{\"error\":\"missing_params\"}\n");
        }
    } else if (strcmp(path, "/api/hwmap") == 0) {
        if (!oh_feat_is_on("hwmap_probe")) {
            send_http_json(cfd, 403, "{\"error\":\"feature_disabled\",\"feature\":\"hwmap_probe\"}\n");
        } else {
            oh_hwmap_dump_json(body, sizeof(body));
            send_http_json(cfd, 200, body);
        }
    } else if (strcmp(path, "/api/info") == 0) {
        build_discovery_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/params") == 0) {
        build_cam_params_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/sd/list") == 0) {
        build_sd_list_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/luts") == 0) {
        build_lut_list_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/telemetry") == 0) {
        cap_build_telemetry_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/samgr") == 0) {
        oh_samgr_list_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/kv") == 0) {
        oh_kv_dump_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/hilog") == 0) {
        oh_hilog_dump_json(body, sizeof(body), 30);
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/security") == 0) {
        oh_security_status_json(body, sizeof(body));
        send_http_json(cfd, 200, body);
    } else if (strcmp(path, "/api/liveview.mjpeg") == 0) {
        if (!oh_feat_is_on("liveview_mjpeg")) {
            send_http_json(cfd, 403, "{\"error\":\"feature_disabled\",\"feature\":\"liveview_mjpeg\"}\n");
        } else {
            pid_t pid = fork();
            if (pid == 0) {
                cap_serve_mjpeg_http(cfd, 0);
                close(cfd);
                _exit(0);
            }
        }
    } else if (strcmp(path, "/api/liveview.jpg") == 0) {
        if (!oh_feat_is_on("liveview_mjpeg")) {
            send_http_json(cfd, 403, "{\"error\":\"feature_disabled\",\"feature\":\"liveview_mjpeg\"}\n");
        } else {
            char hdr[256];
            int hlen = snprintf(hdr, sizeof(hdr),
                                "HTTP/1.1 200 OK\r\nContent-Type: image/jpeg\r\n"
                                "Access-Control-Allow-Origin: *\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
                                sizeof(kFallbackJpeg));
            write_all(cfd, hdr, (size_t)hlen);
            write_all(cfd, kFallbackJpeg, sizeof(kFallbackJpeg));
        }
    } else if (strcmp(path, "/api/gyro/latest") == 0) {
        if (!oh_feat_is_on("gyro_logger")) {
            send_http_json(cfd, 403, "{\"error\":\"feature_disabled\",\"feature\":\"gyro_logger\"}\n");
        } else if (!g_cap.gyro_last_file[0] || !file_exists(g_cap.gyro_last_file)) {
            send_http_json(cfd, 404, "{\"error\":\"no_gyro_log\"}\n");
        } else {
            int fd = open(g_cap.gyro_last_file, O_RDONLY);
            struct stat st;
            if (fd >= 0 && fstat(fd, &st) == 0) {
                char hdr[256];
                int hlen = snprintf(hdr, sizeof(hdr),
                                    "HTTP/1.1 200 OK\r\nContent-Type: text/csv\r\n"
                                    "Access-Control-Allow-Origin: *\r\nContent-Length: %lld\r\nConnection: close\r\n\r\n",
                                    (long long)st.st_size);
                write_all(cfd, hdr, (size_t)hlen);
                unsigned char gbuf[4096];
                ssize_t gn;
                while ((gn = read(fd, gbuf, sizeof(gbuf))) > 0)
                    write_all(cfd, gbuf, (size_t)gn);
                close(fd);
            }
        }
    } else if (strcmp(method, "POST") == 0 && strcmp(path, "/api/shutter") == 0) {
        if (!oh_feat_is_on("rtos_remote_ctrl")) {
            send_http_json(cfd, 403, "{\"error\":\"feature_disabled\",\"feature\":\"rtos_remote_ctrl\"}\n");
        } else {
            int sent = send_icc_cmd(0x1001, "press");
            g_cam.shutter_count++;
            snprintf(body, sizeof(body),
                     "{\"ok\":true,\"action\":\"press\",\"iccSent\":%s,\"shutterCount\":%d}\n",
                     sent ? "true" : "false", g_cam.shutter_count);
            send_http_json(cfd, 200, body);
        }
    } else if (strncmp(path, "/api/sd/thumb/", 14) == 0) {
        const char *rel = path + 14;
        if (!is_safe_relpath(rel)) {
            send_http_json(cfd, 400, "{\"error\":\"invalid_path\"}\n");
            close(cfd); return;
        }
        char full[560];
        snprintf(full, sizeof(full), "/mnt/sd1/%s", rel);
        unsigned char *tb = NULL; size_t tl = 0;
        if (extract_embedded_thumb(full, &tb, &tl) != 0) {
            send_http_json(cfd, 404, "{\"error\":\"no_embedded_thumb\"}\n");
            close(cfd); return;
        }
        char hdr[256];
        int hlen = snprintf(hdr, sizeof(hdr),
                            "HTTP/1.1 200 OK\r\nContent-Type: image/jpeg\r\n"
                            "Access-Control-Allow-Origin: *\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n", tl);
        write_all(cfd, hdr, (size_t)hlen);
        write_all(cfd, tb, tl);
        free(tb);
    } else if (strncmp(path, "/api/sd/file/", 13) == 0) {
        const char *rel = path + 13;
        if (!is_safe_relpath(rel)) {
            send_http_json(cfd, 400, "{\"error\":\"invalid_path\"}\n");
            close(cfd);
            return;
        }
        char full[560];
        struct stat st;
        snprintf(full, sizeof(full), "/mnt/sd1/%s", rel);
        if (stat(full, &st) != 0 || !S_ISREG(st.st_mode)) {
            send_http_json(cfd, 404, "{\"error\":\"not_found\"}\n");
            close(cfd);
            return;
        }
        int fd = open(full, O_RDONLY);
        if (fd < 0) {
            send_http_json(cfd, 500, "{\"error\":\"open_failed\"}\n");
            close(cfd);
            return;
        }
        const char *ctype = "application/octet-stream";
        if (strstr(rel, ".JPG") || strstr(rel, ".jpg") || strstr(rel, ".JPEG"))
            ctype = "image/jpeg";
        if (fork() == 0) {
            char hdr[512];
            int hlen = snprintf(hdr, sizeof(hdr),
                                "HTTP/1.1 200 OK\r\n"
                                "Content-Type: %s\r\n"
                                "Access-Control-Allow-Origin: *\r\n"
                                "Content-Length: %lld\r\n"
                                "Connection: close\r\n\r\n",
                                ctype, (long long)st.st_size);
            write_all(cfd, hdr, (size_t)hlen);
            static unsigned char fbuf[65536];
            ssize_t rn;
            while ((rn = read(fd, fbuf, sizeof(fbuf))) > 0) {
                if (write_all(cfd, fbuf, (size_t)rn) != 0) break;
            }
            close(fd);
            close(cfd);
            _exit(0);
        }
        close(fd);
    } else {
        send_http_json(cfd, 404, "{\"error\":\"not_found\"}\n");
    }
    close(cfd);
}

static int bind_tcp(int port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons((uint16_t)port);
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0 || listen(fd, 8) < 0) {
        close(fd);
        return -1;
    }
    return fd;
}

int main(void)
{
    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);
    signal(SIGPIPE, SIG_IGN);
    signal(SIGCHLD, SIG_IGN);

    int ufd = socket(AF_INET, SOCK_DGRAM, 0);
    int opt = 1;
    setsockopt(ufd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    setsockopt(ufd, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt));
    struct sockaddr_in uaddr;
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sin_family = AF_INET;
    uaddr.sin_addr.s_addr = INADDR_ANY;
    uaddr.sin_port = htons(DSOFTBUS_COAP_PORT);
    if (bind(ufd, (struct sockaddr *)&uaddr, sizeof(uaddr)) < 0) {
        perror("bind udp");
        return 1;
    }

    int tfd = bind_tcp(DSOFTBUS_SESSION_PORT);
    int hfd = bind_tcp(HTTP_API_PORT);
    if (tfd < 0 || hfd < 0) {
        perror("bind tcp");
        return 1;
    }

    oh_feat_load();
    oh_hilog(0xD001, 'I', "DSoftBus", "Server started (all 9 OH features default OFF)");
    printf("[OK] oh_dsoftbus_lite listening (UDP:%d CoAP, TCP:%d Control, HTTP:%d REST/DAV/Media)\n",
           DSOFTBUS_COAP_PORT, DSOFTBUS_SESSION_PORT, HTTP_API_PORT);
    fflush(stdout);

    while (g_running) {
        fd_set rfds;
        int maxfd = ufd;
        if (tfd > maxfd) maxfd = tfd;
        if (hfd > maxfd) maxfd = hfd;
        struct timeval tv = { .tv_sec = 2, .tv_usec = 0 };

        FD_ZERO(&rfds);
        FD_SET(ufd, &rfds);
        FD_SET(tfd, &rfds);
        FD_SET(hfd, &rfds);

        if (select(maxfd + 1, &rfds, NULL, NULL, &tv) <= 0)
            continue;

        if (FD_ISSET(ufd, &rfds)) {
            unsigned char buf[512];
            char resp[512];
            struct sockaddr_in peer;
            socklen_t plen = sizeof(peer);
            ssize_t rn = recvfrom(ufd, buf, sizeof(buf) - 1, 0, (struct sockaddr *)&peer, &plen);
            if (rn > 0 && oh_feat_is_on("dsoftbus_coap")) {
                build_discovery_json(resp, sizeof(resp));
                if (coap_is_binary_packet(buf, rn)) {
                    unsigned char cresp[768];
                    ssize_t clen = coap_build_response(buf, rn, resp, cresp, sizeof(cresp));
                    if (clen > 0)
                        (void)sendto(ufd, cresp, (size_t)clen, 0, (struct sockaddr *)&peer, plen);
                } else {
                    (void)sendto(ufd, resp, strlen(resp), 0, (struct sockaddr *)&peer, plen);
                }
            }
        }
        if (FD_ISSET(tfd, &rfds)) {
            int cfd = accept(tfd, NULL, NULL);
            if (cfd >= 0) handle_tcp_client(cfd);
        }
        if (FD_ISSET(hfd, &rfds)) {
            int cfd = accept(hfd, NULL, NULL);
            if (cfd >= 0) handle_http_client(cfd);
        }
    }

    close(ufd);
    close(tfd);
    close(hfd);
    return 0;
}
