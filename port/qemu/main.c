/* QEMU port: the same firmware on an emulated STM32F205 (Cortex-M3, netduino2 board).
 * QEMU emulates the CPU, the SysTick timer and the UART. It has no temperature sensor,
 * so sim/plant.c still plays the sensor, now from inside a real interrupt handler. */
#include <stdint.h>
#include "app.h"
#include "plant.h"
#include "port.h"
#include "tick.h"

#define SYST_CSR   (*(volatile uint32_t *)0xE000E010u)
#define SYST_RVR   (*(volatile uint32_t *)0xE000E014u)
#define SYST_CVR   (*(volatile uint32_t *)0xE000E018u)
#define CPU_HZ     120000000u

#define USART1_SR  (*(volatile uint32_t *)0x40011000u)
#define USART1_DR  (*(volatile uint32_t *)0x40011004u)
#define USART1_CR1 (*(volatile uint32_t *)0x4001100Cu)
#define USART_SR_TXE  (1u << 7)
#define USART_CR1_TE  (1u << 3)
#define USART_CR1_UE  (1u << 13)

/* make qemu SCENARIO=spikes|stuck|hog|clean picks the same runs as the host build. */
#if defined(SCENARIO_stuck)
#define MODE PLANT_STUCK
#elif defined(SCENARIO_spikes)
#define MODE PLANT_SPIKES
#else
#define MODE PLANT_CLEAN
#endif
#if defined(SCENARIO_hog)
#define FLASH_MS 200u
#else
#define FLASH_MS 2u
#endif

void port_putc(char c) {
    while (!(USART1_SR & USART_SR_TXE)) {}      /* wait for room in the transmitter */
    USART1_DR = (uint32_t)(unsigned char)c;
}

void port_burn_ms(uint32_t ms) {
    uint32_t start = tick_now();
    while (tick_now() - start < ms) {}          /* SysTick keeps interrupting the spin */
}

void SysTick_Handler(void) {
    tick_isr();
    plant_step(tick_now());
    app_isr_tick();
}

/* Semihosting call SYS_EXIT: asks QEMU to stop, so `make qemu` returns. */
static void semihost_exit(void) {
    register uint32_t op __asm__("r0") = 0x18u;
    register uint32_t reason __asm__("r1") = 0x20026u;   /* ADP_Stopped_ApplicationExit */
    __asm__ volatile("bkpt 0xAB" : : "r"(op), "r"(reason) : "memory");
}

int main(void) {
    USART1_CR1 = USART_CR1_UE | USART_CR1_TE;   /* turn the UART and its transmitter on */
    plant_init(MODE, 1000);
    app_init();
    app_set_flash_cost(FLASH_MS);
    SYST_RVR = CPU_HZ / 1000u - 1u;             /* wrap every 120000 cycles = 1 ms */
    SYST_CVR = 0;
    SYST_CSR = 7u;                              /* enable | interrupt on wrap | CPU clock */
    while (tick_now() <= 3000u) {              /* same last tick as the host run */
        app_poll();
    }
    SYST_CSR = 0;
    app_summary();
    semihost_exit();
    return 0;
}
