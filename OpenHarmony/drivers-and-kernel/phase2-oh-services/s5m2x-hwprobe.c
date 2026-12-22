// SPDX-License-Identifier: GPL-2.0
/*
 * s5m2x-hwprobe.c — Ultra-Tiny (~3 KB) Fault-Isolated Freestanding arm64
 * Strictly Read-Only (/dev/mem O_RDONLY | O_SYNC) Register Probe.
 *
 * Usage: s5m2x-hwprobe <hex_pa> [count_u32]
 * Prints count_u32 space-separated 32-bit hex values read strictly O_RDONLY.
 */

#include <stdint.h>

#define SYS_openat 56
#define SYS_close  57
#define SYS_write  64
#define SYS_exit   93
#define SYS_munmap 215
#define SYS_mmap   222

#define AT_FDCWD   (-100)
#define O_RDONLY   0
#define O_SYNC     0x101000
#define PROT_READ  1
#define MAP_SHARED 1

static inline long sc6(long n, long a0, long a1, long a2, long a3, long a4, long a5)
{
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a0;
    register long x1 __asm__("x1") = a1;
    register long x2 __asm__("x2") = a2;
    register long x3 __asm__("x3") = a3;
    register long x4 __asm__("x4") = a4;
    register long x5 __asm__("x5") = a5;
    __asm__ volatile("svc #0"
                     : "+r"(x0)
                     : "r"(x8), "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5)
                     : "memory");
    return x0;
}

static void puts_s(const char *s)
{
    long len = 0;
    while (s[len]) len++;
    sc6(SYS_write, 1, (long)s, len, 0, 0, 0);
}

static void put_hex32(uint32_t v)
{
    static const char hx[] = "0123456789abcdef";
    char b[11];
    b[0] = '0'; b[1] = 'x';
    for (int i = 0; i < 8; i++)
        b[2 + i] = hx[(v >> (28 - i * 4)) & 0xF];
    b[10] = '\0';
    puts_s(b);
}

static uint64_t parse_hex(const char *s)
{
    uint64_t v = 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
    while (*s) {
        char c = *s++;
        uint64_t d;
        if (c >= '0' && c <= '9') d = (uint64_t)(c - '0');
        else if (c >= 'a' && c <= 'f') d = (uint64_t)(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') d = (uint64_t)(c - 'A' + 10);
        else break;
        v = (v << 4) | d;
    }
    return v;
}

static int parse_dec(const char *s)
{
    int v = 0;
    while (*s >= '0' && *s <= '9') v = v * 10 + (*s++ - '0');
    return v;
}

void c_main(long *sp)
{
    long argc = sp[0];
    const char **argv = (const char **)&sp[1];
    if (argc < 2) {
        puts_s("ERR usage\n");
        sc6(SYS_exit, 1, 0, 0, 0, 0, 0);
    }
    uint64_t pa = parse_hex(argv[1]);
    int cnt = (argc >= 3) ? parse_dec(argv[2]) : 1;
    if (cnt < 1) cnt = 1;
    if (cnt > 64) cnt = 64;

    long fd = sc6(SYS_openat, AT_FDCWD, (long)"/dev/mem", O_RDONLY | O_SYNC, 0, 0, 0);
    if (fd < 0) {
        puts_s("ERR open\n");
        sc6(SYS_exit, 2, 0, 0, 0, 0, 0);
    }
    uint64_t base = pa & ~0xFFFULL;
    uint64_t off  = pa & 0xFFFULL;
    long m = sc6(SYS_mmap, 0, 4096, PROT_READ, MAP_SHARED, fd, (long)base);
    if (m < 0 && m > -4096) {
        puts_s("ERR mmap\n");
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        sc6(SYS_exit, 3, 0, 0, 0, 0, 0);
    }
    const volatile uint32_t *p = (const volatile uint32_t *)((const uint8_t *)m + (off & ~3ULL));
    for (int i = 0; i < cnt; i++) {
        if (i) puts_s(" ");
        put_hex32(p[i]);
    }
    puts_s("\n");
    sc6(SYS_munmap, m, 4096, 0, 0, 0, 0);
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    sc6(SYS_exit, 0, 0, 0, 0, 0, 0);
}

__asm__(
    ".global _start\n"
    "_start:\n"
    "  mov x0, sp\n"
    "  bl c_main\n"
);
