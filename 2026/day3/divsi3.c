/*
 * 32-bit unsigned divide/modulo helpers for the 68000.
 *
 * The toolchain's prebuilt libgcc.a targets the 68020 and uses BSR.L
 * (32-bit displacement), which the 68000 core misreads as BSR.W and jumps
 * to a wild address. We therefore provide these two symbols ourselves,
 * compiled for -mcpu=68000, using only shifts/subtracts/compares.
 */
#include <stdint.h>

static void udivmodsi3(uint32_t n, uint32_t d, uint32_t *q_out, uint32_t *r_out)
{
	uint32_t q = 0;
	uint32_t r = 0;

	for (int i = 31; i >= 0; i--) {
		uint32_t carry = r >> 31;
		r = (r << 1) | ((n >> i) & 1u);
		if (carry || r >= d) {
			r -= d;
			q |= 1u << i;
		}
	}
	*q_out = q;
	*r_out = r;
}

uint32_t __udivsi3(uint32_t n, uint32_t d)
{
	uint32_t q, r;
	udivmodsi3(n, d, &q, &r);
	return q;
}

uint32_t __umodsi3(uint32_t n, uint32_t d)
{
	uint32_t q, r;
	udivmodsi3(n, d, &q, &r);
	return r;
}
