// main.c — USB-CDC command bridge for the NAND RAW READER v3.
// Binary protocol (little-endian), see pc_tool/protocol.md:
//   request : A5 cmd arglen args[arglen] dlen:u16 data[dlen]
//   response: 5A cmd status len:u16 data[len]
#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "pico/status_led.h"
#include "hardware/gpio.h"
#include "pico/time.h"
#include "nand.h"

#define CMD_ID       0x01
#define CMD_READPAGE 0x02
#define CMD_STATUS   0x03
#define CMD_ERASE    0x04
#define CMD_PROGRAM  0x05
#define CMD_WP       0x06
#define CMD_RESET    0x07
#define CMD_INFO     0x08
#define CMD_PING     0x09
#define CMD_LOOP     0x0A
#define CMD_LED      0x0B
#define CMD_DIAG     0x0C
#define CMD_PINSCAN  0x0D

#define ST_OK 0
#define ST_ERR 1
#define ST_BADPARAM 2
#define ST_TIMEOUT 3
#define ST_PROTECTED 4

/* A partial request is abandoned after this much silence so it cannot eat the
 * next (e.g. PING) frame forever.  Long valid frames still work: the timeout
 * is refreshed by every received byte and 100 ms is far above USB packet gaps. */
#define FRAME_IDLE_TIMEOUT_MS 100u

/* ---- onboard WS2812 RGB status LED (RP2040-Zero: GP16) ----
   colors are 0x00RRGGBB; idle=dim blue, read=green, write=red, error=bright red */
#define LED_IDLE   0x000020u
#define LED_READ_A 0x006000u
#define LED_READ_B 0x009000u
#define LED_WRITE  0x700000u
#define LED_ERR    0xB00000u

/* v4 carrier status LEDs (LuatOS RP2040 / standard Pico build, active high via 470R):
   GP16 green = NAND ID OK, GP17 yellow = activity blinking, GP18 red = error blinking */
#define LED_EXT_G 16
#define LED_EXT_Y 17
#define LED_EXT_R 18

#if defined(PICO_COLORED_STATUS_LED_AVAILABLE) && PICO_COLORED_STATUS_LED_AVAILABLE
#define NAND_USE_WS2812 1
#else
#define NAND_USE_WS2812 0
#endif

static uint32_t led_state = 0xFFFFFFFFu;
static bool led_manual = false;
static bool nand_id_ok = false;
static uint32_t err_until_ms = 0;

static uint32_t now_ms(void) { return to_ms_since_boot(get_absolute_time()); }

#if !NAND_USE_WS2812
static void led_builtin_set(bool on) {
#if defined(PICO_STATUS_LED_AVAILABLE) && PICO_STATUS_LED_AVAILABLE
    status_led_set_state(on);
#else
    (void)on;
#endif
}
#endif

static void led_ext_init(void) {
#if !NAND_USE_WS2812
    const int pins[3] = {LED_EXT_G, LED_EXT_Y, LED_EXT_R};
    for (int i = 0; i < 3; i++) {
        gpio_init(pins[i]); gpio_set_dir(pins[i], GPIO_OUT); gpio_put(pins[i], 0);
    }
#endif
}

/* called from the main loop: yellow blinks while a command is active,
   red blinks for 2 s after an error, green is solid while the NAND ID is valid. */
static void led_poll(void) {
#if !NAND_USE_WS2812
    if (led_manual) return;
    uint32_t now = now_ms();
    bool act = (led_state == LED_READ_A || led_state == LED_READ_B || led_state == LED_WRITE);
    bool err = (err_until_ms != 0 && (int32_t)(err_until_ms - now) > 0);
    gpio_put(LED_EXT_G, nand_id_ok);
    gpio_put(LED_EXT_Y, act && ((now / 80u) & 1u));
    gpio_put(LED_EXT_R, err && ((now / 120u) & 1u));
#endif
}

static void led_set(uint32_t c) {
    led_state = c;
#if NAND_USE_WS2812
    colored_status_led_set_on_with_color(c);          /* RP2040-Zero: WS2812 on GP16 */
#else
    led_builtin_set(c != 0 && c != LED_IDLE);          /* standard Pico / LuatOS: GP25 LED */
    if (led_manual) {                                  /* CMD_LED: R/G/B -> red/green/yellow LED */
        gpio_put(LED_EXT_R, ((c >> 16) & 0xFF) != 0);
        gpio_put(LED_EXT_G, ((c >> 8) & 0xFF) != 0);
        gpio_put(LED_EXT_Y, (c & 0xFF) != 0);
    } else {
        led_poll();
    }
#endif
}

