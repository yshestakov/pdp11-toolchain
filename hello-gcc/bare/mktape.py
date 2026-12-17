#!/usr/bin/env python3
"""Link a bare-metal program and make a bootstrap tape for the cpu11 boards (vm2_boot, 16 KB RAM).

  mktape.py [--mem-kb 16] -o hello.tape crt0bare.o hello-bare.o

The tape format (tools/boot_loader.py of the cpu11-boards repository, BOOT_LOADER=<dir of tools/>)
stores the code just below the loader and jumps to it, so the program is linked for an address
that depends on its length: link once to find the length, then again at the address the tape needs.
The code is at most 214 bytes. a.out-pdp11 has no load address in its header, the text and data
following the 16 byte header are the image.
"""
import argparse
import os
import struct
import subprocess
import sys

sys.path.insert(0, os.environ.get("BOOT_LOADER", os.path.join(os.path.dirname(__file__), "../../../cpu11-boards/tools")))
import boot_loader as bl

LD = os.environ.get("LD", "pdp11-aout-ld")


def link(objs, base, out):
    subprocess.run([LD, "-Ttext", "0x%x" % base, "-e", "start", "-o", out] + objs, check=True)
    d = open(out, "rb").read()
    _, text, data, bss, _, entry = struct.unpack("<6H", d[:12])
    code = d[16:16 + text + data]
    return code + (b"\0" if len(code) % 2 else b""), entry


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--mem-kb", type=int, default=16)
    ap.add_argument("-o", "--output", required=True)
    ap.add_argument("objs", nargs="+")
    a = ap.parse_args()
    out = a.output + ".out"
    code, _ = link(a.objs, 0x2000, out)                 # pass 1: the length
    _, entry = bl.bootstrap_tape(bytes(len(code)), a.mem_kb)
    code, e = link(a.objs, entry, out)                  # pass 2: at the address of the tape
    tape, entry2 = bl.bootstrap_tape(code, a.mem_kb)
    assert e == entry2, "entry %o is not the tape's %o: start must be the first code" % (e, entry2)
    open(a.output, "wb").write(tape)
    print("%s: %d bytes of code at 0%o, tape %d bytes" % (a.output, len(code), entry, len(tape)))


if __name__ == "__main__":
    main()
