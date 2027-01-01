// host_test.c — compiles the REAL firmware (nand.c + main.c) against a
// software GPIO/NAND simulator, so the driver and USB-CDC protocol state
// machine are exercised end-to-end without a Pico.
//
// Build:   cc -std=c11 -Wall -Wextra -I host_test -I . host_test.c nand_host.o main_host.o
// (see host_test/run.sh)
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <setjmp.h>
#include "nand.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"

/* ---------------- captured stdio + virtual time ---------------- */
static uint8_t inbuf[65536]; static size_t inlen = 0, inpos = 0;
static uint8_t outbuf[262144]; static size_t outlen = 0;
static jmp_buf jb;

/* One virtual clock: d_ns() busy waits, RY/BY timeout polling and the
   protocol idle timeout all use it. */
static uint64_t sim_ns = 0;
static bool sim_usb_connected = true;

/* Optional pause inserted at an input position: getchar_timeout_us() returns
   -1 and advances virtual time (like a real byte timeout).  Set
   sim_pause_disconnect to also drop USB for the duration of the pause. */
static size_t sim_pause_at = (size_t)-1;
static uint64_t sim_pause_until_ns = 0;
static bool sim_pause_disconnect = false;

size_t test_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream) {
    (void)stream;
    size_t n = size * nmemb;
    memcpy(outbuf + outlen, ptr, n);
    outlen += n;
    return nmemb;
}
int test_fflush(FILE *stream) { (void)stream; return 0; }
void stdio_init_all(void) {}
bool stdio_usb_connected(void) { return sim_usb_connected; }
void sleep_ms(uint32_t ms) { sim_ns += (uint64_t)ms * 1000000u; }
void sleep_us(uint64_t us) { sim_ns += us * 1000u; }
void tight_loop_contents(void) { sim_ns += 1000u; }          /* 1 us per poll */
void busy_wait_at_least_cycles(uint32_t c) { sim_ns += (uint64_t)c * 8u; }
absolute_time_t make_timeout_time_us(uint64_t us) { return sim_ns + us * 1000u; }
bool time_reached(absolute_time_t t) { return sim_ns >= t; }

int getchar_timeout_us(uint32_t to) {
    (void)to;
    if (sim_pause_at != (size_t)-1 && inpos == sim_pause_at && sim_ns < sim_pause_until_ns) {
        if (sim_pause_disconnect) sim_usb_connected = false;
        sim_ns += 20u * 1000000u;      /* each -1 return stands for 20 ms */
        if (sim_ns >= sim_pause_until_ns) {
            sim_usb_connected = true;
            sim_pause_at = (size_t)-1;
        }
        return -1;
    }
    if (inpos < inlen) return inbuf[inpos++];
    longjmp(jb, 1);   // input drained -> stop the firmware loop
    return -1;
}

/* Stop the parser at the current input position for `ms` virtual milliseconds. */
static void sim_arm_pause(uint32_t ms, bool disconnect) {
    sim_pause_at = inlen;
    sim_pause_until_ns = sim_ns + (uint64_t)ms * 1000000u;
    sim_pause_disconnect = disconnect;
}

/* ---------------- status LED capture ---------------- */
uint32_t test_led_color = 0xFFFFFFFFu;
bool status_led_init(void) { return true; }
bool colored_status_led_set_on_with_color(uint32_t color) { test_led_color = color; return true; }
absolute_time_t get_absolute_time(void) { return (absolute_time_t)sim_ns; }
uint32_t to_ms_since_boot(absolute_time_t t) { return (uint32_t)(t / 1000000u); }

/* ---------------- GPIO + NAND device model ----------------
 * The model now honours GPIO direction exactly like the RP2040:
 *   - gpio_put() only writes the output latch; the pad is driven only when
 *     the pin is GPIO_OUT;
 *   - a bus read samples only pins the firmware configured as GPIO_IN;
 *   - every WE# fall must occur with all D pins in GPIO_OUT (else the
 *     command/address latch did not drive the bus -> direction violation);
 *   - every RE# fall must occur with all D pins in GPIO_IN (else the MCU
 *     would still drive the bus while the NAND tries to output -> violation);
 *   - a 0x00 at page column 2048 is a bad-block marker;
 *   - WP# is the far side of JP1: sim_jp1_fitted=0 leaves it low no matter
 *     what GP0 does, and status 70h bit7 reflects that real pin.
 */
static uint8_t glevel[64], gdir[64], glatch[64];
static uint8_t extpull[64];   /* external pull: 0 none, 1 up, 2 down */
static uint8_t led_seen_mask = 0;
static int ready = 1;
static int sim_jp1_fitted = 1;

