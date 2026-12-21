#include "check.h"
#include "sched.h"
#include "tick.h"

static uint32_t s_burn;
static void fast(void) {}
static void slow(void) { for (uint32_t i = 0; i < s_burn; i++) tick_isr(); }

static void run_for(uint32_t ms) {
    uint32_t end = tick_now() + ms;
    while (tick_now() < end) {
        tick_isr();
        sched_run(tick_now());
    }
}

int main(void) {
    /* Two periodic tasks: each runs once per period, no more, no less. */
    task_t a[] = {
        { .name = "ten", .fn = fast, .period_ms = 10, .budget_ms = 1 },
        { .name = "quarter", .fn = fast, .period_ms = 25, .budget_ms = 1 },
    };
    sched_init(a, 2, tick_now());
    run_for(100);
    CHECK(a[0].runs == 10);
    CHECK(a[1].runs == 4);
    CHECK(a[0].overruns == 0);

    /* A task that runs 35 ms against a 5 ms budget is an overrun... */
    task_t b[] = {
        { .name = "fast", .fn = fast, .period_ms = 10, .budget_ms = 1 },
        { .name = "hog", .fn = slow, .period_ms = 100, .budget_ms = 5 },
    };
    s_burn = 35;
    sched_init(b, 2, tick_now());
    run_for(140);
    CHECK(b[1].runs == 1);
    CHECK(b[1].overruns == 1);
    CHECK(b[1].worst_ms == 35);
    /* ...and the fast task, stuck behind it, skips two periods instead of bursting. */
    CHECK(b[0].skipped == 2);
    CHECK(b[0].runs == 12);
    CHECK(sched_total_overruns() == 1);
    return CHECK_DONE();
}
