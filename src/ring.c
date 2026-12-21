#include "ring.h"

/* Stops the compiler moving memory accesses across this line. A multi-core chip
 * would also need a hardware barrier (__DMB() on ARM); one Cortex-M core does not. */
#define COMPILER_BARRIER() __asm__ volatile("" ::: "memory")

void ring_init(ring_t *r) {
    r->head = 0;
    r->tail = 0;
    r->dropped = 0;
}

uint32_t ring_count(const ring_t *r) {
    return r->head - r->tail;                 /* free-running counters: wrap is fine */
}

int ring_push(ring_t *r, uint16_t v) {
    if (ring_count(r) == RING_CAP) {
        r->dropped++;                         /* keep the old samples, drop the new one */
        return 0;
    }
    r->buf[r->head & (RING_CAP - 1u)] = v;    /* write the slot first... */
    COMPILER_BARRIER();
    r->head = r->head + 1u;                   /* ...then publish it */
    return 1;
}

int ring_pop(ring_t *r, uint16_t *out) {
    if (r->head == r->tail) {
        return 0;
    }
    *out = r->buf[r->tail & (RING_CAP - 1u)];
    COMPILER_BARRIER();
    r->tail = r->tail + 1u;                   /* hand the slot back */
    return 1;
}