static void led_error(void) {
    err_until_ms = now_ms() + 2000;
    led_set(LED_ERR);
}

static uint8_t req[4096];
static uint8_t resp[4096];

static int rd_byte(uint32_t to_us) { return getchar_timeout_us(to_us); }

static void send_resp(uint8_t cmd, uint8_t status, const uint8_t *data, uint16_t len) {
    if (len > sizeof(resp) - 5) len = (uint16_t)(sizeof(resp) - 5);
    resp[0] = 0x5A; resp[1] = cmd; resp[2] = status;
    resp[3] = len & 0xFF; resp[4] = (len >> 8) & 0xFF;
    if (len && data) memcpy(resp + 5, data, len);
    fwrite(resp, 1, 5 + len, stdout);
    fflush(stdout);
}

static uint32_t u32(const uint8_t *p) { return p[0] | (p[1]<<8) | (p[2]<<16) | ((uint32_t)p[3]<<24); }
static uint16_t u16(const uint8_t *p) { return p[0] | (p[1]<<8); }

static bool nand_id_matches(const uint8_t id[5]) {
    return id[0]==0x98 && id[1]==0xDA && id[2]==0x90 && id[3]==0x15 && id[4]==0x76;
}

static uint8_t write_result_status(nand_write_result_t r) {
    switch (r) {
    case NAND_WRITE_OK:        return ST_OK;
    case NAND_WRITE_TIMEOUT:   return ST_TIMEOUT;
    case NAND_WRITE_PROTECTED: return ST_PROTECTED;
    default:                   return ST_ERR;   /* failure or bad-block marker */
    }
}

/* ---- CMD_PINSCAN (0x0D): read-only pad-level check of the 15 NAND bus lines ----
 * For each line the firmware drives the RP2040 pad low, drives it high and
 * then lets it float, sampling the pad after each step.  The pad record gives
 * all three levels, so the host can tell an external pull resistor is present
 * (and which way) and whether anything is shorted to a rail.  NOTHING is
 * asserted on the NAND bus: this is only GPIO output/input toggling, no
 * command/address cycle is ever generated, so it is safe with U2 fitted or
 * empty.  It does however *toggle* the shared NAND net, so never run it while
 * another device (the camera) is connected to the same NAND.  The NAND pin
 * directions/levels are restored afterwards via nand_init(). */
#define PINSCAN_SAMPLE_US 50u
static void pin_scan_drive(uint8_t gpio, bool high) {
    gpio_init(gpio);
    gpio_disable_pulls(gpio);   /* kill internal pull (RY/BY# is pull-up by nand_init) */
    gpio_put(gpio, high);
    gpio_set_dir(gpio, GPIO_OUT);
}
static uint8_t pin_scan_line(uint8_t gpio) {
    /* hi: drive high, read back from the pad; lo: drive low, read back.
       Reading gpio_get() while the pad is an output returns the pad level
       (sio.gpio_in).  The pad enable is asserted AFTER the output latch is
       written, so the first driven level is the one written by gpio_put(). */
    pin_scan_drive(gpio, true);
    sleep_us(PINSCAN_SAMPLE_US);
    uint8_t hi = gpio_get(gpio) ? 1 : 0;
    pin_scan_drive(gpio, false);
    sleep_us(PINSCAN_SAMPLE_US);
    uint8_t lo = gpio_get(gpio) ? 1 : 0;
    /* release: back to input with every pull disabled */
    gpio_set_dir(gpio, GPIO_IN);
    gpio_disable_pulls(gpio);
    sleep_us(PINSCAN_SAMPLE_US);
    uint8_t fl = gpio_get(gpio) ? 1 : 0;
    return (uint8_t)(hi | (lo << 1) | (fl << 2));
}
static void pin_scan(uint8_t rec[15]) {
    static const uint8_t gpios[15] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    for (int i = 0; i < 15; i++) rec[i] = pin_scan_line(gpios[i]);
    nand_init();   /* restore NAND pin directions and idle levels */
}

