/*ENTRY(_start);*/

. = 0x80000000;

SECTIONS {
    .text : ALIGN(4K) {
        *(.text);
    }

    .bss : ALIGN(4K) {
        . = ALIGN(16);
        *(.sbss .sbss.*)
        . = ALIGN(16);
        *(.bss .bss.*)
        PROVIDE(global_pointer = .);
    }

    .rodata : ALIGN(4K) {
        . = ALIGN(16);
        *(.srodata .srodata.*)
        . = ALIGN(16);
        *(.rodata .rodata.*)
    }

    .data : ALIGN(4K) {
        . = ALIGN(16);
        *(.sdata .sdata.*)
        . = ALIGN(16);
        *(.data .data.*)
    }

    .begin : ALIGN(4K) {
        PROVIDE(memory_start = .);
    }
 }
