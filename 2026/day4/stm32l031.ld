/* Linker script for the STM32L031K6: 32 KiB flash, 8 KiB SRAM. */
MEMORY
{
	flash (rx)  : ORIGIN = 0x08000000, LENGTH = 32K
	ram   (rwx) : ORIGIN = 0x20000000, LENGTH = 8K
}

_estack = ORIGIN(ram) + LENGTH(ram);

SECTIONS
{
	.isr_vector :
	{
		. = ALIGN(4);
		KEEP(*(.isr_vector))
		. = ALIGN(4);
	} > flash

	.text :
	{
		. = ALIGN(4);
		*(.text*)
		*(.rodata*)
		. = ALIGN(4);
	} > flash

	.data :
	{
		. = ALIGN(4);
		_sdata = .;
		*(.data*)
		. = ALIGN(4);
		_edata = .;
	} > ram AT> flash
	_sidata = LOADADDR(.data);

	.bss :
	{
		. = ALIGN(4);
		_sbss = .;
		*(.bss*)
		*(COMMON)
		. = ALIGN(4);
		_ebss = .;
	} > ram
}
