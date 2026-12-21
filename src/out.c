#include "out.h"
#include "port.h"

void out_str(const char *s) {
    while (*s) port_putc(*s++);
}

void out_u32(uint32_t v) {
    char buf[10];
    int n = 0;
    do {
        buf[n++] = (char)('0' + v % 10u);     /* digits come out backwards... */
        v /= 10u;
    } while (v);
    while (n) port_putc(buf[--n]);            /* ...so print them in reverse */
}

void out_milli(int32_t m) {
    if (m < 0) {
        port_putc('-');
        m = -m;
    }
    out_u32((uint32_t)m / 1000u);
    port_putc('.');
    uint32_t frac = (uint32_t)m % 1000u;
    port_putc((char)('0' + frac / 100u));
    port_putc((char)('0' + frac / 10u % 10u));
    port_putc((char)('0' + frac % 10u));
}
