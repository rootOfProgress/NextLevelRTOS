/*
 * STM32G070xB, RM0454 Table 3 (memory boundary addresses):
 *   Main flash: 0x0800 0000 - 0x0801 FFFF (128 KB)
 *   SRAM:       0x2000 0000 - 0x2000 8FFF (36 KB, parity disabled - default;
 *               with parity enabled via option bytes only 32 KB are usable)
 */
ram_size = 36K;
ram_start = 0x20000000;

EXTERN(bootstrap)
EXTERN(isr_vectors)
ENTRY(bootstrap)

MEMORY
{
	FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 128K
	RAM (rwx) : ORIGIN = ram_start, LENGTH = ram_size
}

SECTIONS
{
	.text :
	{
		KEEP(*(.isr_vector))
		*(.text)
		*(.text.*)
	} >FLASH

	/* Constant data into ROM memory*/
	.rodata :
	{
		. = ALIGN(4);
		*(.rodata)
		*(.rodata*)
		. = ALIGN(4);
	} >FLASH

	/* unwind tables, possibly pulled in by libgcc */
	.ARM.exidx :
	{
		*(.ARM.exidx* .gnu.linkonce.armexidx.*)
	} >FLASH

	/* Used by the startup to initialize data */
	_sidata = LOADADDR(.data);

	/* Initialized data sections into RAM memory */
	.data :
	{
		. = ALIGN(4);
		_sdata = .;
		*(.data)
		*(.data*)
		. = ALIGN(4);
		_edata = .;
	} >RAM AT> FLASH

	.bss (NOLOAD) :
	{
		. = ALIGN(4);
		_sbss = .;
		*(.bss)
		*(.bss*)
		*(COMMON)
		. = ALIGN(4);
		_ebss = .;
	} >RAM AT>RAM /* not part of the flash image */

	stack_top = ORIGIN(RAM) + LENGTH(RAM);
}
