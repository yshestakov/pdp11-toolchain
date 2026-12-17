# Bare-metal "hello" for the cpu11 FPGA boards (no RT-11 monitor, console through the DL11 CSR).
# Needs pdp11-aout-gcc/as/ld and tools/boot_loader.py of the cpu11-boards repository:
#   make BOOT_LOADER=/path/to/cpu11-boards/tools hello.tape
CC := pdp11-aout-gcc
export BOOT_LOADER

hello.tape: crt0bare.o hello-bare.o mktape.py
	python3 mktape.py -o $@ crt0bare.o hello-bare.o

%.o: %.c bare.h
	$(CC) -O1 -mbm2 -c -o $@ $<

%.o: %.s
	pdp11-aout-as -o $@ $<

clean:
	rm -f *.o hello.tape hello.tape.out
