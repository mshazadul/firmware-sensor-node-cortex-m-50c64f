#include "sched.h"
#include "tick.h"

static task_t *s_tasks;
static uint32_t s_count;

void sched_init(task_t *tasks, uint32_t count, uint32_t now) {
    s_tasks = tasks;
    s_count = count;
    for (uint32_t i = 0; i < count; i++) {
        tasks[i].next_due = now + tasks[i].period_ms;
        tasks[i].runs = tasks[i].overruns = tasks[i].skipped = tasks[i].worst_ms = 0;
    }
}

uint32_t sched_run(uint32_t now) {
    uint32_t ran = 0;
    for (uint32_t i = 0; i < s_count; i++) {
        task_t *t = &s_tasks[i];
        if (!tick_reached(now, t->next_due)) {
            continue;
        }
        t->next_due += t->period_ms;          /* fixed rate: a late start does not drift */
        if (tick_reached(now, t->next_due)) {
            /* more than a whole period late: skip the missed runs instead of bursting */
            uint32_t behind = (now - t->next_due) / t->period_ms + 1u;
            t->skipped += behind;
            t->next_due += behind * t->period_ms;
        }
        uint32_t start = tick_now();
        t->fn();
        uint32_t took = tick_now() - start;
        if (took > t->worst_ms) t->worst_ms = took;
        if (took > t->budget_ms) t->overruns++;
        t->runs++;
        ran++;
        now = tick_now();                     /* time moved while the task ran */
    }
    return ran;
}

uint32_t sched_total_overruns(void) {
    uint32_t sum = 0;
    for (uint32_t i = 0; i < s_count; i++) sum += s_tasks[i].overruns;
    return sum;
}

uint32_t sched_total_skipped(void) {
    uint32_t sum = 0;
    for (uint32_t i = 0; i < s_count; i++) sum += s_tasks[i].skipped;
    return sum;
}
