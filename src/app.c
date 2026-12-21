#include "app.h"
#include "filter.h"
#include "health.h"
#include "out.h"
#include "port.h"
#include "ring.h"
#include "sched.h"
#include "sensor.h"
#include "tick.h"

#define TASK_PROCESS (1u << 0)

static ring_t s_samples;
static filter_t s_filter;
static health_t s_health;
static uint16_t s_filtered, s_last_raw;
static uint32_t s_flash_cost_ms;

static void task_process(void) {
    uint16_t raw;
    while (ring_pop(&s_samples, &raw)) {
        s_last_raw = raw;
        health_sample(&s_health, raw);
        s_filtered = filter_push(&s_filter, raw);
    }
    health_checkin(&s_health, TASK_PROCESS);
}

static void task_watchdog(void) {
    health_feed(&s_health, TASK_PROCESS);
}

static void out_faults(uint32_t f) {
    static const char *const names[] = { "STUCK", "LOST", "DEADLINE", "WATCHDOG" };
    const char *sep = "";
    if (!f) out_str("none");
    for (uint32_t i = 0; i < 4; i++) {        /* bit i of f is names[i], see health.h */
        if (f & (1u << i)) { out_str(sep); out_str(names[i]); sep = ","; }
    }
}

static void task_report(void) {
    int32_t t;
    out_str("t="); out_u32(tick_now());
    if (app_temp_millic(&t)) { out_str(" temp="); out_milli(t); out_str("C"); }
    else out_str(" temp=INVALID");
    out_str(" raw="); out_u32(s_last_raw);
    out_str(" faults="); out_faults(app_faults());
    out_str("\n");
}

/* Saves a log page to flash. A flash write stalls the CPU, so it gets a budget too. */
static void task_flash_log(void) {
    port_burn_ms(s_flash_cost_ms);
}

static task_t s_tasks[] = {
    { .name = "process",  .fn = task_process,   .period_ms = 20,   .budget_ms = 2 },
    { .name = "watchdog", .fn = task_watchdog,  .period_ms = 50,   .budget_ms = 1 },
    { .name = "report",   .fn = task_report,    .period_ms = 500,  .budget_ms = 3 },
    { .name = "flash",    .fn = task_flash_log, .period_ms = 1000, .budget_ms = 5 },
};
#define TASK_COUNT (sizeof s_tasks / sizeof s_tasks[0])

void app_init(void) {
    ring_init(&s_samples);
    filter_init(&s_filter);
    health_init(&s_health);
    s_filtered = s_last_raw = 0;
    s_flash_cost_ms = 2;
    sensor_init();
    sched_init(s_tasks, TASK_COUNT, tick_now());
}

void app_set_flash_cost(uint32_t ms) { s_flash_cost_ms = ms; }

/* Interrupt context: keep it short. Count the watchdog down, move one sample. */
void app_isr_tick(void) {
    uint16_t raw;
    health_isr_tick(&s_health);
    if (sensor_read(&raw)) {
        ring_push(&s_samples, raw);
    }
}

void app_poll(void) {
    sched_run(tick_now());
}

uint32_t app_faults(void) {
    if (s_samples.dropped) health_raise(&s_health, FAULT_SAMPLES_LOST);
    if (sched_total_overruns()) health_raise(&s_health, FAULT_DEADLINE);
    return health_faults(&s_health);
}

int app_temp_millic(int32_t *out) {
    if (app_faults() & FAULT_SENSOR_STUCK) return 0;   /* never publish a dead sensor */
    *out = counts_to_millic(s_filtered);
    return 1;
}

void app_summary(void) {
    for (uint32_t i = 0; i < TASK_COUNT; i++) {
        const task_t *t = &s_tasks[i];
        out_str("task "); out_str(t->name);
        out_str(" runs="); out_u32(t->runs);
        out_str(" worst="); out_u32(t->worst_ms);
        out_str("ms overruns="); out_u32(t->overruns);
        out_str(" skipped="); out_u32(t->skipped);
        out_str("\n");
    }
    out_str("dropped="); out_u32(s_samples.dropped);
    out_str(" sensor_overruns="); out_u32(sensor_overruns());
    out_str("\n");
}
