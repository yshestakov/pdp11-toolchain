
# GNU bintuils plus GCC and PDP11

hello

## Dependencies

 - GCC 8.2.0+ (`-mbm2` needs the 1801BM1/BM2 port)
 - GNU binutils
 - bin2load  https://github.com/jguillaumes/retroutils/tree/master/bin2load (only for `hello.lda`)
 - simh

## Compile hello-world

There is the `Makefile` with rules to build the `hello` application

    make

## Make the RT-11 .SAV with GNU tools only

    make hello.sav

`lda2sav` reads the linked a.out directly (`pdp11-aout.ld`: text at 01000, then `.data`, `.bss`) and writes block 0 of the
.SAV as the RT-11 Volume and File Formats Manual describes it (table 2-10): start address (040) = the a.out entry, initial SP (042)
= 01000 (`-s`), high limit (050) = end of `.data` + `.bss`, the memory bitmap at 0360. `-b` is the load address of the a.out
(its header has none, default 01000). An `.LDA` file (`bin2load`) is still accepted as the input.

Programmed requests are in `rt11.h` (`rt11_ttyout`, `rt11_print`, `rt11_exit`): the argument is bound to R0, as the EMT needs.
`.PRINT` appends CR/LF to an ASCIZ string (a 0200 terminator suppresses it); `.TTYOUT` waits for room itself.

## Run on an FPGA board (no monitor): `bare/`

RT-11 requests need the monitor, which the cpu11 boards do not have. `bare/` is a bare-metal variant (console CSR 0177564/6)
that `bare/mktape.py` turns into a bootstrap tape for the 14-word loader of the `vm2_boot` target of the cpu11-boards repository:

    cd bare && make BOOT_LOADER=<cpu11-boards>/tools hello.tape
    # <cpu11-boards>/tools/cpu11_mux.py run /dev/ttyUSB0 --link-dir /tmp/cpu11 --pidfile /tmp/cpu11.pid --lda hello.tape

Tested on the QA7 board with the vm2: 10 of 10 loads print `Hello, GCC world!` and `55`. The code is at most 214 bytes.

## Notes

 - `ld -T pdp11-sav.ld` with `OUTPUT_FORMAT("binary")` cannot be used for a .SAV: absolute relocations of a.out-pdp11 inputs come
   out off by the section address when the output is not a.out. Link to a.out first.
 - This GCC emits uninitialised statics into `.data` (`.=.+ N`), so `.bss` stays empty.
 - Not tested: the RT-11 `.SAV` under SIMH with these changes (the `make run` flow).

## Generate IHEX or SREC images

    make hello.hex

or

    make hello.srec


## Run in the simh

	$(SIMH) simh.ini

or simply run it:

    make run

Content of simh.ini:

    set cpu 11/05 64K idle
    set console wru=035
    set tto 8b
    sh cpu
    load hello.lda
    e pc
    e -m 001000:01100
    g 
    e sp
    bye


## Decompile IHEX

    pdp11-aout-objdump -m pdp11 -D hello.hex

## Decompile SREC

    pdp11-aout-objdump -m pdp11 -D hello.srec


## some notes

    In [20]: oct(0xff ^ ((1<<(8-n))-1))
    Out[20]: '0360'

    In [21]: n=2

    In [22]: oct(0xff ^ ((1<<(8-n))-1))
    Out[22]: '0300'

    In [23]: oct(0xff ^ ((1<<(32-n))-1))
    Out[23]: '07777777400'

    In [24]: oct(0xffffffff ^ ((1<<(32-n))-1))
    Out[24]: '030000000000'

