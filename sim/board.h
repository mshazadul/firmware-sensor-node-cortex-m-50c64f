#ifndef BOARD_H
#define BOARD_H
#include <stdint.h>

/* The simulated board: a 1 kHz timer interrupt, the sensor model, stdout as the UART. */
extern int g_board_quiet;
void board_timer_isr(void);
void board_run_until(uint32_t end_ms);

#endif
