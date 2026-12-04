/*
 * Host simulator: runs a flat m68k binary on the rocket68 CPU core.
 *
 * Usage: ./sim [program.bin]
 *
 * The guest's memory-mapped UART data register lives at 0x00F00000 (outside
 * the 1 MiB of RAM). Write callbacks replace rocket68's default memory
 * writes, so they route UART bytes to stdout and everything else into RAM.
 * The guest ends with STOP, which latches cpu.stopped.
 */
#include <rocket68.h>

#include <stdio.h>
#include <stdlib.h>

#define RAM_SIZE (1024 * 1024)
#define UART_DATA 0x00F00000UL

static void ram_write(M68kCpu *cpu, u32 address, const u8 *bytes, u32 size)
{
	if (address < cpu->memory_size && address + size <= cpu->memory_size)
		for (u32 i = 0; i < size; i++)
			cpu->memory[address + i] = bytes[i];
}

static void write8_cb(M68kCpu *cpu, u32 address, u8 value)
{
	if (address == UART_DATA) {
		putchar(value);
		fflush(stdout);
		return;
	}
	ram_write(cpu, address, &value, 1);
}

static void write16_cb(M68kCpu *cpu, u32 address, u16 value)
{
	if (address == UART_DATA) {
		putchar(value >> 8);
		putchar(value & 0xff);
		fflush(stdout);
		return;
	}
	u8 bytes[2] = {(u8)(value >> 8), (u8)value};
	ram_write(cpu, address, bytes, 2);
}

static void write32_cb(M68kCpu *cpu, u32 address, u32 value)
{
	if (address == UART_DATA) {
		putchar(value >> 24);
		putchar(value >> 16);
		putchar(value >> 8);
		putchar(value);
		fflush(stdout);
		return;
	}
	u8 bytes[4] = {(u8)(value >> 24), (u8)(value >> 16), (u8)(value >> 8), (u8)value};
	ram_write(cpu, address, bytes, 4);
}

int main(int argc, char **argv)
{
	const char *program = argc > 1 ? argv[1] : "hello.bin";

	u8 *ram = calloc(RAM_SIZE, 1);
	if (!ram) {
		fprintf(stderr, "out of memory\n");
		return 1;
	}

	M68kCpu cpu;
	m68k_init(&cpu, ram, RAM_SIZE);
	m68k_set_write8_callback(&cpu, write8_cb);
	m68k_set_write16_callback(&cpu, write16_cb);
	m68k_set_write32_callback(&cpu, write32_cb);

	u32 loaded = 0;
	if (!m68k_load_bin(&cpu, program, 0, &loaded)) {
		fprintf(stderr, "cannot open %s\n", program);
		free(ram);
		return 1;
	}
	printf("[sim] loaded %u bytes from %s at 0x00000000\n", loaded, program);

	m68k_reset(&cpu);

	/* Step instruction by instruction and measure with m68k_cycles_run(),
	 * so the count stops exactly when STOP latches cpu.stopped.
	 * m68k_execute() would keep burning idle STOP cycles until its whole
	 * timeslice is spent and report the full slice size instead. */
	const int cycle_limit = 1000000000; /* safety cap if the guest never halts */
	int start = m68k_cycles_run(&cpu);
	while (!cpu.stopped && m68k_cycles_run(&cpu) - start < cycle_limit)
		m68k_step(&cpu);
	int total = m68k_cycles_run(&cpu) - start;

	printf("\n[sim] CPU %s after %d cycles, PC=0x%08lX\n",
	       cpu.stopped ? "halted (STOP)" : "stopped running",
	       total, (unsigned long)cpu.pc);

	free(ram);
	return 0;
}
