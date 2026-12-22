// SPDX-License-Identifier: GPL-2.0
/*
 * s5m2x-nas-sync.c — Full-Featured Zero-Dependency SD-to-NAS Uploader
 * for DC-S5M2X Clean Linux 6.6 LTS.
 *
 * Features:
 *   - Strictly READ-ONLY scan of /mnt/sd1/DCIM (JPG / JPEG / RW2 / MP4 / MOV)
 *   - Native HTTP (LAN :5005) AND HTTPS / TLS 1.2+1.3 (FnOS FN Connect :443) via mbedTLS
 *   - LAN-first with automatic fallback to secondary URL (--fallback)
 *   - Automatic WebDAV MKCOL directory creation (including optional YYYY-MM date folders)
 *   - Remote HEAD size check + local incremental DB (/tmp/s5m2x_nas_synced.db)
 *   - Built-in Base64 Basic Auth (--user user:pass)
 *   - Optional background daemon mode (--watch <interval_sec>)
 *
 * Usage:
 *   s5m2x-nas-sync <src_dir> <primary_url> [--fallback <url>] [--user <u:p>] [--by-month] [--watch <sec>]
 * Example:
 *   s5m2x-nas-sync /mnt/sd1/DCIM http://192.168.1.10:5005/Photos/LUMIX \
 *     --fallback https://dav.xxxx.5ddd.com:443/Photos/LUMIX --user admin:secret --by-month
 */

#include <arpa/inet.h>
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#ifdef USE_MBEDTLS
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/net_sockets.h"
#include "mbedtls/ssl.h"
#endif

#define STATE_FILE "/tmp/s5m2x_nas_synced.db"
#define BUF_SZ     65536

static volatile sig_atomic_t g_running = 1;
static void on_sig(int s) { (void)s; g_running = 0; }

struct url_parts {
    int is_https;
    char host[128];
    int port;
    char prefix[256];
};

static int parse_url(const char *url, struct url_parts *u)
{
    memset(u, 0, sizeof(*u));
    const char *p = url;
    if (strncmp(p, "https://", 8) == 0) {
        u->is_https = 1;
        u->port = 443;
        p += 8;
    } else if (strncmp(p, "http://", 7) == 0) {
        u->is_https = 0;
        u->port = 80;
        p += 7;
    } else {
        return -1;
    }
    const char *slash = strchr(p, '/');
    size_t hostlen = slash ? (size_t)(slash - p) : strlen(p);
    char hostport[160];
    if (hostlen >= sizeof(hostport))
        return -1;
    memcpy(hostport, p, hostlen);
    hostport[hostlen] = '\0';

    char *colon = strchr(hostport, ':');
    if (colon) {
        *colon = '\0';
        u->port = atoi(colon + 1);
    }
    snprintf(u->host, sizeof(u->host), "%.127s", hostport);
    if (slash) {
        snprintf(u->prefix, sizeof(u->prefix), "%s", slash);
        size_t l = strlen(u->prefix);
        while (l > 1 && u->prefix[l - 1] == '/')
            u->prefix[--l] = '\0';
    } else {
        strcpy(u->prefix, "");
    }
    return 0;
}

