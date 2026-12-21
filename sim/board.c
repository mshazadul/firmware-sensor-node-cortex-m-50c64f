#include <stdio.h>
#include "app.h"
#include "board.h"
#include "plant.h"
#include "port.h"
#include "tick.h"

int g_board_quiet;

void port_putc(char c) {
    if (!g_board_quiet) putchar(c);
}

/* Everything the timer interrupt does on the board, in order. */
void board_timer_isr(void) {
    tick_isr();
    plant_step(tick_now());
    app_isr_tick();
}

/* A task that is busy for ms milliseconds: the interrupt keeps firing meanwhile. */
void port_burn_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms; i++) board_timer_isr();
}

/* The main loop: one pass per simulated millisecond. */
void board_run_until(uint32_t end_ms) {
    while (tick_now() < end_ms) {
        board_timer_isr();
        app_poll();
    }
}
