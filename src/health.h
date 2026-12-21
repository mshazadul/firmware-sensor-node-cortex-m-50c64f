#ifndef HEALTH_H
#define HEALTH_H
#include <stdint.h>

#define FAULT_SENSOR_STUCK   (1u << 0)
#define FAULT_SAMPLES_LOST   (1u << 1)
#define FAULT_DEADLINE       (1u << 2)
#define FAULT_WATCHDOG       (1u << 3)

#define STUCK_LIMIT     50u    /* 50 repeats in a row = half a second at 100 Hz */
#define WDT_TIMEOUT_MS  150u   /* no feed for this long and the watchdog fires */

typedef struct {
    uint16_t last_raw;
    uint32_t same_count;
    uint32_t faults;                 /* main loop's faults; latched until reset */
    volatile uint32_t isr_faults;    /* faults raised from the interrupt */
    volatile uint32_t since_feed_ms; /* the watchdog's counter */
    uint32_t checkins;               /* one bit per task that ran since the last feed */
} health_t;

void health_init(health_t *h);
void health_sample(health_t *h, uint16_t raw);
void health_checkin(health_t *h, uint32_t task_bit);
int health_feed(health_t *h, uint32_t required);
void health_isr_tick(health_t *h);
void health_raise(health_t *h, uint32_t fault);
uint32_t health_faults(const health_t *h);

#endif
