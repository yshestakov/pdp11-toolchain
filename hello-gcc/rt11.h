/*
 * rt11.h - RT-11 programmed requests (EMT) for GCC
 *
 * Source: RT-11 Programmer's Reference Manual (AA-H378C-TC): the EMT code of each
 * request is in the table of section 1.x; "all registers except R0 are preserved
 * across a programmed request", R0 is unpredictable unless the request returns
 * a value in it.
 *
 * The argument of these requests is in R0, so the asm statements bind it to R0
 * (a plain "r" constraint lets GCC choose any register, which works only by luck).
 */
#ifndef RT11_H
#define RT11_H 1

/* .TTYOUT (EMT 341): print the character in R0; waits for room in the monitor's
 * buffer (only .TTOUTR returns with the carry bit set), R0 is preserved. */
static inline void rt11_ttyout(char c)
{
    register int r0 __asm__("r0") = (unsigned char)c;
    __asm__ volatile ("emt 0341" : "+r" (r0) : : "cc", "memory");
}

/* .PRINT (EMT 351): print the string at R0. An ASCIZ string is followed by
 * CR/LF; a string terminated by a 0200 byte is not. */
static inline void rt11_print(const char *s)
{
    register const char *r0 __asm__("r0") = s;
    __asm__ volatile ("emt 0351" : "+r" (r0) : : "cc", "memory");
}

/* .EXIT (EMT 350): return to the monitor. */
static inline void __attribute__((noreturn)) rt11_exit(void)
{
    __asm__ volatile ("emt 0350");
    __builtin_unreachable();
}

#endif
