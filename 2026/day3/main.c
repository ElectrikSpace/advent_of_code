/*
 * Hello world for the Motorola 68000, run inside the rocket68 simulator.
 *
 * Freestanding: no libc, no startup files. The reset vector table at address
 * 0 provides the initial SSP and PC. Characters are sent to the simulator's
 * memory-mapped UART data register at 0x00F00000; the simulator then halts
 * the CPU with STOP.
 */

#include <stdint.h>

#include "grid.h" // Input converted to a bit array

/* Memory-mapped UART data register seen by the host simulator. */
#define UART_DATA 0x00F00000UL

/* Top of the low 512 KiB, used as the initial supervisor stack pointer. */
#define INITIAL_SSP 0x00080000UL

void _start(void);

/* Reset vector: initial SSP at 0x0, initial PC at 0x4. Must sit at address 0. */
const unsigned long vectors[2] __attribute__((section(".vectors"), used)) = {
	INITIAL_SSP,
	(unsigned long)_start,
};

static void putc(char c)
{
	*(volatile char *)UART_DATA = c;
}

static void write_u32(uint32_t number)
{
    char digits[10]; /* 2^32 - 1 = 4294967295 needs 10 digits */
    uint8_t n = 0;

    if (number == 0) {
        putc('0');
        return;
    }

    while (number > 0) {
        digits[n++] = '0' + (number % 10);
        number /= 10;
    }

    while (n > 0)
        putc(digits[--n]);
}

static void writeln_u32(uint32_t number)
{
  write_u32(number);
  putc('\r');
  putc('\n');
}

static uint16_t min(uint16_t a, uint16_t b) {
  if (a <= b)
    return a;
  return b;
}

uint32_t step1() {
    uint32_t squares = 0;
    for (uint16_t i = 0; i < HEIGHT; i++) {
        for (uint16_t j = 0; j < WIDTH; j++) {
            uint32_t top_left = i*WIDTH + j;
            if (!grid[top_left])
              continue;
            uint16_t max = min(WIDTH-j, HEIGHT-i);
            uint32_t top_right = top_left;
            uint32_t bottom_left = top_left;
            uint32_t bottom_right = top_left;
            for (uint16_t offset = 1; offset < max; offset++) {
                top_right += 1;
                bottom_left += WIDTH;
                bottom_right += WIDTH + 1;
                if (grid[top_right] && grid[bottom_left] && grid[bottom_right])
                  squares++;
            }
        }
    }

   return squares;
}

uint32_t step2() {
    uint32_t squares = 0;
    for (int16_t i = 0; i < HEIGHT; i++) {
        for (int16_t j = 0; j < WIDTH; j++) {
            if (!grid[i*WIDTH+j])
              continue;
            for (int16_t i2 = i; i2 < HEIGHT; i2++) {
                int16_t jstart = (i2 == i) ? (j+1) : 0;
                for (int16_t j2 = jstart; j2 < WIDTH; j2++) {
                    if (!grid[i2*WIDTH + j2])
                      continue;
                    int16_t di = i2-i;
                    int16_t dj = j2-j;
                    if (((i+dj) < 0 || (j-di) < 0))
                      continue;
                    if (((i+dj+di) < 0) || (j-di+dj) < 0)
                      continue;
                    if (((i+dj) >= HEIGHT) || (j-di) >= WIDTH)
                      continue;
                    if (((i+dj+di) >= HEIGHT) || (j-di+dj) >= WIDTH)
                      continue;
                    if (grid[(i+dj)*WIDTH+j-di] && grid[(i+di+dj)*WIDTH+j-di+dj])
                      squares++;
                }
            }
        }
    }

   return squares >> 1;
}

void _start(void)
{
    writeln_u32(step1());
    writeln_u32(step2());

	/* STOP with all interrupts masked: halts the CPU until the next reset. */
	__asm__ volatile("stop #0x2700");

	for (;;)
		;
}
