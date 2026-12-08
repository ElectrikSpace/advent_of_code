/*
 * Hello world for the GD32VF103 (RISC-V RV32IMAC), flashed through the ROM
 * USB DFU bootloader and printed on USART0 (PA9 = TX, 115200 baud).
 *
 * Freestanding: no libc, no startup files. The reset handler at the start
 * of flash sets up the stack, copies .data and clears .bss.
 */

#include <stdint.h>

/* --- register map (GD32VF103 user manual) ----------------------------- */

#define RCU_BASE     0x40021000UL
#define RCU_APB2EN   (*(volatile uint32_t *)(RCU_BASE + 0x18))

#define GPIOA_BASE   0x40010800UL
#define GPIOA_CTL1   (*(volatile uint32_t *)(GPIOA_BASE + 0x04))

#define USART0_BASE  0x40013800UL
#define USART0_STAT  (*(volatile uint32_t *)(USART0_BASE + 0x00))
#define USART0_DATA  (*(volatile uint32_t *)(USART0_BASE + 0x04))
#define USART0_BAUD  (*(volatile uint32_t *)(USART0_BASE + 0x08))
#define USART0_CTL0  (*(volatile uint32_t *)(USART0_BASE + 0x0C))

#define IRC8M_HZ     8000000UL /* default system clock after reset */
#define BAUDRATE     115200UL

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;

void __attribute__((naked, section(".init"))) _start(void)
{
	__asm__ volatile(
		".option push\n"
		".option norelax\n"
		"la sp, _estack\n"
		".option pop\n"
		"j reset_handler\n");
}

static void uart_init(void)
{
	RCU_APB2EN |= (1u << 0) | (1u << 2) | (1u << 14); /* AFIO, GPIOA, USART0 */
	GPIOA_CTL1 = (GPIOA_CTL1 & ~(0xFu << 4)) | (0xBu << 4); /* PA9: AF push-pull, 50 MHz */
	USART0_BAUD = (IRC8M_HZ + BAUDRATE / 2) / BAUDRATE;
	USART0_CTL0 = (1u << 13) | (1u << 3); /* UEN | TEN */
}

static void uart_putc(char c)
{
	while (!(USART0_STAT & (1u << 7))) /* wait for TBE */
		;
	USART0_DATA = (uint8_t)c;
}

static void uart_puts(const char *s)
{
	while (*s)
		uart_putc(*s++);
}

int main(void)
{
	uart_init();
	for (;;) {
		uart_puts("Hello, world!\r\n");
		for (volatile uint32_t i = 0; i < 1000000; i++)
			;
	}
}

void reset_handler(void)
{
	uint32_t *src = &_sidata, *dst = &_sdata;
	while (dst < &_edata)
		*dst++ = *src++;
	for (dst = &_sbss; dst < &_ebss; dst++)
		*dst = 0;
	main();
	for (;;)
		;
}
