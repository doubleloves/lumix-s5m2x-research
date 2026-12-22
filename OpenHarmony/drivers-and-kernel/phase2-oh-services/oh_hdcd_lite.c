// SPDX-License-Identifier: GPL-2.0
/*
 * oh_hdcd_lite.c — Lightweight OpenHarmony Device Connector Daemon (hdcd-lite) (#4)
 *
 * Listens on standard OpenHarmony HDC TCP port 8710 and handles:
 *   TARGETS          -> returns OHOS target descriptor (S5M2X-MC8223X, Linux 6.6.166)
 *   SHELL <cmd>      -> executes command on camera and streams stdout/stderr back
 *   FILE_RECV <path> -> sends OK <bytes>\n<raw> for pulling files from camera
 *   FILE_SEND <path> <bytes>\n<raw> -> receives file onto camera (e.g. /tmp/)
 */

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <unistd.h>

#define HDCD_PORT 8710

static volatile sig_atomic_t g_run = 1;
static void on_sig(int s) { (void)s; g_run = 0; }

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

static void handle_client(int cfd)
{
    FILE *fp = fdopen(cfd, "r");
    if (!fp) { close(cfd); return; }
    char line[512];
    if (fgets(line, sizeof(line), fp) != NULL) {
        size_t n = strlen(line);
        while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r'))
            line[--n] = '\0';

        if (strcmp(line, "TARGETS") == 0) {
            struct utsname u;
            memset(&u, 0, sizeof(u));
            uname(&u);
            char resp[256];
            int len = snprintf(resp, sizeof(resp),
                               "S5M2X-MC8223X\tOH-Linux-%s\tConnected\tTCP:%d\n",
                               u.release, HDCD_PORT);
            write_all(cfd, resp, (size_t)len);
        } else if (strncmp(line, "SHELL ", 6) == 0) {
            char cmd[540];
            snprintf(cmd, sizeof(cmd), "%s 2>&1", line + 6);
            FILE *p = popen(cmd, "r");
            if (p) {
                char out[512];
                while (fgets(out, sizeof(out), p) != NULL)
                    write_all(cfd, out, strlen(out));
                pclose(p);
            }
        } else if (strncmp(line, "FILE_RECV ", 10) == 0) {
            const char *path = line + 10;
            struct stat st;
            int fd = open(path, O_RDONLY);
            if (fd < 0 || fstat(fd, &st) != 0) {
                if (fd >= 0) close(fd);
                write_all(cfd, "ERR not_found\n", 14);
            } else {
                char hdr[64];
                int hlen = snprintf(hdr, sizeof(hdr), "OK %lld\n", (long long)st.st_size);
                write_all(cfd, hdr, (size_t)hlen);
                unsigned char buf[16384];
                ssize_t r;
                while ((r = read(fd, buf, sizeof(buf))) > 0)
                    write_all(cfd, buf, (size_t)r);
                close(fd);
            }
        } else if (strncmp(line, "FILE_SEND ", 10) == 0) {
            char path[256] = {0};
            long long sz = 0;
            if (sscanf(line + 10, "%255s %lld", path, &sz) == 2 && sz >= 0 && sz <= 16*1024*1024) {
                /* Hardware safety red line: never allow writing to NAND/MTD/mem devices */
                if (strstr(path, "/dev/nvmd") || strstr(path, "/dev/mtd") || strstr(path, "/dev/mem")) {
                    write_all(cfd, "ERR forbidden_device\n", 21);
                    fclose(fp);
                    return;
                }
                int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd < 0) {
                    write_all(cfd, "ERR open_failed\n", 16);
                } else {
                    unsigned char buf[4096];
                    long long rem = sz;
                    while (rem > 0) {
                        size_t want = rem > (long long)sizeof(buf) ? sizeof(buf) : (size_t)rem;
                        size_t got = fread(buf, 1, want, fp);
                        if (got == 0) break;
                        write_all(fd, buf, got);
                        rem -= (long long)got;
                    }
                    close(fd);
                    write_all(cfd, rem == 0 ? "OK\n" : "ERR short\n", rem == 0 ? 3 : 10);
                }
            } else {
                write_all(cfd, "ERR bad_args\n", 13);
            }
        } else {
            write_all(cfd, "ERR unknown\n", 12);
        }
    }
    fclose(fp);
}

int main(void)
{
    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);
    signal(SIGPIPE, SIG_IGN);
    signal(SIGCHLD, SIG_IGN);

    int s = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(HDCD_PORT);
    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0 || listen(s, 8) < 0) {
        perror("hdcd bind/listen");
        return 1;
    }
    printf("[OK] oh_hdcd_lite listening on TCP:%d (OpenHarmony Device Connector)\n", HDCD_PORT);
    fflush(stdout);

    while (g_run) {
        int cfd = accept(s, NULL, NULL);
        if (cfd < 0) continue;
        if (fork() == 0) {
            close(s);
            handle_client(cfd);
            _exit(0);
        }
        close(cfd);
    }
    close(s);
    return 0;
}
