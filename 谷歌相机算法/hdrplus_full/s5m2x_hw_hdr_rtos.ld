/*
 * s5m2x_hw_hdr_rtos.ld — S5M2X (AArch64 RTOS / QEMU) 固定基址扁平 .bin 链接脚本
 *
 * 默认加载基址 LOAD_ADDR = 0x11FE00000 (可通过 make hw_hdr_bin LOAD_ADDR=0x... 覆盖)。
 * 偏移 +0x0 处固定放置 s5m2x_rtos_entry_table_t ("S5M2XHDR" 魔数 + 全接口函数指针表)，
 * 便于 QEMU 内存注入或 RTOS loader 直接按固定基址查表调用。
 */
ENTRY(s5m2x_hw_hdr_execute)

PROVIDE(LOAD_ADDR = 0x11FE00000);

SECTIONS
{
    . = LOAD_ADDR;
    _s5m2x_bin_start = .;

    .rodata.entry : ALIGN(8) {
        KEEP(*(.rodata.entry))
    }

    .text : ALIGN(16) {
        *(.text.startup*)
        *(.text*)
    }

    .rodata : ALIGN(16) {
        *(.rodata*)
    }

    .data : ALIGN(16) {
        *(.data*)
    }

    .bss (NOLOAD) : ALIGN(16) {
        _s5m2x_bss_start = .;
        *(.bss*)
        *(COMMON)
        _s5m2x_bss_end = .;
    }

    _s5m2x_bin_end = .;

    /DISCARD/ : {
        *(.comment*)
        *(.note*)
        *(.eh_frame*)
        *(.ARM.attributes*)
    }
}
