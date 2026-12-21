#include "tick.h"

/* volatile: an interrupt changes it, so the compiler must re-read it every time. */
static volatile uint32_t g_ticks;

void tick_isr(void) { g_ticks++; }

uint32_t tick_now(void) { return g_ticks; }
