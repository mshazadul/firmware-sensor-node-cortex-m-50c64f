#ifndef SCHED_H
#define SCHED_H
#include <stdint.h>

/* A cooperative scheduler: each task runs to completion, then hands the CPU back.
 * No task is ever interrupted by another task (interrupts still run). */
typedef struct {
    const char *name;
    void (*fn)(void);
    uint32_t period_ms;
    uint32_t budget_ms;     /* the longest this task is allowed to run */
    uint32_t next_due;
    uint32_t runs;
    uint32_t overruns;      /* runs that took longer than budget_ms */
    uint32_t skipped;       /* periods missed entirely because the CPU was busy */
    uint32_t worst_ms;      /* longest run seen */
} task_t;

void sched_init(task_t *tasks, uint32_t count, uint32_t now);
/* Runs every task that is due, in table order. Returns how many ran. */
uint32_t sched_run(uint32_t now);
uint32_t sched_total_overruns(void);
uint32_t sched_total_skipped(void);

#endif
