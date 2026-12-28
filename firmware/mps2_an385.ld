ENTRY(Reset_Handler)

MEMORY
{
  rom (rx)  : ORIGIN = 0, LENGTH = 4M
  ram (!rx) : ORIGIN = 0x20000000, LENGTH = 4M
}

SECTIONS
{
  .isr_vector : { KEEP(*(.isr_vector)) } >rom
  .text : { *(.text) *(.text.*) } >rom
  .rodata : { *(.rodata) *(.rodata.*) . = ALIGN(4);} >rom
  .data : { _data_start = LOADADDR(.data); _data = . ; *(.data) *(.data.*); . = ALIGN(4); _edata = . ;} >ram AT >rom 
  .bss : { _bss = . ; *(.bss) *(.bss.*); . = ALIGN(4); _ebss = . ;} >ram
  .noinit (NOLOAD) : { *(.noinit) *(.noinit.*) } >ram

  _estack = ORIGIN(ram) + LENGTH(ram);
  uart0 = 0x40004000;
  _stack_size = 0x1000;
  ASSERT(ADDR(.noinit) + SIZEOF(.noinit) + _stack_size <= _estack, "Not enough RAM for the stack")
}
