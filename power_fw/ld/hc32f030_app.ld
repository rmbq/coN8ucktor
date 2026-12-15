/*
 * hc32f030_app.ld - power board application, linked behind the vendor
 * bootloader.
 *
 * Flash map (docs/power_board_bootloader.md section 1):
 *   0x0000..0x37FF  vendor bootloader        never touched
 *   0x3800..0xE7FF  update region (0xB000)   this image
 *   0xE800..0xFBFF  unused by the stock app  never used
 *   0xFC00..0xFDFF  factory calibration      never in the image, read only
 *   0xFE00..0xFFFF  settings                 never in the image
 * The FLASH region therefore ends at 0xE800 and the link fails if the image
 * does not fit.
 */
ENTRY(Reset_Handler)

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x00003800, LENGTH = 0x0000B000
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 0x00002000
}

__stack_size = 0x400;

SECTIONS
{
  /* Vector table first: the vendor bootloader jumps through 0x3800 */
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > FLASH

  .text :
  {
    *(.text .text.*)
    *(.rodata .rodata.*)
    /* image info table, found by the bootloader through vector slots 7..10 */
    . = ALIGN(4);
    KEEP(*(.app_info))
    . = ALIGN(4);
  } > FLASH

  /* No C++ exceptions, no constructors: unwind tables are not needed */
  /DISCARD/ :
  {
    *(.ARM.exidx*)
    *(.ARM.extab*)
  }

  _sidata = LOADADDR(.data);

  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data .data.*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT > FLASH

  .bss (NOLOAD) :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss .bss.*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM

  .stack (NOLOAD) :
  {
    . = ALIGN(8);
    . = . + __stack_size;
    . = ALIGN(8);
  } > RAM

  /* Stack at the top of RAM */
  __stack_top = ORIGIN(RAM) + LENGTH(RAM);
}
