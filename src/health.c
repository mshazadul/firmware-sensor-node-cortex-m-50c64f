#include "health.h"

void health_init(health_t *h) {
    h->last_raw = 0;
    h->same_count = 0;
    h->faults = 0;
    h->isr_faults = 0;
    h->since_feed_ms = 0;
    h->checkins = 0;
}

/* A real temperature reading always wobbles a little. Fifty identical readings
 * in a row means the sensor stopped updating, even if the value looks plausible. */
void health_sample(health_t *h, uint16_t raw) {
    if (raw == h->last_raw) {
        if (++h->same_count >= STUCK_LIMIT) h->faults |= FAULT_SENSOR_STUCK;
    } else {
        h->same_count = 0;
        h->last_raw = raw;
    }
}

void health_checkin(health_t *h, uint32_t task_bit) {
    h->checkins |= task_bit;
}

/* Main loop side: feed the watchdog only if every required task has run. */
int health_feed(health_t *h, uint32_t required) {
    if ((h->checkins & required) != required) {
        return 0;                    /* a task is stuck: let the watchdog run down */
    }
    h->checkins = 0;
    h->since_feed_ms = 0;
    return 1;
}

/* Interrupt side: the hardware watchdog's countdown, simulated. A real one
 * resets the chip; this one latches a fault so the run can report it. */
void health_isr_tick(health_t *h) {
    if (++h->since_feed_ms > WDT_TIMEOUT_MS) h->isr_faults |= FAULT_WATCHDOG;
}

void health_raise(health_t *h, uint32_t fault) {
    h->faults |= fault;
}

uint32_t health_faults(const health_t *h) {
    return h->faults | h->isr_faults;
}
