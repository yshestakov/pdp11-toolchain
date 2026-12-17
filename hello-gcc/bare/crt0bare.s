        STACK = 037400          # below the loader's buffer of a 16 KB machine (vm2_boot)
        .text
        .globl start, _main, ___main
start:  mov     $STACK, sp
        jsr     pc, _main
1:      br      1b
___main:
        rts     pc
