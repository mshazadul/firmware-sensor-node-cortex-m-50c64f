#ifndef HW_H
#define HW_H
#include <stdint.h>

/* The sensor's register block, laid out the way its datasheet would list it.
 * volatile: the hardware changes these behind the compiler's back. */
typedef struct {
    volatile uint32_t STATUS;   /* 0x00: bit 0 DRDY (data ready), bit 1 OVR (overrun) */
    volatile uint32_t DATA;     /* 0x04: bits 11..0 hold the 12-bit sample */
    volatile uint32_t CTRL;     /* 0x08: bit 0 EN (enable) */
} sensor_regs_t;

#define SENSOR_STATUS_DRDY  (1u << 0)
#define SENSOR_STATUS_OVR   (1u << 1)
#define SENSOR_DATA_MASK    0x0FFFu
#define SENSOR_CTRL_EN      (1u << 0)

/* On a real board this is a fixed address, e.g. ((sensor_regs_t *)0x40012000).
 * Here the block lives in RAM and the plant model in sim/ plays the hardware. */
extern sensor_regs_t g_sensor_block;
#define SENSOR (&g_sensor_block)

#endif
