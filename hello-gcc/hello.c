/*
 * hello world for RT-11, built with GCC
 */
#include "hello.h"

/* .PRINT adds CR/LF to an ASCIZ string, so the message has none */
const char msg[] = "\tHello, GCC world!";

int main(int argc, char** argv)
{
    int c;

    for (c = 0; c < 8; c++)
        rt11_ttyout('@');
    rt11_ttyout('\r');
    rt11_ttyout('\n');

    rt11_print(msg);

    rt11_ttyout('=');
    rt11_ttyout('\r');
    rt11_ttyout('\n');

    puts(msg);

    rt11_ttyout('=');
    rt11_ttyout('\r');
    rt11_ttyout('\n');
    return 0;
}
