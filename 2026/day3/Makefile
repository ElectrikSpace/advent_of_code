# Motorola 68000 main world, simulated with the rocket68 emulator.
#
#   make        build main.bin (m68k guest) and sim (native simulator)
#   make run    run main.bin on the simulator
#   make clean
#
# Run ./setup.sh once first: it unpacks the m68k cross toolchain into
# ./toolchain without touching the system.

TOOLCHAIN    := $(CURDIR)/toolchain
CROSS_BIN    := $(TOOLCHAIN)/usr/bin
RUNTIME_LIBS := $(TOOLCHAIN)/usr/lib/x86_64-linux-gnu

# The cross binutils link against the private libbfd/libctf unpacked into
# ./toolchain, so point the loader at them (same trick as day1's avrdude).
export LD_LIBRARY_PATH := $(RUNTIME_LIBS)

CC_M68K := $(CROSS_BIN)/m68k-linux-gnu-gcc
OBJCOPY := $(CROSS_BIN)/m68k-linux-gnu-objcopy
SIZE    := $(CROSS_BIN)/m68k-linux-gnu-size
CC_HOST := gcc

ROCKET68     := rocket68
ROCKET68_LIB := $(ROCKET68)/lib/librocket68.a

CFLAGS_M68K := -mcpu=68000 -O2 -Wall -Wextra -ffreestanding \
               -fno-asynchronous-unwind-tables -nostdlib -nostartfiles --save-temps
CFLAGS_HOST := -O2 -Wall -Wextra -I$(ROCKET68)/include

.PHONY: all run clean

all: main.bin sim
	@$(SIZE) main.elf
	@rom=$$(stat -c%s main.bin); \
	 bss=$$($(SIZE) main.elf | awk 'NR==2 {print $$3}'); \
	 ram=$$((bss + 0x80000)); \
	 echo "ROM (main.bin image): $$rom bytes"; \
	 echo "RAM (bss + 512 KiB stack): $$ram bytes"

grid.h: input convert_input.py
	python3 convert_input.py

main.elf: main.c divsi3.c grid.h m68k.ld
	$(CC_M68K) $(CFLAGS_M68K) -T m68k.ld -o $@ main.c divsi3.c

main.bin: main.elf
	$(OBJCOPY) -O binary $< $@

$(ROCKET68_LIB):
	$(MAKE) -C $(ROCKET68) static

sim: sim.c $(ROCKET68_LIB)
	$(CC_HOST) $(CFLAGS_HOST) -o $@ sim.c $(ROCKET68_LIB)

run: all
	./sim main.bin

clean:
	rm -f sim *.elf *.bin *.s *.i *.o grid.h
