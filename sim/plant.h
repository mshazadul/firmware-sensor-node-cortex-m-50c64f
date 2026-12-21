#ifndef PLANT_H
#define PLANT_H
#include <stdint.h>

/* The stand-in for real hardware: a temperature sensor on a motor driver board. */
typedef enum { PLANT_CLEAN, PLANT_SPIKES, PLANT_STUCK } plant_mode_t;

void plant_init(plant_mode_t mode, uint32_t fault_at_ms);
/* Called every millisecond; produces a new sample every 10 ms (100 Hz). */
void plant_step(uint32_t now_ms);

#endif
