#include "sensor.h"
#include "hw.h"

static uint32_t s_overruns;

void sensor_init(void) {
    SENSOR->CTRL |= SENSOR_CTRL_EN;
}

int sensor_read(uint16_t *out) {
    uint32_t status = SENSOR->STATUS;          /* read once, then decide */
    if (!(status & SENSOR_STATUS_DRDY)) {
        return 0;
    }
    if (status & SENSOR_STATUS_OVR) {
        s_overruns++;                          /* a sample was overwritten before we read it */
    }
    *out = (uint16_t)(SENSOR->DATA & SENSOR_DATA_MASK);
    SENSOR->STATUS = 0;                        /* clear DRDY and OVR */
    return 1;
}

uint32_t sensor_overruns(void) { return s_overruns; }
