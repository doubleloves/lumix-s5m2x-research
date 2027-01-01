// nand.c — timed-GPIO async NAND driver for TC58NVG1S3HBAI6.
// Conservative async mode-0 timing; correctness over speed. At these delays a
// full 2176-byte page read is ~0.5-1 ms, full-chip dump dominated by USB FS.
#include "nand.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/time.h"

// --- timing (ns), conservative for async mode 0 ---
#define T_CLS   30   // CLE/ALE setup before WE# fall
#define T_WP    60   // WE# low pulse
#define T_WH    40   // WE# high hold / data hold
#define T_CS    60   // CE# setup
#define T_REA   50   // RE# fall -> data valid
#define T_RC    120  // read cycle
#define T_RHZ   40   // RE# high -> bus hi-z
#define T_WB    150  // WE# high -> Busy (datasheet tWB max 100 ns)
#define T_WW    150  // WP_CTL (WP#) high -> WE# low (datasheet tWW min 100 ns)
#define T_WHR   80   // WE# high -> RE# low (datasheet tWHR min 60 ns)
#define T_RR    30   // RY/BY# high -> RE# low (datasheet tRR min 20 ns)

// Timeouts are in microseconds.  The erase/program values are deliberately
// much larger than the datasheet maxima (tBERASE 5 ms, tPROG 700 us); the
// reset/read values are likewise generous (tRST 500 us, tR 25 us).  They only
// matter on error paths.
#define TIMEOUT_ERASE_US   2000000u
#define TIMEOUT_PROGRAM_US 1000000u
#define TIMEOUT_RESET_US   100000u
#define TIMEOUT_READ_US    100000u

static inline void d_ns(uint32_t ns) {
    // RP2040 default 125 MHz -> 8 ns/cycle; round up.
    busy_wait_at_least_cycles((ns * 125 + 999) / 1000);
}

static void bus_input(void)  { for (int i = 0; i < 8; i++) gpio_set_dir(NAND_D_PINS[i], GPIO_IN); }
static void bus_output(void) { for (int i = 0; i < 8; i++) gpio_set_dir(NAND_D_PINS[i], GPIO_OUT); }
static void bus_write(uint8_t v) {
    for (int i = 0; i < 8; i++) gpio_put(NAND_D_PINS[i], (v >> i) & 1);
}
static uint8_t bus_read(void) {
    uint8_t v = 0;
    for (int i = 0; i < 8; i++) v |= (gpio_get(NAND_D_PINS[i]) ? 1 : 0) << i;
    return v;
}

static void ce_low(void)  { gpio_put(PIN_CE_N, 0); d_ns(T_CS); }
static void ce_high(void) { gpio_put(PIN_CE_N, 1); }

static void latch(uint8_t v) {   // WE# rising edge latches command/address/data
    // The D bus is bidirectional.  Every command, address and data cycle
    // (including those sent by erase/status/reset/ID) must drive the bus:
    // gpio_put() only changes the output latch, not the pin direction.
    bus_output();
    bus_write(v);
    d_ns(T_WH);
    gpio_put(PIN_WE_N, 0); d_ns(T_WP);
    gpio_put(PIN_WE_N, 1); d_ns(T_WH);
    bus_input();                 // release D after the WE# high hold time
}
static void cmd(uint8_t c) {
    gpio_put(PIN_CLE, 1); gpio_put(PIN_ALE, 0); d_ns(T_CLS);
    latch(c);
    gpio_put(PIN_CLE, 0);
}
static void addr(uint8_t a) {
    gpio_put(PIN_ALE, 1); gpio_put(PIN_CLE, 0); d_ns(T_CLS);
    latch(a);
    gpio_put(PIN_ALE, 0);
}
static uint8_t rd(void) {
    bus_input();                 // the NAND drives D only while RE# is low
    gpio_put(PIN_RE_N, 0); d_ns(T_REA);
    uint8_t v = bus_read();
    gpio_put(PIN_RE_N, 1); d_ns(T_RC - T_REA);
    return v;
}

static void row_addr(uint32_t block, uint32_t page) {
    uint32_t row = block * NAND_PAGES_PER_BLOCK + page;
    addr(row & 0xFF); addr((row >> 8) & 0xFF); addr((row >> 16) & 0xFF);
}
static void col_addr(uint32_t col) {
    addr(col & 0xFF); addr((col >> 8) & 0x0F);
}

static void init_output(uint8_t pin, bool level) {
    gpio_init(pin);
    gpio_put(pin, level);          // latch the inactive level while still an input
    gpio_set_dir(pin, GPIO_OUT);   // then enable the driver: no low glitch on CE#/WE#/RE#
}

void nand_init(void) {
    for (int i = 0; i < 8; i++) gpio_init(NAND_D_PINS[i]);
    bus_input();
    gpio_init(PIN_RYBY); gpio_set_dir(PIN_RYBY, GPIO_IN); gpio_pull_up(PIN_RYBY);
    init_output(PIN_CLE, false);
    init_output(PIN_ALE, false);
    init_output(PIN_CE_N, true);
    init_output(PIN_WE_N, true);
    init_output(PIN_RE_N, true);
    init_output(PIN_WP, false);      // default write-protect
}

