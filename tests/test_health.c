#include "check.h"
#include "health.h"

int main(void) {
    health_t h;
    health_init(&h);

    /* A wobbling signal never trips the stuck detector. */
    for (uint16_t i = 0; i < 200; i++) health_sample(&h, (uint16_t)(1000 + i % 5));
    CHECK(health_faults(&h) == 0);

    /* The same value 50 times in a row does. */
    for (int i = 0; i < 49; i++) health_sample(&h, 1234);
    CHECK(!(health_faults(&h) & FAULT_SENSOR_STUCK));
    for (int i = 0; i < 2; i++) health_sample(&h, 1234);
    CHECK(health_faults(&h) & FAULT_SENSOR_STUCK);

    /* Watchdog: fed only when every required task checked in. */
    health_init(&h);
    health_checkin(&h, 1u << 0);
    CHECK(!health_feed(&h, (1u << 0) | (1u << 1)));   /* task 1 never ran */
    health_checkin(&h, 1u << 1);
    CHECK(health_feed(&h, (1u << 0) | (1u << 1)));
    CHECK(h.since_feed_ms == 0);

    for (uint32_t i = 0; i < WDT_TIMEOUT_MS; i++) health_isr_tick(&h);
    CHECK(!(health_faults(&h) & FAULT_WATCHDOG));      /* exactly at the limit: fine */
    health_isr_tick(&h);
    CHECK(health_faults(&h) & FAULT_WATCHDOG);         /* one tick past it: fired */
    return CHECK_DONE();
}
