CC ?= gcc
PROJECT_ROOT := .
SDCC_BIN := $(PROJECT_ROOT)/tools/sdcc-4.6.0/bin
SDCC := $(SDCC_BIN)/sdcc
ASZ80 := $(SDCC_BIN)/sdasz80
SDOBJCOPY := $(SDCC_BIN)/sdobjcopy

Z80_CORE := $(PROJECT_ROOT)/z80
BUILD := build
SIM := $(BUILD)/z80sim

SDCCFLAGS := -mz80 --std-c11 --nostdinc --nostdlib --no-std-crt0 \
             --code-loc 0x0000 --data-loc 0x8000 \
             -I$(PROJECT_ROOT)/tools/sdcc-4.6.0/share/sdcc/include

# Linker flag: emit a .map file next to the output for the size report
LDFLAGS := -Wl"-m"
# SDCC runtime library: provides __divulong/__modulong etc. (build uses --nostdlib)
SDCC_LIB := $(PROJECT_ROOT)/tools/sdcc-4.6.0/share/sdcc/lib

all: $(SIM) size

$(BUILD):
	mkdir -p $(BUILD)

$(SIM): sim.c $(Z80_CORE)/z80.c $(Z80_CORE)/z80.h | $(BUILD)
	$(CC) -O2 -std=c99 -Wall -Wextra -I$(Z80_CORE) -o $@ sim.c $(Z80_CORE)/z80.c

$(BUILD)/crt0.rel: crt0.s | $(BUILD)
	cp crt0.s $(BUILD)/crt0.s
	$(ASZ80) -xlos -g -o $(BUILD)/crt0.rel $(BUILD)/crt0.s && rm -f $(BUILD)/crt0.s

$(BUILD)/main.rel: main.c | $(BUILD)
	$(SDCC) $(SDCCFLAGS) -c -o $@ $<

$(BUILD)/main.ihx: $(BUILD)/crt0.rel $(BUILD)/main.rel
	$(SDCC) $(SDCCFLAGS) $(LDFLAGS) -o $@ $^ $(SDCC_LIB)/z80/z80.lib

$(BUILD)/main.bin: $(BUILD)/main.ihx
	$(SDOBJCOPY) -I ihex -O binary $< $@

# Report code (ROM, below 0x8000) and RAM (at/above 0x8000) usage from the linker map
size: $(BUILD)/main.bin
	@awk 'function h2d(s,  i,d,n){n=0;for(i=1;i<=length(s);i++){d=index("0123456789ABCDEF",toupper(substr(s,i,1)));if(d>0)n=n*16+d-1}return n} \
	     /^_[A-Za-z]/ && $$6=="bytes" {addr=h2d($$2);size=h2d($$3); \
	       if(addr>=32768){ram+=size;ramlist=ramlist sprintf("\n    %-14s 0x%04X  %5u B",$$1,addr,size)} \
	       else{rom+=size;romlist=romlist sprintf("\n    %-14s 0x%04X  %5u B",$$1,addr,size)}} \
	     END{printf "Memory usage:\n  Code (ROM) : %u bytes (%.2f%% of 32K)\n%s\n  RAM        : %u bytes\n%s\n", \
	         rom,rom/32768*100,romlist,ram,ramlist}' $(BUILD)/main.map

# Emit the compiler-generated assembly for main.c (C source interleaved as comments)
asm: $(BUILD)/main.asm

$(BUILD)/main.asm: main.c | $(BUILD)
	$(SDCC) $(SDCCFLAGS) -S --fverbose-asm -o $@ $<

run: all
	$(SIM) $(BUILD)/main.bin 0x0000

clean:
	rm -rf $(BUILD)

.PHONY: all run clean size asm
