#ifndef RING_H
#define RING_H
#include <stdint.h>

/* Single-producer, single-consumer queue: the interrupt pushes, the main loop pops.
 * Capacity must be a power of two so the index wrap is a mask, not a divide. */
#define RING_CAP 16u

typedef struct {
    uint16_t buf[RING_CAP];
    volatile uint32_t head;      /* written only by the producer */
    volatile uint32_t tail;      /* written only by the consumer */
    volatile uint32_t dropped;   /* pushes refused because the ring was full */
} ring_t;

void ring_init(ring_t *r);
int ring_push(ring_t *r, uint16_t v);    /* producer side: returns 0 when full */
int ring_pop(ring_t *r, uint16_t *out);  /* consumer side: returns 0 when empty */
uint32_t ring_count(const ring_t *r);

#endif
