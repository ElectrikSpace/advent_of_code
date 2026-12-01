# Bare-metal Arduino Uno R3 build, using only the toolchain unpacked in ./toolchain.
#
#   make            build main.hex
#   make upload     flash it over USB (no root needed, you are in 'dialout')
#   make verify     read the flash back and check it against main.hex
#   make monitor    print what the sketch sends back over serial
#   make clean

MCU        := atmega328p
F_CPU      := 16000000UL
# Sketch baud rate: must match #define BAUD in main.c. Only the serial monitor
# cares. The upload link is separate, see BOOTLOADER_BAUD.
BAUD       := 9600
BOOTLOADER_BAUD := 115200
PORT       ?= /dev/ttyACM0
PROGRAMMER ?= arduino

TOOLCHAIN    := $(CURDIR)/toolchain
BIN          := $(TOOLCHAIN)/usr/bin
RUNTIME_LIBS := $(TOOLCHAIN)/usr/lib/x86_64-linux-gnu
AVRDUDE_CONF := $(TOOLCHAIN)/etc/avrdude.conf

CC      := $(BIN)/avr-gcc
OBJCOPY := $(BIN)/avr-objcopy
SIZE    := $(BIN)/avr-size
AVRDUDE := LD_LIBRARY_PATH=$(RUNTIME_LIBS) $(BIN)/avrdude -C $(AVRDUDE_CONF) \
           -p $(MCU) -c $(PROGRAMMER) -P $(PORT) -b $(BOOTLOADER_BAUD)

CFLAGS := -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=gnu99

.PHONY: all upload verify monitor clean

all: main.hex

main.elf: main.c
	$(CC) $(CFLAGS) -o $@ $<

main.hex: main.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@
	$(SIZE) --mcu=$(MCU) -C main.elf

upload: main.hex
	$(AVRDUDE) -U flash:w:main.hex:i

verify: main.hex
	$(AVRDUDE) -U flash:v:main.hex:i

monitor:
	screen /dev/ttyACM0 9600

clean:
	rm -f main.elf main.hex
