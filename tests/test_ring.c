#include "check.h"
#include "ring.h"

int main(void) {
    ring_t r;
    uint16_t v = 0;
    ring_init(&r);
    CHECK(!ring_pop(&r, &v));                  /* empty */

    for (uint16_t i = 0; i < RING_CAP; i++) CHECK(ring_push(&r, i));
    CHECK(ring_count(&r) == RING_CAP);
    CHECK(!ring_push(&r, 99));                 /* full: refused, not overwritten */
    CHECK(r.dropped == 1);
    CHECK(ring_pop(&r, &v) && v == 0);         /* oldest first */

    /* Counters about to wrap past 0xFFFFFFFF still give the right count and order. */
    ring_init(&r);
    r.head = r.tail = 0xFFFFFFFEu;
    for (uint16_t i = 1; i <= 4; i++) CHECK(ring_push(&r, (uint16_t)(i * 10)));
    CHECK(r.head == 2u);
    CHECK(ring_count(&r) == 4);
    for (uint16_t i = 1; i <= 4; i++) CHECK(ring_pop(&r, &v) && v == i * 10);
    CHECK(ring_count(&r) == 0);
    return CHECK_DONE();
}
