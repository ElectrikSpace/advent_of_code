/*
 * Hello world for the STM32L031 (Cortex-M0+), flashed over the ST-LINK
 * USB probe and printed on the ST-LINK virtual COM port (/dev/ttyACM0).
 *
 * Freestanding: no libc, no startup files. The vector table at the start
 * of flash provides the initial SP and the reset handler.
 */

#include <stdint.h>
#include <stdbool.h>

#include "input.h" // Input converted to a char array

/* --- register map (RM0367) ------------------------------------------- */

#define RCC_BASE    0x40021000UL
#define RCC_CR      (*(volatile uint32_t *)(RCC_BASE + 0x00))
#define RCC_CFGR    (*(volatile uint32_t *)(RCC_BASE + 0x0C))
#define RCC_IOPENR  (*(volatile uint32_t *)(RCC_BASE + 0x2C))
#define RCC_APB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x38))

#define GPIOA_BASE  0x50000000UL
#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRL  (*(volatile uint32_t *)(GPIOA_BASE + 0x20))

#define USART2_BASE 0x40004400UL
#define USART2_ISR  (*(volatile uint32_t *)(USART2_BASE + 0x1C))
#define USART2_TDR  (*(volatile uint32_t *)(USART2_BASE + 0x28))
#define USART2_BRR  (*(volatile uint32_t *)(USART2_BASE + 0x0C))
#define USART2_CR1  (*(volatile uint32_t *)(USART2_BASE + 0x00))

#define RCC_CR_HSION   (1UL << 0)
#define RCC_CR_HSIRDY  (1UL << 2)
#define RCC_IOPENR_GPIOAEN   (1UL << 0)
#define RCC_APB1ENR_USART2EN (1UL << 17)
#define USART2_ISR_TXE (1UL << 7)
#define USART2_CR1_UE  (1UL << 0)
#define USART2_CR1_RE  (1UL << 2)
#define USART2_CR1_TE  (1UL << 3)

/* --- startup ---------------------------------------------------------- */

extern unsigned long _estack;
extern unsigned long _sidata, _sdata, _edata, _sbss, _ebss;

void Reset_Handler(void);
void main(void);

/* Vector table: initial SP at 0x08000000, reset handler at 0x08000004. */
__attribute__((section(".isr_vector"), used))
const unsigned long vectors[2] = {
	(unsigned long)&_estack,
	(unsigned long)Reset_Handler,
};

void Reset_Handler(void)
{
	unsigned long *src = &_sidata;
	unsigned long *dst = &_sdata;

	while (dst < &_edata)
		*dst++ = *src++;
	dst = &_sbss;
	while (dst < &_ebss)
		*dst++ = 0;

	main();
	for (;;)
		;
}

/* --- hello world over USART2 (ST-LINK virtual COM) -------------------- */

static void usart2_init(void)
{
	/* Run the core from HSI instead of the 2 MHz MSI. */
	RCC_CR |= RCC_CR_HSION;
	while (!(RCC_CR & RCC_CR_HSIRDY))
		;
	RCC_CFGR = (RCC_CFGR & ~0x3UL) | 0x1UL; /* SYSCLK = HSI */
	while ((RCC_CFGR & 0xCUL) != 0x4UL)     /* wait for SWS = HSI */
		;

	RCC_IOPENR |= RCC_IOPENR_GPIOAEN;
	RCC_APB1ENR |= RCC_APB1ENR_USART2EN;

	/* PA2 = USART2_TX, PA3 = USART2_RX, both on alternate function 4. */
	GPIOA_MODER = (GPIOA_MODER & ~(0xFUL << 4)) | (0xAUL << 4);
	GPIOA_AFRL = (GPIOA_AFRL & ~(0xFFUL << 8)) | (0x44UL << 8);

	USART2_BRR = 16000000UL / 115200UL; /* 16 MHz / 115200 baud */
	USART2_CR1 = USART2_CR1_UE | USART2_CR1_TE | USART2_CR1_RE;
}

static void putc(char c)
{
	while (!(USART2_ISR & USART2_ISR_TXE))
		;
	USART2_TDR = (uint8_t)c;
}

static void puts(const char *s)
{
	while (*s)
		putc(*s++);
}

static void delay(void)
{
	volatile uint32_t i;
	for (i = 0; i < 800000; i++)
		;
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

uint32_t step1() {
  char* line = (char*) input;
  char instructions[64];

  uint32_t total = 0;
  while (*line != '\0') {
    uint32_t i = 0;
    uint32_t ins_count = 1;
    while (line[i] == '?')
      i++;

    instructions[0] = '?';
    while (true) {
      uint32_t k = i;
      while ((line[k] != '\n') && ((line[k] == '?') || (instructions[(k-i)%ins_count] == '?') || (line[k] == instructions[(k-i)%ins_count]))) {
        if (instructions[(k-i)%ins_count] == '?')
          instructions[(k-i)%ins_count] = line[k];
        k++;
      }
      if (line[k] == '\n')
        break;

      ins_count++;
      for (uint8_t n = 0; n < ins_count; n++)
        instructions[n] = '?';
    }

    total += ins_count;
    while (*line != '\n')
      line++;
    line++;
  }

  return total;
}

uint32_t step2() {
  char* line = (char*) input;
  char instructions[4096];

  uint32_t i = 0;
  uint32_t ins_count = 1;
  while (line[i] == '?')
    i++;

  instructions[0] = '?';
  while (true) {
    uint32_t k = i;
    uint32_t k_uncorrected = i;
    while ((line[k_uncorrected] != '\0') && 
           ((line[k_uncorrected] == '\n') || (line[k_uncorrected] == '?') || 
            (instructions[(k-i)%ins_count] == '?') || (line[k_uncorrected] == instructions[(k-i)%ins_count]))) {
      if (line[k_uncorrected] == '\n')
          k_uncorrected++;
      else {
          if (instructions[(k-i)%ins_count] == '?')
              instructions[(k-i)%ins_count] = line[k_uncorrected];
          k++;
          k_uncorrected++;
      }
    }
    if (line[k_uncorrected] == '\0')
      break;

    ins_count++;
    for (uint32_t n = 0; n < ins_count; n++)
      instructions[n] = '?';
  }

  return ins_count;
}

void main(void)
{
	usart2_init();
	for (;;) {
		puts("Step1: ");
        writeln_u32(step1());
		puts("Step2: ");
        writeln_u32(step2());
		delay();
	}
}
