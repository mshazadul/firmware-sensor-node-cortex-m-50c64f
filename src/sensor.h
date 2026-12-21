#ifndef SENSOR_H
#define SENSOR_H
#include <stdint.h>

void sensor_init(void);
/* Returns 1 and writes *out when a new sample was ready, 0 when not. */
int sensor_read(uint16_t *out);
uint32_t sensor_overruns(void);

#endif