static void handle(uint8_t cmd, const uint8_t *args, uint8_t arglen, const uint8_t *data, uint16_t dlen) {
    if (cmd != CMD_LED) led_manual = false;
    switch (cmd) {
    case CMD_ID: {
        uint8_t id[5];
        nand_read_id(id);
        bool ok = nand_id_matches(id);
        nand_id_ok = ok;
        if (!ok) led_error(); else { err_until_ms = 0; led_set(LED_READ_A); }
        send_resp(cmd, ST_OK, id, 5);
        break;
    }
    case CMD_LED: {                 /* manual LED test: args = R,G,B */
        if (arglen < 3) { send_resp(cmd, ST_BADPARAM, NULL, 0); break; }
        led_manual = true;
        led_set(((uint32_t)args[0] << 16) | ((uint32_t)args[1] << 8) | args[2]);
        send_resp(cmd, ST_OK, NULL, 0);
        break;
    }
    case CMD_DIAG: {                /* read-only NAND health check; flags in byte 0 */
        uint8_t id[5]; nand_read_id(id);
        bool ok = nand_id_matches(id);
        uint8_t all0 = 1, allf = 1;
        for (int i = 0; i < 5; i++) { if (id[i] != 0x00) all0 = 0; if (id[i] != 0xFF) allf = 0; }
        uint8_t status = nand_read_status();
        uint8_t sample[8] = {0};
        bool rd_attempted = ok;
        bool rd_ok = false;
        if (rd_attempted) rd_ok = nand_read_page_raw(0, 0, 0, sample, sizeof sample);
        uint8_t flags = 0;
        if (ok) flags |= 0x01;                 /* ID matches 98 DA 90 15 76 */
        if (all0) flags |= 0x02;               /* ID all 00: bus low / no device */
        if (allf) flags |= 0x04;               /* ID all FF: bus high / no device */
        if (rd_ok) flags |= 0x08;              /* page read completed (RY/BY did not time out) */
        if (rd_attempted) flags |= 0x10;       /* page read was attempted (ID ok) */
        if (rd_ok) {
            bool pf = 1, pz = 1;
            for (int i = 0; i < 8; i++) { if (sample[i] != 0xFF) pf = 0; if (sample[i] != 0x00) pz = 0; }
            if (pf) flags |= 0x20;             /* sample all FF: blank page (normal for an erased page) */
            if (pz) flags |= 0x40;             /* sample all 00: suspicious */
        }
        if (status & 0x40) flags |= 0x80;      /* status I/O6 = Ready/Busy (READY:1) */
        uint8_t out[15];
        out[0] = flags; memcpy(out + 1, id, 5); out[6] = status; memcpy(out + 7, sample, 8);
        nand_id_ok = ok;
        if (!ok) led_error(); else { err_until_ms = 0; led_set(LED_READ_A); }
        send_resp(cmd, ST_OK, out, sizeof out);
        break;
    }
    case CMD_PINSCAN: {
        uint8_t rec[15];
        pin_scan(rec);
        send_resp(cmd, ST_OK, rec, sizeof rec);
        break;
    }
    case CMD_PING: {
        static const char msg[] = "NAND_RAW_READER v0.9";
        send_resp(cmd, ST_OK, (const uint8_t *)msg, (uint16_t)(sizeof(msg) - 1));
        break;
    }
    case CMD_LOOP: {
#ifdef NAND_PINMAP_V5
        /* Bench-only BARE-GPIO loopback (NOT a NAND test): jumper GP0..GP6 to GP8..GP14
           respectively on a board with no NAND attached.  On v6 those pins are
           WP/ALE/RE/D0/D1/D2/CLE vs CE/D4/WE/D5/D6/RYBY/D7, so the NAND pin map is
           NOT used here and this must never be run with a NAND fitted.  Drives two
           patterns on GP0..6 and reads GP8..14 back.
           Returns bitmask: bit0 = pattern 0x2B ok, bit1 = pattern 0x54 ok. 0x03 = all good. */
        static const uint8_t pats[2] = {0x2B, 0x54};
        uint8_t r = 0;
        for (int i = 0; i < 7; i++) { gpio_init(i); gpio_set_dir(i, GPIO_OUT); }
        for (int i = 8; i <= 14; i++) { gpio_init(i); gpio_set_dir(i, GPIO_IN); }
        for (int k = 0; k < 2; k++) {
            for (int i = 0; i < 7; i++) gpio_put(i, (pats[k] >> i) & 1);
            busy_wait_at_least_cycles(2000);
            int good = 1;
            for (int i = 0; i < 7; i++)
                if (!!gpio_get(8 + i) != (bool)((pats[k] >> i) & 1)) { good = 0; break; }
            if (good) r |= (uint8_t)(1u << k);
        }
        nand_init();   /* restore NAND pin directions/levels */
        send_resp(cmd, ST_OK, &r, 1);
#else
        /* Disabled on v6 pin map to prevent bus contention when NAND is fitted. */
        send_resp(cmd, ST_BADPARAM, NULL, 0);
#endif
        break;
    }
    case CMD_INFO: {
        uint8_t b[8];
        b[0]=NAND_PAGE_RAW&0xFF; b[1]=(NAND_PAGE_RAW>>8)&0xFF;
        b[2]=NAND_PAGES_PER_BLOCK&0xFF; b[3]=(NAND_PAGES_PER_BLOCK>>8)&0xFF;
        b[4]=NAND_BLOCKS&0xFF; b[5]=(NAND_BLOCKS>>8)&0xFF; b[6]=(NAND_BLOCKS>>16)&0xFF; b[7]=(NAND_BLOCKS>>24)&0xFF;
        send_resp(cmd, ST_OK, b, 8);
        break;
    }
    case CMD_STATUS: {
        uint8_t s = nand_read_status();
        send_resp(cmd, ST_OK, &s, 1);
        break;
    }
    case CMD_RESET:
        if (!nand_reset()) {
            led_error();
            send_resp(cmd, ST_TIMEOUT, NULL, 0);
        } else {
            send_resp(cmd, ST_OK, NULL, 0);
        }
        break;
    case CMD_WP: {
        if (arglen < 1) { send_resp(cmd, ST_BADPARAM, NULL, 0); break; }
        bool enable = args[0] != 0;
        nand_wp_set(enable);
        /* Verify the REAL WP# through NAND status 70h I/O8, not our GP0 level:
           with JP1 open the pin stays low (protected) even though GP0 is high. */
        bool not_protected = nand_wp_get();
        if (enable && !not_protected) {
            nand_wp_set(false);   /* roll back GP0 low so hot-plugging JP1 cannot unlock write */
            led_error();
            send_resp(cmd, ST_PROTECTED, NULL, 0);
            break;
        }
        if (!enable && not_protected) {
            led_error();
            send_resp(cmd, ST_ERR, NULL, 0);
            break;
        }
        send_resp(cmd, ST_OK, NULL, 0);
        break;
    }
    case CMD_READPAGE: {
        if (arglen < 10) { send_resp(cmd, ST_BADPARAM, NULL, 0); break; }
        uint32_t block = u32(args); uint16_t page = u16(args+4);
        uint16_t col = u16(args+6); uint16_t len = u16(args+8);
        if (col > NAND_PAGE_RAW || len > NAND_PAGE_RAW - col ||
            page >= NAND_PAGES_PER_BLOCK || block >= NAND_BLOCKS) {
            send_resp(cmd, ST_BADPARAM, NULL, 0); break;
        }
        static uint8_t pagebuf[NAND_PAGE_RAW];
        led_set((block & 1) ? LED_READ_A : LED_READ_B);
        if (!nand_read_page_raw(block, page, col, pagebuf, len)) { led_error(); send_resp(cmd, ST_TIMEOUT, NULL, 0); break; }
        send_resp(cmd, ST_OK, pagebuf, len);
        break;
    }
    case CMD_ERASE: {
        if (arglen < 4) { send_resp(cmd, ST_BADPARAM, NULL, 0); break; }
        uint32_t block = u32(args);
        if (block >= NAND_BLOCKS) { send_resp(cmd, ST_BADPARAM, NULL, 0); break; }
        if (!nand_wp_get()) { send_resp(cmd, ST_PROTECTED, NULL, 0); break; }
        led_set(LED_WRITE);
        nand_write_result_t r = nand_erase_block(block);
        if (r != NAND_WRITE_OK) led_error();
        send_resp(cmd, write_result_status(r), NULL, 0);
        break;
    }
    case CMD_PROGRAM: {
        if (arglen < 10) { send_resp(cmd, ST_BADPARAM, NULL, 0); break; }
        uint32_t block = u32(args); uint16_t page = u16(args+4);
        uint16_t col = u16(args+6); uint16_t len = u16(args+8);
        if (len == 0 || len != dlen || col > NAND_PAGE_RAW || len > NAND_PAGE_RAW - col ||
            page >= NAND_PAGES_PER_BLOCK || block >= NAND_BLOCKS) {
            send_resp(cmd, ST_BADPARAM, NULL, 0); break;
        }
        if (!nand_wp_get()) { send_resp(cmd, ST_PROTECTED, NULL, 0); break; }
        led_set(LED_WRITE);
        nand_write_result_t r = nand_program_page_raw(block, page, col, data, len);
        if (r != NAND_WRITE_OK) led_error();
        send_resp(cmd, write_result_status(r), NULL, 0);
        break;
    }
    default:
        led_error();
        send_resp(cmd, ST_BADPARAM, NULL, 0);
    }
}

