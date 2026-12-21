#include "check.h"
#include "tick.h"

int main(void) {
    CHECK(tick_reached(100, 100));
    CHECK(!tick_reached(99, 100));
    /* 0xFFFFFFF0 + 32 wraps to 0x10. A plain `now >= deadline` gets this wrong. */
    uint32_t deadline = 0xFFFFFFF0u + 32u;
    CHECK(deadline == 0x10u);
    CHECK(!tick_reached(0xFFFFFFF8u, deadline));
    CHECK(tick_reached(0x10u, deadline));
    CHECK(tick_reached(0x20u, deadline));
    for (int i = 0; i < 5; i++) tick_isr();
    CHECK(tick_now() == 5);
    return CHECK_DONE();
}
