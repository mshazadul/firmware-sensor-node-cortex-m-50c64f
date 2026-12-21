#include "plant.h"
#include "hw.h"

sensor_regs_t g_sensor_block;

static plant_mode_t s_mode;
static uint32_t s_fault_at;
static uint16_t s_last;

void plant_init(plant_mode_t mode, uint32_t fault_at_ms) {
    s_mode = mode;
    s_fault_at = fault_at_ms;
    s_last = 0;
    g_sensor_block.STATUS = 0;
    g_sensor_block.DATA = 0;
    g_sensor_block.CTRL = 0;
}

void plant_step(uint32_t now_ms) {
    if (!(g_sensor_block.CTRL & SENSOR_CTRL_EN) || now_ms % 10u != 0) {
        return;
    }
    /* 12-bit ADC counts, 25 millidegrees C per count: 1000 counts = 25.000 C.
     * The board warms by one count every 40 ms, up to 40 C, with a small ripple. */
    uint32_t n = now_ms / 10u;
    uint32_t warm = now_ms / 40u;
    if (warm > 600u) warm = 600u;
    uint16_t v = (uint16_t)(1000u + warm + n % 5u - 2u);
    int faulty = now_ms >= s_fault_at;
    if (s_mode == PLANT_SPIKES && faulty && n % 7u == 0) {
        v = 4095;                                  /* a glitch: full-scale reading */
    } else if (s_mode == PLANT_STUCK && faulty) {
        v = s_last;                                /* the sensor stops updating */
    }
    s_last = v;
    if (g_sensor_block.STATUS & SENSOR_STATUS_DRDY) {
        g_sensor_block.STATUS |= SENSOR_STATUS_OVR;  /* the last sample was never read */
    }
    g_sensor_block.DATA = v;
    g_sensor_block.STATUS |= SENSOR_STATUS_DRDY;
}
