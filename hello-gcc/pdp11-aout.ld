OUTPUT_FORMAT("a.out-pdp11")
ENTRY(start)
STARTUP(crt0rt.o)
phys = 00001000;
SECTIONS
{
    .text phys : AT(phys) {
        code = .;
/*        crt0rt.o(.text)  => STARTUP(...) */
        *(.text)
        *(.rodata)
        . = ALIGN(010);
    }
    .data : {
        *(.data)
        . = ALIGN(010);
    }
    /* not in the file: the a.out header has its size (a_bss), lda2sav adds it to the high limit */
    .bss : {
        *(.bss)
        *(COMMON)
        . = ALIGN(010);
    }
    end = .;
}
