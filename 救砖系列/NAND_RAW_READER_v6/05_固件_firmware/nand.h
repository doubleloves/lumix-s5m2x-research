// nand.h — TC58NVG1S3HBAI6 (2Gb SLC, 8-bit async NAND, 3.3V) timed-GPIO driver.
// Pin map (RP2040 GPIO), matches NAND_RAW_READER v6 schematic:
//   v6 map: D0..D7 = GP3,4,5,7,9,11,12,14 ; CLE=6 ; ALE=1 ; CE#=8 ; WE#=10 ; RE#=2 ; RY/BY#=13 ; WP_CTL=0
//   (v3/v5 map: D0..D7=GP0..7, CLE=8, ALE=9, CE#=10, WE#=11, RE#=12, RY/BY#=13, WP_CTL=14; -DNAND_PINMAP_V5)
// Async mode-0 timing, conservative. WP# is gated by the WP_EN jumper in hardware:
// driving WP_CTL high only enables writes when the jumper is fitted.  The real
// protection state is read from NAND status 70h, I/O8 (bit 7): 1 = not protected.
#ifndef NAND_H
#define NAND_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define NAND_PAGE_MAIN   2048
#define NAND_PAGE_SPARE  128
#define NAND_PAGE_RAW    (NAND_PAGE_MAIN + NAND_PAGE_SPARE)   // 2176
#define NAND_PAGES_PER_BLOCK 64
#define NAND_BLOCKS      2048

/* v6 合宙 LuatOS carrier — GPIO remap so the 15-line NAND bus is ordered
 * after the BGA ball order (no crossing, 3W routing):
 *   D0=GP3 D1=GP4 D2=GP5 D3=GP7 D4=GP9 D5=GP11 D6=GP12 D7=GP14
 *   CLE=GP6 ALE=GP1 CE#=GP8 WE#=GP10 RE#=GP2 RY/BY#=GP13 WP_CTL=GP0
 * Compile with -DNAND_PINMAP_V5 for the old v3/v5 contiguous map
 * (D0..D7=GP0..7, CLE=8, ALE=9, CE#=10, WE#=11, RE#=12, RYBY=13, WP=14). */
#ifndef NAND_PINMAP_V5
static const uint8_t NAND_D_PINS[8] = {3, 4, 5, 7, 9, 11, 12, 14};
#define PIN_CLE  6
#define PIN_ALE  1
#define PIN_CE_N 8
#define PIN_WE_N 10
#define PIN_RE_N 2
#define PIN_RYBY 13
#define PIN_WP   0
#else
#define NAND_D_PINS_INIT 1
static const uint8_t NAND_D_PINS[8] = {0, 1, 2, 3, 4, 5, 6, 7};
#define PIN_CLE  8
#define PIN_ALE  9
#define PIN_CE_N 10
#define PIN_WE_N 11
#define PIN_RE_N 12
#define PIN_RYBY 13
#define PIN_WP   14
#endif

typedef enum {
    NAND_WRITE_OK = 0,
    NAND_WRITE_ERROR,       // status I/O1 reports program/erase failure
    NAND_WRITE_TIMEOUT,     // RY/BY# stayed busy until the timeout expired
    NAND_WRITE_PROTECTED,   // status I/O8 says WP# is low (write protected)
    NAND_WRITE_BADBLOCK,    // block page 0 has a 0x00 factory bad-block marker
} nand_write_result_t;

void nand_init(void);
bool nand_reset(void);       // false if RY/BY# did not return ready in time
bool nand_read_id(uint8_t id[5]);
uint8_t nand_read_status(void);
bool nand_wait_ready(uint32_t timeout_us);
// Read len bytes (<= NAND_PAGE_RAW - col) starting at column col of (block,page).
bool nand_read_page_raw(uint32_t block, uint32_t page, uint32_t col, uint8_t *buf, size_t len);
// Write operations verify the real WP# state through status 70h bit 7 before
// and after the operation.  They refuse blocks whose page-0 spare marker byte
// (column 2048) is 0x00, and never erase such a block.
nand_write_result_t nand_erase_block(uint32_t block);
nand_write_result_t nand_program_page_raw(uint32_t block, uint32_t page, uint32_t col, const uint8_t *data, size_t len);
// Drive WP_CTL and wait tWW; the getter reads NAND status 70h I/O8 (true = NOT
// protected), never the GPIO output level driven by this MCU.
void nand_wp_set(bool enable_write);
bool nand_wp_get(void);

#endif