static unsigned we_latch_count = 0, we_latch_bad_dir = 0;
static unsigned re_read_count = 0, re_read_bad_dir = 0;
static unsigned tb_checks = 0, tb_violations = 0;
static unsigned tww_checks = 0, tww_violations = 0;
static bool we_rise_pending = false;
static uint64_t we_rise_ns = 0;
static bool wp_rise_pending = false;
static uint64_t wp_rise_ns = 0;

static void dev_we_latch(void);
static void dev_re_low(void);

static bool dev_wp_n(void) {
    return sim_jp1_fitted && gdir[PIN_WP] == GPIO_OUT && glevel[PIN_WP];
}

void gpio_init(unsigned g) { gdir[g] = GPIO_IN; glevel[g] = 0; glatch[g] = 0; }
void gpio_set_dir(unsigned g, int d) {
    gdir[g] = (uint8_t)d;
    if (d == GPIO_OUT) glevel[g] = glatch[g];   /* the latch reaches the pad now */
}
void gpio_put(unsigned g, bool v) {
    int prev = glevel[g];
    glatch[g] = v ? 1 : 0;
    if (gdir[g] == GPIO_OUT) glevel[g] = glatch[g];
    if (v && g >= 16 && g <= 18) led_seen_mask |= (uint8_t)(1u << (g - 16));
    if (gdir[g] != GPIO_OUT) return;   /* latch write to an input pin drives nothing */
    if (g == PIN_WE_N) {
        if (prev && !glevel[g]) {
            if (wp_rise_pending) {
                tww_checks++;
                if (sim_ns - wp_rise_ns < 100) tww_violations++;
                wp_rise_pending = false;
            }
            dev_we_latch();
        } else if (!prev && glevel[g]) {
            we_rise_pending = true;
            we_rise_ns = sim_ns;
        }
    } else if (g == PIN_RE_N) {
        if (prev && !glevel[g]) dev_re_low();
    } else if (g == PIN_WP) {
        if (!prev && glevel[g]) { wp_rise_pending = true; wp_rise_ns = sim_ns; }
        else if (prev && !glevel[g]) wp_rise_pending = false;
    }
}
bool gpio_get(unsigned g) {
    if (gdir[g] != GPIO_OUT && extpull[g]) {
        return extpull[g] == 1;
    }
    if (g == PIN_RYBY) {
        if (we_rise_pending) {
            tb_checks++;
            if (sim_ns - we_rise_ns < 100) tb_violations++;
            we_rise_pending = false;
        }
        return ready != 0;
    }
    return glevel[g] != 0;
}
void gpio_pull_up(unsigned g) { (void)g; }
void gpio_disable_pulls(unsigned g) { (void)g; }
void gpio_set_function(unsigned g, gpio_function_t fn) { (void)g; (void)fn; }

#define SIM_BLOCKS 4
enum { ST_IDLE = 0, ST_ID_ADDR, ST_ID, ST_READ_ADDR, ST_READ, ST_STATUS,
       ST_ERASE_ADDR, ST_PROG_ADDR, ST_PROG_DATA };
static int state = ST_IDLE;
static uint8_t addr[5]; static int ac = 0;
static uint8_t status = 0x60;       /* bit7 is added live from the real WP# */
static uint32_t rptr = 0;
static int ididx = 0;
static uint8_t pbuf[NAND_PAGE_RAW]; static size_t pblen = 0;
static uint8_t mem[SIM_BLOCKS * NAND_PAGES_PER_BLOCK * NAND_PAGE_RAW];
static const uint8_t the_id[5] = {0x98, 0xDA, 0x90, 0x15, 0x76};

static uint8_t status_byte(void) {
    return (uint8_t)((status & 0x7F) | (dev_wp_n() ? 0x80 : 0));
}

static uint8_t busval(void) {
    uint8_t v = 0;
    for (int i = 0; i < 8; i++) {
        unsigned pin = NAND_D_PINS[i];
        /* Direction-aware: an input pin does not drive the bus. */
        if (gdir[pin] == GPIO_OUT && glevel[pin]) v |= (uint8_t)(1u << i);
    }
    return v;
}

static uint32_t row_from_addr(void) {
    return (uint32_t)addr[2] | ((uint32_t)addr[3] << 8) | ((uint32_t)addr[4] << 16);
}

