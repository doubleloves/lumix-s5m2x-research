CC ?= clang
ZIG_BIN ?= .venv-mac/bin/python -m ziglang
ZIG_PY ?= $(ZIG_BIN) cc
LOAD_ADDR ?= 0x11FE00000
CFLAGS = -O3 -Wall -Wextra -std=c99 -ffast-math -pthread
LDFLAGS = -lm -pthread
SRCS = main.c align.c merge.c finish.c io_dng_lut.c livecomp_hook.c superres.c

all: hdrplus_full aarch64 hw_hdr_test hw_hdr_rtos hw_hdr_bin

hdrplus_full: $(SRCS) hdrplus.h
	$(CC) $(CFLAGS) -o $@ $(SRCS) $(LDFLAGS)

aarch64: $(SRCS) hdrplus.h
	$(ZIG_PY) -target aarch64-linux-musl -O3 -std=c99 -ffast-math -pthread -static -s -o hdrplus_full_a64 $(SRCS) $(LDFLAGS)

hw_hdr_test: s5m2x_hw_hdr.c s5m2x_hw_hdr.h s5m2x_isp_curves_data.h
	$(CC) -O2 -Wall -Wextra -std=c11 -DS5M2X_HW_HDR_SELFTEST -o $@ s5m2x_hw_hdr.c

hw_hdr_rtos: s5m2x_hw_hdr.c s5m2x_hw_hdr.h s5m2x_isp_curves_data.h
	$(ZIG_PY) -target aarch64-freestanding-none -O2 -Wall -Wextra -std=c11 -ffreestanding -fno-builtin -fPIC -DS5M2X_RTOS_TARGET -c s5m2x_hw_hdr.c -o s5m2x_hw_hdr_rtos.o

hw_hdr_bin: hw_hdr_rtos s5m2x_hw_hdr_rtos.ld
	$(ZIG_BIN) ld.lld -T s5m2x_hw_hdr_rtos.ld --defsym LOAD_ADDR=$(LOAD_ADDR) -nostdlib --gc-sections -o s5m2x_hw_hdr_rtos.elf s5m2x_hw_hdr_rtos.o
	$(ZIG_BIN) objcopy -O binary s5m2x_hw_hdr_rtos.elf s5m2x_hw_hdr_rtos.bin

clean:
	rm -f hdrplus_full hdrplus_full_a64 hw_hdr_test s5m2x_hw_hdr_rtos.o s5m2x_hw_hdr_rtos.elf s5m2x_hw_hdr_rtos.bin
