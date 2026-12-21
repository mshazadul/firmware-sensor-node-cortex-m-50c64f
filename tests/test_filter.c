#include "check.h"
#include "filter.h"

int main(void) {
    filter_t f;
    filter_init(&f);
    CHECK(filter_push(&f, 1000) == 1000);      /* first samples pass straight through */
    CHECK(filter_push(&f, 1000) == 1000);
    for (int i = 0; i < 40; i++) filter_push(&f, 1000);
    CHECK(filter_push(&f, 1000) == 1000);      /* steady input, steady output */

    /* One full-scale glitch between good samples: the median throws it away. */
    CHECK(filter_push(&f, 4095) == 1000);
    CHECK(filter_push(&f, 1000) == 1000);

    /* A real step from 1000 to 1200 comes through, but smoothed over several samples. */
    uint16_t out = 0;
    out = filter_push(&f, 1200);
    out = filter_push(&f, 1200);
    CHECK(out > 1000 && out < 1200);
    for (int i = 0; i < 60; i++) out = filter_push(&f, 1200);
    CHECK(out == 1200);

    CHECK(counts_to_millic(1000) == 25000);
    CHECK(counts_to_millic(4095) == 102375);
    return CHECK_DONE();
}
