#include "bare.h"
static const char msg[] = "Hello, GCC world!\r\n";
int main(void)
{
    const char *p = msg;
    int i, s = 0;

    while (*p)
        bare_putc(*p++);
    for (i = 1; i <= 10; i++)
        s += i;                          /* 55 */
    bare_putc('0' + s / 10);
    bare_putc('0' + s % 10);
    bare_putc('\r');
    bare_putc('\n');
    bare_putc('@');
    for (;;)
        ;
}
