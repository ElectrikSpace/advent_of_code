# GD32VF103 (RISC-V RV32IMAC) hello world, flashed over USB DFU.
#
#   make          build main.elf / main.bin
#   make run      flash main.bin through the ROM DFU bootloader
#                 (hold BOOT0, press reset, then run; the board restarts)
#   make monitor  print what the firmware sends on USART0 (PA9)
#   make clean
#
# Run ./setup.sh once first: it unpacks the RISC-V cross toolchain and
# dfu-util into ./toolchain without touching the system.

TOOLCHAIN    := $(CURDIR)/toolchain
BIN          := $(TOOLCHAIN)/usr/bin
RUNTIME_LIBS := $(TOOLCHAIN)/usr/lib/x86_64-linux-gnu

export LD_LIBRARY_PATH := $(RUNTIME_LIBS)

PREFIX  := $(BIN)/riscv64-unknown-elf-
CC      := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
SIZE    := $(PREFIX)size
DFU     := $(BIN)/dfu-util

ARCH := rv32imac
ABI  := ilp32

CFLAGS := -march=$(ARCH) -mabi=$(ABI) -mcmodel=medlow -O2 -Wall -Wextra \
          -ffreestanding -fno-asynchronous-unwind-tables \
          -nostdlib -nostartfiles

DFU_ID ?= 28e9:0189
PORT   ?= /dev/ttyUSB0
BAUD   ?= 115200

.PHONY: all run monitor clean

all: main.elf main.bin
	@$(SIZE) main.elf

main.elf: main.c gd32vf103.ld
	$(CC) $(CFLAGS) -T gd32vf103.ld -o $@ main.c -lgcc

main.bin: main.elf
	$(OBJCOPY) -O binary $< $@

run: main.bin
	$(DFU) -d $(DFU_ID) -a 0 -s 0x08000000:leave -D main.bin

monitor:
	screen $(PORT) $(BAUD)

clean:
	rm -f main.elf main.bin