bool nand_wait_ready(uint32_t timeout_us) {
    absolute_time_t t = make_timeout_time_us(timeout_us);
    while (!gpio_get(PIN_RYBY)) {
        if (time_reached(t)) return false;
        tight_loop_contents();
    }
    return true;
}

// Datasheet tWB (max 100 ns) is the time from WE# rising after 0x30h/0xD0h/
// 0x10h/0xFFh until RY/BY# actually shows the busy state.  Polling earlier
// could read a stale "ready" and race the device.  Always wait explicitly.
static bool wait_ready_after_cmd(uint32_t timeout_us) {
    d_ns(T_WB);
    if (!nand_wait_ready(timeout_us)) return false;
    d_ns(T_RR);
    return true;
}

bool nand_reset(void) {
    ce_low(); cmd(0xFF); ce_high();
    return wait_ready_after_cmd(TIMEOUT_RESET_US);
}

bool nand_read_id(uint8_t id[5]) {
    ce_low();
    cmd(0x90); addr(0x00);
    bus_input();
    d_ns(T_WHR);
    for (int i = 0; i < 5; i++) id[i] = rd();
    ce_high();
    return true;
}

uint8_t nand_read_status(void) {
    ce_low(); cmd(0x70);
    bus_input();
    d_ns(T_WHR);
    uint8_t s = rd();
    ce_high();
    return s;
}

bool nand_read_page_raw(uint32_t block, uint32_t page, uint32_t col, uint8_t *buf, size_t len) {
    if (block >= NAND_BLOCKS || page >= NAND_PAGES_PER_BLOCK) return false;
    if (col > NAND_PAGE_RAW || len > (size_t)NAND_PAGE_RAW - col) return false;
    ce_low();
    cmd(0x00);
    col_addr(col); row_addr(block, page);
    cmd(0x30);
    if (!wait_ready_after_cmd(TIMEOUT_READ_US)) { ce_high(); bus_input(); return false; }
    for (size_t i = 0; i < len; i++) buf[i] = rd();
    ce_high();
    bus_input();
    return true;
}

// Bad-block test per datasheet Application Note 13: the first spare column
// (page column 2048) of any page is 0x00 for a factory-marked bad block.
static nand_write_result_t block_marker_check(uint32_t block) {
    uint8_t m = 0xFF;
    if (!nand_read_page_raw(block, 0, NAND_PAGE_MAIN, &m, 1)) return NAND_WRITE_TIMEOUT;
    return (m == 0x00) ? NAND_WRITE_BADBLOCK : NAND_WRITE_OK;
}

nand_write_result_t nand_erase_block(uint32_t block) {
    if (block >= NAND_BLOCKS) return NAND_WRITE_ERROR;
    if (!nand_wp_get()) return NAND_WRITE_PROTECTED;
    nand_write_result_t br = block_marker_check(block);
    if (br != NAND_WRITE_OK) return br;
    ce_low();
    cmd(0x60); row_addr(block, 0); cmd(0xD0);
    bool rdy = wait_ready_after_cmd(TIMEOUT_ERASE_US);
    uint8_t s = nand_read_status();
    ce_high();
    if (!(s & 0x80)) return NAND_WRITE_PROTECTED;  // real WP# state, I/O8
    if (!rdy) return NAND_WRITE_TIMEOUT;
    if (s & 0x01) return NAND_WRITE_ERROR;
    return NAND_WRITE_OK;
}

nand_write_result_t nand_program_page_raw(uint32_t block, uint32_t page, uint32_t col, const uint8_t *data, size_t len) {
    if (block >= NAND_BLOCKS || page >= NAND_PAGES_PER_BLOCK) return NAND_WRITE_ERROR;
    if (len == 0) return NAND_WRITE_ERROR;
    if (col > NAND_PAGE_RAW || len > (size_t)NAND_PAGE_RAW - col) return NAND_WRITE_ERROR;
    if (!nand_wp_get()) return NAND_WRITE_PROTECTED;
    nand_write_result_t br = block_marker_check(block);
    if (br != NAND_WRITE_OK) return br;
    ce_low();
    cmd(0x80);
    col_addr(col); row_addr(block, page);
    for (size_t i = 0; i < len; i++) latch(data[i]);
    cmd(0x10);
    bool rdy = wait_ready_after_cmd(TIMEOUT_PROGRAM_US);
    uint8_t s = nand_read_status();
    ce_high();
    bus_input();
    if (!(s & 0x80)) return NAND_WRITE_PROTECTED;  // real WP# state, I/O8
    if (!rdy) return NAND_WRITE_TIMEOUT;
    if (s & 0x01) return NAND_WRITE_ERROR;
    return NAND_WRITE_OK;
}

void nand_wp_set(bool en) {
    gpio_put(PIN_WP, en ? 1 : 0);
    if (en) d_ns(T_WW);   // tWW: WP# high -> WE# low (min 100 ns)
}

bool nand_wp_get(void) {
    // Never read back our own GP0: WP# is on the far side of the WP_EN jumper
    // and may stay low.  The NAND's status I/O8 reports the real pin state.
    return (nand_read_status() & 0x80) != 0;
}
