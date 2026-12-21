#include "filter.h"

static uint16_t median3(uint16_t a, uint16_t b, uint16_t c) {
    if (a > b) { uint16_t t = a; a = b; b = t; }   /* now a <= b */
    if (b > c) b = c;                               /* b = min(b, c) */
    return a > b ? a : b;                           /* median = max(a, min(b, c)) */
}

void filter_init(filter_t *f) {
    f->hist[0] = f->hist[1] = f->hist[2] = 0;
    f->n = 0;
    f->avg_q8 = 0;
}

uint16_t filter_push(filter_t *f, uint16_t raw) {
    f->hist[f->n % 3u] = raw;
    f->n++;
    if (f->n < 3u) {                       /* not enough history yet: pass through */
        f->avg_q8 = (int32_t)raw << 8;
        return raw;
    }
    uint16_t m = median3(f->hist[0], f->hist[1], f->hist[2]);
    /* exponential average with alpha = 1/8: avg += (m - avg) / 8, as a shift */
    f->avg_q8 += (((int32_t)m << 8) - f->avg_q8) >> 3;
    return (uint16_t)((f->avg_q8 + 128) >> 8);   /* round to the nearest count */
}

int32_t counts_to_millic(uint16_t counts) {
    return (int32_t)counts * 25;
}