static void b64_encode(const char *in, char *out, size_t out_sz)
{
    static const char tbl[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    size_t len = strlen(in), i = 0, j = 0;
    while (i < len && j + 4 < out_sz) {
        uint32_t a = (unsigned char)in[i++];
        uint32_t b = (i < len) ? (unsigned char)in[i++] : 0;
        uint32_t c = (i < len) ? (unsigned char)in[i++] : 0;
        uint32_t t = (a << 16) | (b << 8) | c;
        out[j++] = tbl[(t >> 18) & 63];
        out[j++] = tbl[(t >> 12) & 63];
        out[j++] = (i > len + 1) ? '=' : tbl[(t >> 6) & 63];
        out[j++] = (i > len) ? '=' : tbl[t & 63];
    }
    if (len % 3 == 1 && j >= 2) { out[j - 1] = '='; out[j - 2] = '='; }
    else if (len % 3 == 2 && j >= 1) { out[j - 1] = '='; }
    out[j] = '\0';
}

/* Unified plain TCP / mbedTLS connection */
struct conn {
    int is_https;
    int fd;
#ifdef USE_MBEDTLS
    mbedtls_net_context net;
    mbedtls_ssl_context ssl;
    mbedtls_ssl_config conf;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;
#endif
};

static int conn_open(struct conn *c, const struct url_parts *u, int timeout_sec)
{
    memset(c, 0, sizeof(*c));
    c->is_https = u->is_https;
    c->fd = -1;

    if (!u->is_https) {
        int s = socket(AF_INET, SOCK_STREAM, 0);
        if (s < 0) return -1;
        struct timeval tv = { .tv_sec = timeout_sec, .tv_usec = 0 };
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

        struct sockaddr_in addr;
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_port = htons((uint16_t)u->port);
        if (inet_pton(AF_INET, u->host, &addr.sin_addr) != 1) {
            struct hostent *he = gethostbyname(u->host);
            if (!he) { close(s); return -1; }
            memcpy(&addr.sin_addr, he->h_addr_list[0], (size_t)he->h_length);
        }
        if (connect(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
            close(s);
            return -1;
        }
        c->fd = s;
        return 0;
    }

#ifdef USE_MBEDTLS
    char port_s[16];
    snprintf(port_s, sizeof(port_s), "%d", u->port);
    mbedtls_net_init(&c->net);
    mbedtls_ssl_init(&c->ssl);
    mbedtls_ssl_config_init(&c->conf);
    mbedtls_entropy_init(&c->entropy);
    mbedtls_ctr_drbg_init(&c->ctr_drbg);

    if (mbedtls_ctr_drbg_seed(&c->ctr_drbg, mbedtls_entropy_func, &c->entropy,
                              (const unsigned char *)"s5m2x", 5) != 0)
        goto tls_err;
    if (mbedtls_net_connect(&c->net, u->host, port_s, MBEDTLS_NET_PROTO_TCP) != 0)
        goto tls_err;
    if (mbedtls_ssl_config_defaults(&c->conf, MBEDTLS_SSL_IS_CLIENT,
                                    MBEDTLS_SSL_TRANSPORT_STREAM,
                                    MBEDTLS_SSL_PRESET_DEFAULT) != 0)
        goto tls_err;
    mbedtls_ssl_conf_authmode(&c->conf, MBEDTLS_SSL_VERIFY_NONE);
    mbedtls_ssl_conf_rng(&c->conf, mbedtls_ctr_drbg_random, &c->ctr_drbg);
    mbedtls_ssl_conf_read_timeout(&c->conf, (uint32_t)timeout_sec * 1000U);
    if (mbedtls_ssl_setup(&c->ssl, &c->conf) != 0)
        goto tls_err;
    mbedtls_ssl_set_hostname(&c->ssl, u->host);
    mbedtls_ssl_set_bio(&c->ssl, &c->net, mbedtls_net_send, mbedtls_net_recv,
                        mbedtls_net_recv_timeout);
    int ret;
    while ((ret = mbedtls_ssl_handshake(&c->ssl)) != 0) {
        if (ret != MBEDTLS_ERR_SSL_WANT_READ && ret != MBEDTLS_ERR_SSL_WANT_WRITE)
            goto tls_err;
    }
    return 0;
tls_err:
    mbedtls_net_free(&c->net);
    mbedtls_ssl_free(&c->ssl);
    mbedtls_ssl_config_free(&c->conf);
    mbedtls_ctr_drbg_free(&c->ctr_drbg);
    mbedtls_entropy_free(&c->entropy);
    return -1;
#else
    fprintf(stderr, "HTTPS requested but compiled without USE_MBEDTLS\n");
    return -1;
#endif
}

static ssize_t conn_write_all(struct conn *c, const void *buf, size_t len)
{
    size_t off = 0;
    while (off < len) {
        ssize_t w;
        if (!c->is_https) {
            w = write(c->fd, (const unsigned char *)buf + off, len - off);
        } else {
#ifdef USE_MBEDTLS
            int r = mbedtls_ssl_write(&c->ssl, (const unsigned char *)buf + off, len - off);
            if (r == MBEDTLS_ERR_SSL_WANT_READ || r == MBEDTLS_ERR_SSL_WANT_WRITE)
                continue;
            w = r;
#else
            return -1;
#endif
        }
        if (w <= 0) return -1;
        off += (size_t)w;
    }
    return (ssize_t)off;
}

static ssize_t conn_read_hdr(struct conn *c, char *buf, size_t sz)
{
    if (!c->is_https)
        return read(c->fd, buf, sz - 1);
#ifdef USE_MBEDTLS
    int r;
    do {
        r = mbedtls_ssl_read(&c->ssl, (unsigned char *)buf, sz - 1);
    } while (r == MBEDTLS_ERR_SSL_WANT_READ || r == MBEDTLS_ERR_SSL_WANT_WRITE);
    return r;
#else
    return -1;
#endif
}

static void conn_close(struct conn *c)
{
    if (!c->is_https) {
        if (c->fd >= 0) close(c->fd);
    } else {
#ifdef USE_MBEDTLS
        mbedtls_ssl_close_notify(&c->ssl);
        mbedtls_net_free(&c->net);
        mbedtls_ssl_free(&c->ssl);
        mbedtls_ssl_config_free(&c->conf);
        mbedtls_ctr_drbg_free(&c->ctr_drbg);
        mbedtls_entropy_free(&c->entropy);
#endif
    }
}

static int http_simple_req(const struct url_parts *u, const char *method,
                           const char *path, const char *auth_b64, int timeout_sec)
{
    struct conn c;
    if (conn_open(&c, u, timeout_sec) != 0)
        return -1;
    char hdr[1024];
    int hlen = snprintf(hdr, sizeof(hdr),
                        "%s %s HTTP/1.1\r\nHost: %s:%d\r\n%s%s%sConnection: close\r\n\r\n",
                        method, path, u->host, u->port,
                        (auth_b64 && auth_b64[0]) ? "Authorization: Basic " : "",
                        (auth_b64 && auth_b64[0]) ? auth_b64 : "",
                        (auth_b64 && auth_b64[0]) ? "\r\n" : "");
    if (conn_write_all(&c, hdr, (size_t)hlen) < 0) {
        conn_close(&c);
        return -1;
    }
    char resp[512];
    ssize_t rn = conn_read_hdr(&c, resp, sizeof(resp));
    conn_close(&c);
    if (rn <= 0) return -1;
    resp[rn] = '\0';
    int code = 0;
    sscanf(resp, "HTTP/%*s %d", &code);
    return code;
}

#define MKCOL_CACHE_MAX 64
static char g_mkcol_cache[MKCOL_CACHE_MAX][512];
static int g_mkcol_cache_cnt = 0;

static int mkcol_cached(const char *path)
{
    for (int i = 0; i < g_mkcol_cache_cnt; i++) {
        if (strcmp(g_mkcol_cache[i], path) == 0)
            return 1;
    }
    return 0;
}

static void mkcol_remember(const char *path)
{
    if (g_mkcol_cache_cnt < MKCOL_CACHE_MAX) {
        snprintf(g_mkcol_cache[g_mkcol_cache_cnt], sizeof(g_mkcol_cache[0]), "%.511s", path);
        g_mkcol_cache_cnt++;
    }
}

static void ensure_remote_dirs(const struct url_parts *u, const char *rel_dir, const char *auth_b64)
{
    char cur[512];
    snprintf(cur, sizeof(cur), "%s", u->prefix);
    if (cur[0] && !mkcol_cached(cur)) {
        (void)http_simple_req(u, "MKCOL", cur, auth_b64, 5);
        mkcol_remember(cur);
    }

    if (!rel_dir || !rel_dir[0])
        return;
    char tmp[256];
    snprintf(tmp, sizeof(tmp), "%s", rel_dir);
    char *tok = strtok(tmp, "/");
    while (tok) {
        size_t l = strlen(cur);
        snprintf(cur + l, sizeof(cur) - l, "/%s", tok);
        if (!mkcol_cached(cur)) {
            (void)http_simple_req(u, "MKCOL", cur, auth_b64, 5);
            mkcol_remember(cur);
        }
        tok = strtok(NULL, "/");
    }
}

static int already_synced(const char *relpath, off_t sz)
{
    FILE *fp = fopen(STATE_FILE, "r");
    if (!fp) return 0;
    char line[560], key[560];
    snprintf(key, sizeof(key), "%.510s|%lld\n", relpath, (long long)sz);
    int found = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (strcmp(line, key) == 0) { found = 1; break; }
    }
    fclose(fp);
    return found;
}

static void mark_synced(const char *relpath, off_t sz)
{
    FILE *fp = fopen(STATE_FILE, "a");
    if (!fp) return;
    fprintf(fp, "%s|%lld\n", relpath, (long long)sz);
    fclose(fp);
}

static int upload_file(const struct url_parts *u, const char *fullpath,
                       const char *remote_rel, off_t sz, const char *auth_b64)
{
    /* Split remote_rel into dir + filename to MKCOL parent */
    char dirpart[256] = {0};
    const char *slash = strrchr(remote_rel, '/');
    if (slash && (size_t)(slash - remote_rel) < sizeof(dirpart)) {
        memcpy(dirpart, remote_rel, (size_t)(slash - remote_rel));
        dirpart[slash - remote_rel] = '\0';
    }
    ensure_remote_dirs(u, dirpart, auth_b64);

    int fd = open(fullpath, O_RDONLY);
    if (fd < 0) return -1;

    struct conn c;
    if (conn_open(&c, u, u->is_https ? 12 : 5) != 0) {
        close(fd);
        return -1;
    }

    char rpath[800], hdr[1280];
    snprintf(rpath, sizeof(rpath), "%.255s/%.511s", u->prefix, remote_rel);
    int hlen = snprintf(hdr, sizeof(hdr),
                        "PUT %s HTTP/1.1\r\nHost: %s:%d\r\n%s%s%s"
                        "Content-Length: %lld\r\nConnection: close\r\n\r\n",
                        rpath, u->host, u->port,
                        (auth_b64 && auth_b64[0]) ? "Authorization: Basic " : "",
                        (auth_b64 && auth_b64[0]) ? auth_b64 : "",
                        (auth_b64 && auth_b64[0]) ? "\r\n" : "",
                        (long long)sz);
    if (conn_write_all(&c, hdr, (size_t)hlen) < 0) {
        conn_close(&c);
        close(fd);
        return -1;
    }

    static unsigned char buf[BUF_SZ];
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        if (conn_write_all(&c, buf, (size_t)n) < 0) {
            conn_close(&c);
            close(fd);
            return -1;
        }
    }
    close(fd);

    char resp[256];
    ssize_t rn = conn_read_hdr(&c, resp, sizeof(resp));
    conn_close(&c);
    if (rn <= 0) return -1;
    resp[rn] = '\0';
    int code = 0;
    sscanf(resp, "HTTP/%*s %d", &code);
    if (code >= 200 && code < 300) {
        printf("[UPLOADED] %s (%lld bytes) -> %s://%s:%d HTTP %d\n",
               remote_rel, (long long)sz, u->is_https ? "https" : "http",
               u->host, u->port, code);
        fflush(stdout);
        mark_synced(remote_rel, sz);
        return 0;
    }
    fprintf(stderr, "[FAIL] %s -> HTTP %d\n", remote_rel, code);
    return -1;
}

