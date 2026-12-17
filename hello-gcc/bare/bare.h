/* console of the cpu11 SoC (DL11 transmitter): CSR 0177564, buffer 0177566, bit 7 = ready */
#define XCSR (*(volatile unsigned short *)0177564)
#define XBUF (*(volatile unsigned short *)0177566)
static inline void bare_putc(char c)
{
    while (!(XCSR & 0200))
        ;
    XBUF = (unsigned char)c;
}
