#ifndef FILTER_H
#define FILTER_H
#include <stdint.h>

/* Integer-only signal path: a Cortex-M3 has no floating point unit. */
typedef struct {
    uint16_t hist[3];       /* last three raw samples, for the median */
    uint32_t n;             /* samples seen */
    int32_t avg_q8;         /* running average in Q8 fixed point: value * 256 */
} filter_t;

void filter_init(filter_t *f);
/* Feed one raw 12-bit sample; returns the filtered value in counts. */
uint16_t filter_push(filter_t *f, uint16_t raw);
/* 25 millidegrees C per count (0 counts = 0 C). */
int32_t counts_to_millic(uint16_t counts);

#endif