int main(void) {
    stdio_init_all();
    status_led_init();
    led_ext_init();
    led_set(LED_IDLE);
    nand_init();
    if (!nand_reset()) led_error();   /* RY/BY# timeout at power-up */
    {
        uint8_t id[5];
        nand_read_id(id);
        nand_id_ok = nand_id_matches(id);
        if (!nand_id_ok) led_error();       /* red blink 2 s on power-up if the NAND ID is wrong */
    }
    // wait for host CDC connection
    while (!stdio_usb_connected()) { led_poll(); sleep_ms(10); }

    uint32_t last_ms = to_ms_since_boot(get_absolute_time());
    uint32_t last_rx_ms = last_ms;

    uint8_t cmd = 0, arglen = 0; uint16_t dlen = 0;
    int state = 0;   // 0 sync,1 cmd,2 arglen,3 args,4 dlen lo,5 dlen hi,6 data,7 dispatch
    size_t argpos = 0, datapos = 0;
    uint8_t args[16];
    for (;;) {
        led_poll();
        uint32_t now = to_ms_since_boot(get_absolute_time());
        if (!stdio_usb_connected()) {
            /* Host unplugged/reset: discard any partial request and wait for
               a fresh 0xA5 sync byte after reconnecting. */
            state = 0; argpos = 0; datapos = 0;
            last_rx_ms = now;
        }
        int c = rd_byte(1000);
        now = to_ms_since_boot(get_absolute_time());
        if (c < 0) {
            uint32_t idle_ms = now - last_ms;
            if (led_manual) {
                if (idle_ms > 2000) { led_manual = false; led_set(LED_IDLE); }   /* manual colour expires */
            } else if (idle_ms > 300) {
                led_set(LED_IDLE);
            }
            /* No byte for 100 ms while mid-frame -> drop the partial frame and
               resynchronise on the next 0xA5. */
            if (state != 0 && (uint32_t)(now - last_rx_ms) >= FRAME_IDLE_TIMEOUT_MS) {
                state = 0; argpos = 0; datapos = 0;
                cmd = 0; arglen = 0; dlen = 0;
            }
            tight_loop_contents(); continue;
        }
        last_rx_ms = now;
        uint8_t b = (uint8_t)c;
        switch (state) {
        case 0: if (b == 0xA5) { state = 1; argpos = 0; datapos = 0; } break;
        case 1: cmd = b; state = 2; break;
        case 2: arglen = b; argpos = 0;
            if (arglen > sizeof(args)) { state = 0; break; }   // resync
            state = (arglen ? 3 : 4); break;
        case 3: args[argpos++] = b; if (argpos >= arglen) state = 4; break;
        case 4: dlen = b; state = 5; break;
        case 5: dlen |= (uint16_t)b << 8; datapos = 0;
            if (dlen > sizeof(req)) { state = 0; break; }       // resync
            state = (dlen ? 6 : 7); break;
        case 6: req[datapos++] = b; if (datapos >= dlen) state = 7; break;
        case 7: break;
        }
        if (state == 7) {
            handle(cmd, args, arglen, req, dlen);
            last_ms = to_ms_since_boot(get_absolute_time());
            state = 0;
        }
    }
    return 0;
}