static void dev_we_latch(void) {
    bool all_out = true;
    for (int i = 0; i < 8; i++) if (gdir[NAND_D_PINS[i]] != GPIO_OUT) all_out = false;
    we_latch_count++;
    if (!all_out) we_latch_bad_dir++;   /* must have called bus_output() before latch */
    uint8_t v = busval();
    if (glevel[PIN_ALE] && !glevel[PIN_CLE]) {          /* address cycle */
        if (state == ST_ID_ADDR) { state = ST_ID; ididx = 0; return; }
        if (ac < 5) addr[ac++] = v;
        if (state == ST_PROG_ADDR && ac >= 5) { state = ST_PROG_DATA; pblen = 0; }
        return;
    }
    if (glevel[PIN_CLE] && !glevel[PIN_ALE]) {          /* command cycle */
        switch (v) {
        case 0x90: state = ST_ID_ADDR; break;
        case 0x00: state = ST_READ_ADDR; ac = 0; break;
        case 0x30: rptr = row_from_addr() * NAND_PAGE_RAW
                         + ((uint32_t)addr[0] | ((uint32_t)addr[1] << 8)); state = ST_READ; break;
        case 0x70: state = ST_STATUS; break;
        case 0x60: state = ST_ERASE_ADDR; ac = 0; break;
        case 0xD0: {
            /* An erase command has only three row-address cycles. */
            uint32_t row = (uint32_t)addr[0] | ((uint32_t)addr[1] << 8) | ((uint32_t)addr[2] << 16);
            uint32_t blk = row / NAND_PAGES_PER_BLOCK;
            if (dev_wp_n() && blk < SIM_BLOCKS) {
                memset(mem + blk * NAND_PAGES_PER_BLOCK * NAND_PAGE_RAW, 0xFF,
                       NAND_PAGES_PER_BLOCK * NAND_PAGE_RAW);
                status = 0x60;
            } else status = 0x61;
            state = ST_STATUS;
            break;
        }
        case 0x80: state = ST_PROG_ADDR; ac = 0; pblen = 0; break;
        case 0x10: {
            uint32_t row = row_from_addr(), col = (uint32_t)addr[0] | ((uint32_t)addr[1] << 8);
            if (dev_wp_n()) {
                uint32_t off = row * NAND_PAGE_RAW + col;
                if (off + pblen <= sizeof(mem)) { memcpy(mem + off, pbuf, pblen); status = 0x60; }
                else status = 0x61;
            } else status = 0x61;
            state = ST_STATUS;
            break;
        }
        case 0xFF: state = ST_IDLE; break;
        default: break;
        }
        return;
    }
    if (state == ST_PROG_DATA) {                       /* data cycle */
        if (pblen < NAND_PAGE_RAW) pbuf[pblen++] = v;
    }
}

static void dev_re_low(void) {
    bool all_in = true;
    for (int i = 0; i < 8; i++) if (gdir[NAND_D_PINS[i]] != GPIO_IN) all_in = false;
    re_read_count++;
    if (!all_in) { re_read_bad_dir++; return; }   /* MCU still drives D: no valid read */
    uint8_t v = 0xFF;
    switch (state) {
    case ST_ID: if (ididx < 5) v = the_id[ididx++]; break;
    case ST_READ: if (rptr < sizeof(mem)) v = mem[rptr++]; break;
    case ST_STATUS: v = status_byte(); break;
    default: break;
    }
    for (int i = 0; i < 8; i++) glevel[NAND_D_PINS[i]] = (v >> i) & 1;
}

/* ---------------- protocol helpers ---------------- */
static void add_req(uint8_t cmd, const void *args, uint8_t al, const void *data, uint16_t dl) {
    inbuf[inlen++] = 0xA5; inbuf[inlen++] = cmd; inbuf[inlen++] = al;
    if (al) { memcpy(inbuf + inlen, args, al); inlen += al; }
    inbuf[inlen++] = dl & 0xFF; inbuf[inlen++] = (dl >> 8) & 0xFF;
    if (dl) { memcpy(inbuf + inlen, data, dl); inlen += dl; }
}
static void p16(uint8_t *p, uint16_t v) { p[0] = v & 0xFF; p[1] = (v >> 8) & 0xFF; }
static void p32(uint8_t *p, uint32_t v) { p[0]=v&0xFF; p[1]=(v>>8)&0xFF; p[2]=(v>>16)&0xFF; p[3]=(v>>24)&0xFF; }

static size_t rpos = 0;
static int failures = 0;
static int checks = 0;

