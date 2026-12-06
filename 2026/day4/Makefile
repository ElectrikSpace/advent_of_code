# STM32L031 hello world, flashed over the ST-LINK USB probe with OpenOCD.
#
#   make        build main.elf / main.bin (ARM Cortex-M0+ guest)
#   make run    upload main.elf to the board and reset it (it starts running)
#   make monitor  print what the firmware sends on the ST-LINK virtual COM
#   make clean
#
# Run ./setup.sh once first: it unpacks the ARM cross toolchain and OpenOCD
# into ./toolchain without touching the system.

TOOLCHAIN    := $(CURDIR)/toolchain
BIN          := $(TOOLCHAIN)/usr/bin
RUNTIME_LIBS := $(TOOLCHAIN)/usr/lib/x86_64-linux-gnu
OPENOCD_SCRIPTS := $(TOOLCHAIN)/usr/share/openocd/scripts

# openocd links against the private libs unpacked into ./toolchain, so point
# the loader at them (same trick as day1's avrdude).
export LD_LIBRARY_PATH := $(RUNTIME_LIBS)

CC      := $(BIN)/arm-none-eabi-gcc
OBJCOPY := $(BIN)/arm-none-eabi-objcopy
SIZE    := $(BIN)/arm-none-eabi-size
OPENOCD := $(BIN)/openocd

MCU := cortex-m0plus

CFLAGS := -mcpu=$(MCU) -mthumb -O2 -Wall -Wextra -ffreestanding \
          -fno-asynchronous-unwind-tables -nostdlib -nostartfiles

PORT ?= /dev/ttyACM0
BAUD ?= 115200

.PHONY: all run monitor clean

all: main.elf main.bin
	@$(SIZE) main.elf

input.h: input convert_input.py
	python3 convert_input.py

main.elf: main.c input.h stm32l031.ld
	$(CC) $(CFLAGS) -T stm32l031.ld -o $@ main.c -lgcc

main.bin: main.elf
	$(OBJCOPY) -O binary $< $@

run: main.elf
	$(OPENOCD) -s $(OPENOCD_SCRIPTS) \
		-f interface/stlink.cfg -f target/stm32l0.cfg \
		-c "program main.elf verify reset exit"

monitor:
	screen $(PORT) $(BAUD)

clean:
	rm -f main.elf main.bin input.h
