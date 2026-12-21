#ifndef TICK_H
#define TICK_H
#include <stdint.h>

/* One tick = 1 ms. The timer interrupt calls tick_isr(); everything else reads tick_now(). */
void tick_isr(void);
uint32_t tick_now(void);

/* True once `now` has reached `deadline`, even across the 32-bit wrap. */
static inline int tick_reached(uint32_t now, uint32_t deadline) {
    return (int32_t)(now - deadline) >= 0;
}

#endif