static void expect(const char *name, uint8_t want_cmd, uint8_t want_st,
                   const void *want, uint16_t want_len) {
    checks++;
    if (rpos + 5 > outlen) { printf("FAIL %-24s: out of responses\n", name); failures++; return; }
    const uint8_t *h = outbuf + rpos;
    uint16_t ln = (uint16_t)(h[3] | (h[4] << 8));
    int ok = h[0] == 0x5A && h[1] == want_cmd && h[2] == want_st && ln == want_len;
    if (ok && want_len) ok = memcmp(outbuf + rpos + 5, want, want_len) == 0;
    printf("%s %-28s cmd=%02X st=%u len=%u\n", ok ? "PASS" : "FAIL", name, h[1], h[2], ln);
    if (!ok) {
        failures++;
        printf("   want cmd=%02X st=%u len=%u\n", want_cmd, want_st, want_len);
        for (int i = 0; i < (int)ln && i < 16; i++) printf("   got[%d]=%02X\n", i, outbuf[rpos+5+i]);
    }
    rpos += 5 + ln;
}

int fw_main(void);

static void begin_input(void) {
    inlen = 0; inpos = 0; outlen = 0; rpos = 0;
    sim_pause_at = (size_t)-1;
}

int main(void) {
    /* deterministic memory; all blocks good */
    for (size_t i = 0; i < sizeof(mem); i++) mem[i] = (uint8_t)((i * 13 + 7) & 0xFF);

    uint8_t exp16[16], oob16[16], a10[10], a4[4], a1[1];
    memcpy(exp16, mem, 16);
    memcpy(oob16, mem + NAND_PAGE_MAIN, 16);

    uint8_t prog16[16];
    for (int i = 0; i < 16; i++) prog16[i] = (uint8_t)(0xA0 + i);

    static uint8_t full[NAND_PAGE_RAW];
    for (size_t i = 0; i < sizeof full; i++) full[i] = (uint8_t)((i * 7 + 3) & 0xFF);
    full[NAND_PAGE_MAIN] = 0xA5;   /* spare[0] must not look like a 0x00 bad-block mark */

    uint8_t diag_exp[15];
    diag_exp[0] = 0x99;   /* ID ok | read ok | read attempted | status ready */
    memcpy(diag_exp + 1, the_id, 5); diag_exp[6] = 0x60; memcpy(diag_exp + 7, mem, 8);

    /* 1. GET ID */
    add_req(0x01, NULL, 0, NULL, 0);
    /* 1b. DIAG (read-only health check) */
    add_req(0x0C, NULL, 0, NULL, 0);
    /* 2. GET INFO */
    add_req(0x08, NULL, 0, NULL, 0);
    /* 3. read page 0 col 0 len 16 */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 0); p16(a10 + 8, 16);
    add_req(0x02, a10, 10, NULL, 0);
    /* 4. read OOB (col 2048, len 16) */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 2048); p16(a10 + 8, 16);
    add_req(0x02, a10, 10, NULL, 0);
    /* 5. STATUS */
    add_req(0x03, NULL, 0, NULL, 0);
    /* 6. ERASE without WP -> PROTECTED */
    p32(a4, 0); add_req(0x04, a4, 4, NULL, 0);
    /* 7. WP on */
    a1[0] = 1; add_req(0x06, a1, 1, NULL, 0);
    /* 8. ERASE block 0 -> ok */
    p32(a4, 0); add_req(0x04, a4, 4, NULL, 0);
    /* 9. read page 0 -> all FF */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 0); p16(a10 + 8, 16);
    add_req(0x02, a10, 10, NULL, 0);
    /* 10. WP off */
    a1[0] = 0; add_req(0x06, a1, 1, NULL, 0);
    /* 11. PROGRAM without WP -> PROTECTED */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 0); p16(a10 + 8, 16);
    add_req(0x05, a10, 10, prog16, 16);
    /* 12. WP on */
    a1[0] = 1; add_req(0x06, a1, 1, NULL, 0);
    /* 13. PROGRAM page 0 col 0 len 16 */
    add_req(0x05, a10, 10, prog16, 16);
    /* 14. read back */
    add_req(0x02, a10, 10, NULL, 0);
    /* 15. STATUS */
    add_req(0x03, NULL, 0, NULL, 0);
    /* 16. RESET */
    add_req(0x07, NULL, 0, NULL, 0);
    /* 17. unknown cmd -> BADPARAM */
    add_req(0x7F, NULL, 0, NULL, 0);
    /* 18. bad len -> BADPARAM */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 0); p16(a10 + 8, 3000);
    add_req(0x02, a10, 10, NULL, 0);
    /* 19. bad page -> BADPARAM */
    p32(a10, 0); p16(a10 + 4, 64); p16(a10 + 6, 0); p16(a10 + 8, 16);
    add_req(0x02, a10, 10, NULL, 0);
    /* 20. PING (works without any NAND access) */
    add_req(0x09, NULL, 0, NULL, 0);
    /* 21. CMD_PROGRAM rejects len==0, len!=dlen and overflow-prone bounds. */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 0); p16(a10 + 8, 0);
    add_req(0x05, a10, 10, NULL, 0);                    /* len == 0, dlen == 0 */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 0); p16(a10 + 8, 8);
    add_req(0x05, a10, 10, prog16, 16);                 /* len 8 != dlen 16 */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 2175); p16(a10 + 8, 2);
    add_req(0x05, a10, 10, prog16, 2);                  /* col + len == 2177 > 2176 */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 0xFFFF); p16(a10 + 8, 1);
    add_req(0x05, a10, 10, prog16, 1);                  /* huge col: must not wrap */
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 2175); p16(a10 + 8, 2);
    add_req(0x02, a10, 10, NULL, 0);                    /* READPAGE same boundary */
    /* 22. Full 2176-byte page in ONE long frame (must not hit the 100 ms idle
       timeout or any buffer limit), then read the whole page back. */
    p32(a10, 0); p16(a10 + 4, 1); p16(a10 + 6, 0); p16(a10 + 8, NAND_PAGE_RAW);
    add_req(0x05, a10, 10, full, NAND_PAGE_RAW);
    add_req(0x02, a10, 10, NULL, 0);
    add_req(0x03, NULL, 0, NULL, 0);                    /* status after full program */
    /* LED manual test is done in separate runs below (needs clean GPIO state). */

    if (setjmp(jb) == 0) fw_main();   /* runs until input drained, then longjmp */

    expect("ID", 0x01, 0, the_id, 5);
    expect("DIAG flags/id/status/sample", 0x0C, 0, diag_exp, 15);
    uint8_t info[8]; p16(info, 2176); p16(info + 2, 64); p32(info + 4, 2048);
    expect("INFO", 0x08, 0, info, 8);
    expect("READ page0[0:16]", 0x02, 0, exp16, 16);
    expect("READ OOB[2048:2064]", 0x02, 0, oob16, 16);
    { uint8_t st = 0x60; expect("STATUS (WP# low)", 0x03, 0, &st, 1); }
    expect("ERASE no-WP -> PROTECTED", 0x04, 4, NULL, 0);
    expect("WP on", 0x06, 0, NULL, 0);
    expect("ERASE block0", 0x04, 0, NULL, 0);
    { uint8_t ff[16]; memset(ff, 0xFF, 16); expect("READ erased page", 0x02, 0, ff, 16); }
    expect("WP off", 0x06, 0, NULL, 0);
    expect("PROGRAM no-WP -> PROTECTED", 0x05, 4, NULL, 0);
    expect("WP on again", 0x06, 0, NULL, 0);
    expect("PROGRAM page0", 0x05, 0, NULL, 0);
    expect("READ programmed page", 0x02, 0, prog16, 16);
    { uint8_t st = 0xE0; expect("STATUS after program", 0x03, 0, &st, 1); }
    expect("RESET", 0x07, 0, NULL, 0);
    expect("unknown cmd -> BADPARAM", 0x7F, 2, NULL, 0);
    expect("len>2176 -> BADPARAM", 0x02, 2, NULL, 0);
    expect("page=64 -> BADPARAM", 0x02, 2, NULL, 0);
    static const char ping_msg[] = "NAND_RAW_READER v0.9";
    expect("PING", 0x09, 0, ping_msg, (uint16_t)strlen(ping_msg));
    expect("PROGRAM len=0 -> BADPARAM", 0x05, 2, NULL, 0);
    expect("PROGRAM len!=dlen -> BADPARAM", 0x05, 2, NULL, 0);
    expect("PROGRAM col+len>2176 -> BADPARAM", 0x05, 2, NULL, 0);
    expect("PROGRAM huge col -> BADPARAM", 0x05, 2, NULL, 0);
    expect("READPAGE col+len>2176 -> BADPARAM", 0x02, 2, NULL, 0);
    expect("PROGRAM full 2176-byte page", 0x05, 0, NULL, 0);
    expect("READ full 2176-byte page", 0x02, 0, full, NAND_PAGE_RAW);
    { uint8_t st = 0xE0; expect("STATUS after full program", 0x03, 0, &st, 1); }
    if (rpos != outlen) { printf("FAIL: %zu trailing response bytes\n", outlen - rpos); failures++; }

    /* LED channel mapping: one CMD_LED per fresh firmware run, then inspect GPIO16/17/18.
       (A cumulative "seen" mask would be a false positive - each request must light exactly one pin.) */
    {
        static const struct { uint8_t r, g, b; int want_g, want_y, want_r; const char *name; } cases[3] = {
            { 0x11, 0x00, 0x00, 0, 0, 1, "LED R -> GP18" },
            { 0x00, 0x22, 0x00, 1, 0, 0, "LED G -> GP16" },
            { 0x00, 0x00, 0x33, 0, 1, 0, "LED B -> GP17 (yellow)" },
        };
        for (int k = 0; k < 3; k++) {
            inlen = 0; inpos = 0; outlen = 0;
            uint8_t ledrgb[3] = { cases[k].r, cases[k].g, cases[k].b };
            add_req(0x0B, ledrgb, 3, NULL, 0);
            if (setjmp(jb) == 0) fw_main();
            int ok = (glevel[16] == cases[k].want_g && glevel[17] == cases[k].want_y && glevel[18] == cases[k].want_r);
            checks++;
            printf("%s %-25s G=%d Y=%d R=%d\n", ok ? "PASS" : "FAIL", cases[k].name,
                   glevel[16], glevel[17], glevel[18]);
            if (!ok) failures++;
        }
    }
    /* ---- WP# is verified via NAND status 70h I/O8, not our own GP0 ----
       With JP1 open the real WP# stays low even though WP_CTL is driven high. */
    begin_input();
    sim_jp1_fitted = 0;
    a1[0] = 1; add_req(0x06, a1, 1, NULL, 0);        /* wp on, but jumper open */
    p32(a4, 0); add_req(0x04, a4, 4, NULL, 0);
    p32(a10, 0); p16(a10 + 4, 0); p16(a10 + 6, 0); p16(a10 + 8, 16);
    add_req(0x05, a10, 10, prog16, 16);
    add_req(0x03, NULL, 0, NULL, 0);
    add_req(0x09, NULL, 0, NULL, 0);
    if (setjmp(jb) == 0) fw_main();
    expect("no JP1: WP on -> PROTECTED", 0x06, 4, NULL, 0);
    expect("no JP1: ERASE -> PROTECTED", 0x04, 4, NULL, 0);
    expect("no JP1: PROGRAM -> PROTECTED", 0x05, 4, NULL, 0);
    { uint8_t st = 0x60; expect("no JP1: STATUS bit7=0", 0x03, 0, &st, 1); }
    expect("no JP1: PING still works", 0x09, 0, ping_msg, (uint16_t)strlen(ping_msg));
    checks++;
    {
        int ok = mem[0] == prog16[0] && mem[NAND_PAGE_RAW] == full[0];   /* nothing erased */
        printf("%s no JP1: NAND data untouched\n", ok ? "PASS" : "FAIL");
        if (!ok) failures++;
    }
    if (rpos != outlen) { printf("FAIL: %zu trailing response bytes\n", outlen - rpos); failures++; }
    sim_jp1_fitted = 1;

    /* ---- Factory bad-block marker (page 0, column 2048 == 0x00) ----
       Firmware must not erase or program that block. */
    {
        size_t bad_mark = (size_t)2 * NAND_PAGES_PER_BLOCK * NAND_PAGE_RAW + NAND_PAGE_MAIN;
        uint8_t bad_orig = mem[bad_mark];
        uint8_t bad_neighbor = mem[bad_mark + 1];
        mem[bad_mark] = 0x00;
        begin_input();
        a1[0] = 1; add_req(0x06, a1, 1, NULL, 0);
        p32(a4, 2); add_req(0x04, a4, 4, NULL, 0);
        p32(a10, 2); p16(a10 + 4, 0); p16(a10 + 6, 0); p16(a10 + 8, 16);
        add_req(0x05, a10, 10, prog16, 16);
        add_req(0x09, NULL, 0, NULL, 0);
        if (setjmp(jb) == 0) fw_main();
        expect("bad block: WP on", 0x06, 0, NULL, 0);
        expect("bad block: ERASE refused", 0x04, 1, NULL, 0);
        expect("bad block: PROGRAM refused", 0x05, 1, NULL, 0);
        expect("bad block: PING still works", 0x09, 0, ping_msg, (uint16_t)strlen(ping_msg));
        checks++;
        {
            int ok = mem[bad_mark] == 0x00 && mem[bad_mark + 1] == bad_neighbor;
            printf("%s bad block marker preserved (not erased)\n", ok ? "PASS" : "FAIL");
            if (!ok) failures++;
        }
        if (rpos != outlen) { printf("FAIL: %zu trailing response bytes\n", outlen - rpos); failures++; }
        mem[bad_mark] = bad_orig;
    }

    /* ---- RY/BY# stuck busy: CMD_RESET must report ST_TIMEOUT, not ST_OK ---- */
    begin_input();
    ready = 0;
    add_req(0x07, NULL, 0, NULL, 0);
    add_req(0x09, NULL, 0, NULL, 0);
    if (setjmp(jb) == 0) fw_main();
    expect("RESET timeout -> ST_TIMEOUT", 0x07, 3, NULL, 0);
    expect("PING after reset timeout", 0x09, 0, ping_msg, (uint16_t)strlen(ping_msg));
    if (rpos != outlen) { printf("FAIL: %zu trailing response bytes\n", outlen - rpos); failures++; }
    ready = 1;

    /* ---- Parser resync: truncated frame + 100 ms idle timeout -> PING ---- */
    begin_input();
    inbuf[inlen++] = 0xA5; inbuf[inlen++] = 0x01; inbuf[inlen++] = 0x00;   /* no dlen yet */
    sim_arm_pause(120, false);
    add_req(0x09, NULL, 0, NULL, 0);
    if (setjmp(jb) == 0) fw_main();
    expect("idle timeout: PING after partial", 0x09, 0, ping_msg, (uint16_t)strlen(ping_msg));
    if (rpos != outlen) { printf("FAIL: %zu trailing response bytes\n", outlen - rpos); failures++; }

    /* ---- Invalid arglen (255 > 16) -> back to sync, next PING works ---- */
    begin_input();
    inbuf[inlen++] = 0xA5; inbuf[inlen++] = 0x09; inbuf[inlen++] = 0xFF;
    add_req(0x09, NULL, 0, NULL, 0);
    if (setjmp(jb) == 0) fw_main();
    expect("invalid arglen: PING resyncs", 0x09, 0, ping_msg, (uint16_t)strlen(ping_msg));
    if (rpos != outlen) { printf("FAIL: %zu trailing response bytes\n", outlen - rpos); failures++; }

    /* ---- Invalid dlen (0x1001 = 4097 > 4096) -> back to sync ---- */
    begin_input();
    inbuf[inlen++] = 0xA5; inbuf[inlen++] = 0x03; inbuf[inlen++] = 0x00;
    inbuf[inlen++] = 0x01; inbuf[inlen++] = 0x10;
    add_req(0x09, NULL, 0, NULL, 0);
    if (setjmp(jb) == 0) fw_main();
    expect("invalid dlen: PING resyncs", 0x09, 0, ping_msg, (uint16_t)strlen(ping_msg));
    if (rpos != outlen) { printf("FAIL: %zu trailing response bytes\n", outlen - rpos); failures++; }

    /* ---- USB disconnect resets parser before the 100 ms idle timeout ---- */
    begin_input();
    inbuf[inlen++] = 0xA5; inbuf[inlen++] = 0x01; inbuf[inlen++] = 0x00;
    sim_arm_pause(40, true);    /* disconnected only 40 ms (< 100 ms timeout) */
    add_req(0x09, NULL, 0, NULL, 0);
    if (setjmp(jb) == 0) fw_main();
    expect("USB disconnect: PING resyncs", 0x09, 0, ping_msg, (uint16_t)strlen(ping_msg));
    if (rpos != outlen) { printf("FAIL: %zu trailing response bytes\n", outlen - rpos); failures++; }

    /* Direct driver-API boundary guard: SIZE_MAX length must be rejected
       before any buf access (the old col + len form wraps on 32-bit size_t). */
    checks++;
    {
        uint8_t one = 0;
        int ok = !nand_read_page_raw(0, 0, 1, &one, (size_t)-1) &&
                 nand_program_page_raw(0, 0, 1, prog16, (size_t)-1) == NAND_WRITE_ERROR;
        printf("%s direct API: SIZE_MAX len rejected without wrap\n", ok ? "PASS" : "FAIL");
        if (!ok) failures++;
    }
    /* nand_wp_set(true) itself must spend >= tWW (100 ns) before a WE# edge. */
    checks++;
    {
        uint64_t t0 = sim_ns;
        nand_wp_set(true);
        int ok = sim_ns - t0 >= 100;
        nand_wp_set(false);
        printf("%s nand_wp_set: tWW wait %llu ns\n", ok ? "PASS" : "FAIL",
               (unsigned long long)(sim_ns - t0));
        if (!ok) failures++;
    }

    /* Regression guards for the P0 data-bus direction bug: a command/address
       latch with any D pin in GPIO_IN, or an RE# read with any D pin in
       GPIO_OUT, is a hard failure. */
    checks++;
    {
        int ok = we_latch_count > 0 && we_latch_bad_dir == 0 &&
                 re_read_count > 0 && re_read_bad_dir == 0;
        printf("%s direction-aware GPIO: %u latches (bad=%u), %u reads (bad=%u)\n",
               ok ? "PASS" : "FAIL", we_latch_count, we_latch_bad_dir,
               re_read_count, re_read_bad_dir);
        if (!ok) failures++;
    }
    /* tWB: every RY/BY# poll must be >= 100 ns after WE# rose.  tWW: every WE#
       falling edge after WP_CTL rose must be >= 100 ns later. */
    checks++;
    {
        int ok = tb_checks > 0 && tb_violations == 0 &&
                 tww_checks > 0 && tww_violations == 0;
        printf("%s timing guards: tWB checks=%u bad=%u, tWW checks=%u bad=%u\n",
               ok ? "PASS" : "FAIL", tb_checks, tb_violations, tww_checks, tww_violations);
        if (!ok) failures++;
    }

    /* PINSCAN (0x0D): command must be accepted, reply 15 bytes with no NAND
       command latched (the sim counts every WE# edge, so check the latch
       counter is unchanged across the scan), and all pads must be driven
       back to the idle NAND levels afterwards. */
    checks++;
    {
        /* v6 netlist external pulls: CE#/WE#/RE# up, CLE/ALE/WP# down, D0..D7 none */
        extpull[PIN_CE_N] = 1; extpull[PIN_WE_N] = 1; extpull[PIN_RE_N] = 1;
        extpull[PIN_CLE] = 2; extpull[PIN_ALE] = 2; extpull[PIN_WP] = 2;
        /* R16 4.7k pull-up on RY/BY# -> floats high when released (status 70h must still read ready) */
        extpull[PIN_RYBY] = 1;
        begin_input();
        add_req(0x0D, NULL, 0, NULL, 0);
        /* Baseline: fw_main() replays the power-up nand_reset + nand_read_id
           (3 WE + 5 RE cycles) before the loop.  pin_scan() must add EXACTLY
           ZERO further WE/RE events, so compare against the expected constant
           rather than a guessed snapshot point. */
        unsigned w0 = we_latch_count + 3, r0 = re_read_count + 5;
        if (setjmp(jb) == 0) fw_main();
        uint8_t scan15[15];
        memcpy(scan15, outbuf + 5, 15);   /* outbuf is not null-terminated */
        expect("PINSCAN: 15-byte reply", 0x0D, 0, scan15, 15);
        /* record: bit0 = sampled high while driven high, bit1 = sampled high
           while driven low (should be 0), bit2 = sampled high while floating.
           v6 pulls -> up on CE#/WE#/RE#/RYBY (float=1), down on CLE/ALE/WP#
           (float=0), none on D0..D7 (float=0).  RYBY is 0x07 in this sim: the
           RY/BY# model returns the device ready state (1) for gpio_get. */
        static const uint8_t want[15] = {
            0x01, 0x01, 0x05, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x05, 0x01, 0x05, 0x01, 0x01, 0x07, 0x01 };
        uint8_t rec_ok = 1;
        for (int i = 0; i < 15; i++) if (scan15[i] != want[i]) rec_ok = 0;
        printf("   scan recs:"); for (int i = 0; i < 15; i++) printf(" %02X", scan15[i]); printf("\n");
        int ok = we_latch_count == w0 && re_read_count == r0 && rec_ok;
        uint8_t want_dirs_ok = 1;
        for (int i = 0; i < 8; i++) if (gdir[NAND_D_PINS[i]] != GPIO_IN) want_dirs_ok = 0;
        if (gdir[PIN_CE_N] != GPIO_OUT || glevel[PIN_CE_N] != 1) want_dirs_ok = 0;
        if (gdir[PIN_WE_N] != GPIO_OUT || glevel[PIN_WE_N] != 1) want_dirs_ok = 0;
        if (gdir[PIN_RE_N] != GPIO_OUT || glevel[PIN_RE_N] != 1) want_dirs_ok = 0;
        if (gdir[PIN_CLE] != GPIO_OUT || glevel[PIN_CLE] != 0) want_dirs_ok = 0;
        if (gdir[PIN_ALE] != GPIO_OUT || glevel[PIN_ALE] != 0) want_dirs_ok = 0;
        if (gdir[PIN_WP] != GPIO_OUT || glevel[PIN_WP] != 0) want_dirs_ok = 0;
        printf("   counters WE %u->%u RE %u->%u\n", w0, we_latch_count, r0, re_read_count);
        printf("%s PINSCAN: no NAND cycle (WE %u->%u, RE %u->%u), pins restored\n",
               (ok && want_dirs_ok) ? "PASS" : "FAIL", w0, we_latch_count, r0, re_read_count);
        if (!ok || !want_dirs_ok) failures++;
    }

    printf(failures ? "\nHOST FIRMWARE TEST: %d FAILURE(S)\n" : "\nHOST FIRMWARE TEST: ALL %d CHECKS PASSED\n",
           failures ? failures : checks);
    return failures ? 1 : 0;
}
