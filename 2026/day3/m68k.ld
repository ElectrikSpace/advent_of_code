/* Linker script for the freestanding m68k guest loaded at address 0 by the
 * rocket68 simulator. The vector table must be the first thing in the flat
 * binary so the CPU reset can pick up SSP/PC from addresses 0x0/0x4. */
OUTPUT_FORMAT("elf32-m68k")
OUTPUT_ARCH(m68k)
ENTRY(_start)

MEMORY
{
	RAM (rwx) : ORIGIN = 0x00000000, LENGTH = 1M
}

SECTIONS
{
	.vectors 0x0 : { KEEP(*(.vectors)) } > RAM
	.text    : { *(.text*) *(.rodata*) } > RAM
	.data    : { *(.data*) } > RAM
	.bss     : { *(.bss*) *(COMMON) } > RAM

	/DISCARD/ : { *(.note*) *(.comment) *(.eh_frame*) }
}