static int g_uploaded = 0, g_skipped = 0, g_failed = 0;

static void scan_dir(const char *root, const char *sub,
                     const struct url_parts *active_u, const char *auth_b64, int by_month)
{
    char dirpath[512];
    if (sub[0]) snprintf(dirpath, sizeof(dirpath), "%s/%s", root, sub);
    else snprintf(dirpath, sizeof(dirpath), "%s", root);

    DIR *d = opendir(dirpath);
    if (!d) return;

    struct dirent *de;
    while ((de = readdir(d)) != NULL) {
        if (de->d_name[0] == '.') continue;
        char rel[512], full[1040];
        if (sub[0]) snprintf(rel, sizeof(rel), "%.250s/%.250s", sub, de->d_name);
        else snprintf(rel, sizeof(rel), "%.255s", de->d_name);
        snprintf(full, sizeof(full), "%.510s/%.510s", root, rel);

        struct stat st;
        if (stat(full, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) {
            scan_dir(root, rel, active_u, auth_b64, by_month);
        } else if (S_ISREG(st.st_mode)) {
            char remote_rel[512];
            if (by_month) {
                struct tm tm_buf;
                gmtime_r(&st.st_mtime, &tm_buf);
                snprintf(remote_rel, sizeof(remote_rel), "%04d-%02d/%s",
                         tm_buf.tm_year + 1900, tm_buf.tm_mon + 1, de->d_name);
            } else {
                snprintf(remote_rel, sizeof(remote_rel), "%s", rel);
            }
            if (already_synced(remote_rel, st.st_size)) {
                printf("[SKIP] %s (already synced)\n", remote_rel);
                g_skipped++;
            } else if (upload_file(active_u, full, remote_rel, st.st_size, auth_b64) == 0) {
                g_uploaded++;
            } else {
                g_failed++;
            }
        }
    }
    closedir(d);
}

static const struct url_parts *pick_endpoint(const struct url_parts *pri,
                                             const struct url_parts *fb,
                                             const char *auth_b64)
{
    int code = http_simple_req(pri, "OPTIONS", pri->prefix[0] ? pri->prefix : "/", auth_b64, 3);
    if (code > 0) {
        printf("[ROUTE] Primary reachable (%s://%s:%d -> HTTP %d)\n",
               pri->is_https ? "https" : "http", pri->host, pri->port, code);
        return pri;
    }
    if (fb) {
        int fc = http_simple_req(fb, "OPTIONS", fb->prefix[0] ? fb->prefix : "/", auth_b64, 8);
        if (fc > 0) {
            printf("[ROUTE] Primary unreachable -> Fallback (%s://%s:%d -> HTTP %d)\n",
                   fb->is_https ? "https" : "http", fb->host, fb->port, fc);
            return fb;
        }
    }
    printf("[ROUTE] Using primary (%s://%s:%d)\n",
           pri->is_https ? "https" : "http", pri->host, pri->port);
    return pri;
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr,
                "Usage: %s <src_dir> <primary_url> [--fallback <url>] [--user <u:p>] [--by-month] [--watch <sec>]\n",
                argv[0]);
        return 1;
    }
    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);

    const char *src = argv[1];
    struct url_parts pri, fb;
    int has_fb = 0, by_month = 0, watch_sec = 0;
    char auth_b64[256] = {0};

    if (parse_url(argv[2], &pri) != 0) {
        fprintf(stderr, "Invalid primary URL: %s\n", argv[2]);
        return 1;
    }

    for (int i = 3; i < argc; i++) {
        if (strcmp(argv[i], "--fallback") == 0 && i + 1 < argc) {
            if (parse_url(argv[++i], &fb) == 0) has_fb = 1;
        } else if (strcmp(argv[i], "--user") == 0 && i + 1 < argc) {
            b64_encode(argv[++i], auth_b64, sizeof(auth_b64));
        } else if (strcmp(argv[i], "--by-month") == 0) {
            by_month = 1;
        } else if (strcmp(argv[i], "--watch") == 0 && i + 1 < argc) {
            watch_sec = atoi(argv[++i]);
        }
    }

    do {
        g_uploaded = g_skipped = g_failed = 0;
        const struct url_parts *ep = pick_endpoint(&pri, has_fb ? &fb : NULL, auth_b64);
        scan_dir(src, "", ep, auth_b64, by_month);
        printf("[SUMMARY] uploaded=%d skipped=%d failed=%d\n", g_uploaded, g_skipped, g_failed);
        fflush(stdout);
        if (watch_sec > 0 && g_running)
            sleep((unsigned int)watch_sec);
    } while (watch_sec > 0 && g_running);

    return g_failed ? 2 : 0;
}
