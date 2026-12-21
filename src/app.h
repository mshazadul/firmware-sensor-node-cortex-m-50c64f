#ifndef APP_H
#define APP_H
#include <stdint.h>

void app_init(void);
void app_set_flash_cost(uint32_t ms);  /* how long one flash log write blocks the CPU */
void app_isr_tick(void);               /* call from the timer interrupt, after tick_isr() */
void app_poll(void);                   /* call from the main loop, as often as possible */
uint32_t app_faults(void);
int app_temp_millic(int32_t *out);     /* returns 0 when the reading cannot be trusted */
void app_summary(void);

#endif
