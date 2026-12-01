/*
 * Hello world for Arduino Uno R3 (ATmega328P).
 *
 * Blinks the on-board LED on D13 (PB5) and prints "Hello, world!" once
 * over USB serial (UART0 -> ATmega16U2 -> CDC ACM) at 9600 8N1.
 *
 * Bare-metal: only <avr/io.h>, <avr/pgmspace.h> and <util/delay.h>
 * from avr-libc. No Arduino core.
 */
#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

#include "input.h"

#define F_CPU_HZ 16000000UL
#define BAUD 9600UL
/* UBRR value for asynchronous double-speed mode: F_CPU/(8*BAUD)-1. At 9600
 * this gives 207 (9615 baud, 0.2% error); double speed also keeps the error
 * small at fast rates, where normal mode rounds badly on a 16 MHz part. */
#define UBRR_VALUE ((F_CPU_HZ / (8UL * BAUD)) - 1)

static const char numbers[] PROGMEM = "0123456789";

static void uart_init(void)
{
	UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
	UBRR0L = (uint8_t)UBRR_VALUE;
	UCSR0A = (1 << U2X0);
	UCSR0B = (1 << TXEN0);
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); /* 8 data bits, 1 stop bit */
}

static void uart_putc(char c)
{
	while (!(UCSR0A & (1 << UDRE0)))
		;
	UDR0 = (uint8_t)c;
}

static void uart_write_u32(uint32_t number)
{
	char digits[10]; /* 2^32 - 1 = 4294967295 needs 10 digits */
	uint8_t n = 0;

	if (number == 0) {
		uart_putc(pgm_read_byte(&numbers[0]));
		return;
	}

	while (number > 0) {
		digits[n++] = pgm_read_byte(&numbers[number % 10]);
		number /= 10;
	}

	while (n > 0)
		uart_putc(digits[--n]);
}

static void uart_writeln_u32(uint32_t number)
{
  uart_write_u32(number);
  uart_putc('\r');
  uart_putc('\n');
}

typedef struct {
    uint16_t id;
    uint16_t count;
} map_t;

int main(void)
{
  // Init
  uart_init();

  const uint16_t input_size = sizeof(input) >> 1;
  
  map_t maps[3] = {
    {0, 0},
    {0, 0},
    {0, 0}
  };

  // Step 1

  for (uint16_t i = 0; i < input_size; i++) {
    uint16_t id = pgm_read_word(&input[i]);
    uint16_t count = 1;
    for (uint16_t j = i+1; j < input_size; j++) {
      if (pgm_read_word(&input[j]) == id)
          count++;
    }

    // Update maps
    uint16_t min = UINT16_MAX;
    uint8_t map_min = 0;
    for (uint16_t k = 0; k < 3; k++)
        if (maps[k].count < min) {
            min = maps[k].count;
            map_min = k;
        }
    if (count > min) {
        maps[map_min].id = id;
        maps[map_min].count = count;
    }
  }

  uint32_t res = 1;
  for (uint8_t i = 0; i < 3; i++)
    res *= maps[i].id;
  uart_writeln_u32(res);

  // Step 2
  
  for (uint8_t i = 0; i < 3; i++)
    maps[i].count = UINT16_MAX;

  for (uint16_t i = 0; i < input_size; i++) {
    uint16_t id = pgm_read_word(&input[i]);
    uint16_t count = 0;
    for (uint16_t j = 0; j < input_size; j++) {
      if (pgm_read_word(&input[j]) == id)
          count++;
    }

    // Update maps
    uint16_t max = 0;
    uint8_t map_max = 0;
    for (uint16_t k = 0; k < 3; k++)
        if (maps[k].count > max) {
            max = maps[k].count;
            map_max = k;
        }
    if (count < max) {
        maps[map_max].id = id;
        maps[map_max].count = count;
    }
  }

  res = 1;
  for (uint8_t i = 0; i < 3; i++)
    res *= maps[i].id;
  uart_writeln_u32(res);

}
