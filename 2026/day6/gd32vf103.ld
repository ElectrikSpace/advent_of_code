/* Linker script for the GD32VF103 (RV32IMAC): 128 KiB flash, 32 KiB SRAM. */
OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY
{
	flash (rx)  : ORIGIN = 0x08000000, LENGTH = 128K
	ram   (rwx) : ORIGIN = 0x20000000, LENGTH = 32K
}

_estack = ORIGIN(ram) + LENGTH(ram);

SECTIONS
{
	.text :
	{
		. = ALIGN(4);
		KEEP(*(.init))
		*(.text*)
		*(.rodata*)
		. = ALIGN(4);
	} > flash

	.data :
	{
		. = ALIGN(4);
		_sdata = .;
		*(.data*)
		*(.sdata*)
		. = ALIGN(4);
		_edata = .;
	} > ram AT> flash
	_sidata = LOADADDR(.data);

	.bss :
	{
		. = ALIGN(4);
		_sbss = .;
		*(.sbss*)
		*(.bss*)
		*(COMMON)
		. = ALIGN(4);
		_ebss = .;
	} > ram
}
