/* What runs before main() on a Cortex-M: the vector table and the reset handler. */
#include <stddef.h>
#include <stdint.h>

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;
int main(void);
void SysTick_Handler(void);

void Reset_Handler(void) {
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;         /* copy initial values from flash */
    for (dst = &_sbss; dst < &_ebss;) *dst++ = 0;  /* C promises zeroed globals */
    main();
    for (;;) {}
}

static void Default_Handler(void) {
    for (;;) {}                                    /* park here so a debugger can see it */
}

/* The CPU reads entry 0 as the stack pointer and entry 1 as the reset address. */
__attribute__((section(".isr_vector"), used))
void (*const g_vectors[16])(void) = {
    (void (*)(void))&_estack,   /* 0  initial stack pointer */
    Reset_Handler,              /* 1  reset */
    Default_Handler,            /* 2  NMI */
    Default_Handler,            /* 3  HardFault */
    Default_Handler,            /* 4  MemManage */
    Default_Handler,            /* 5  BusFault */
    Default_Handler,            /* 6  UsageFault */
    0, 0, 0, 0,                 /* 7-10 reserved */
    Default_Handler,            /* 11 SVCall */
    Default_Handler,            /* 12 DebugMonitor */
    0,                          /* 13 reserved */
    Default_Handler,            /* 14 PendSV */
    SysTick_Handler,            /* 15 SysTick: our 1 ms tick */
};

/* -nostdlib means no C library; the compiler may still call these two. */
void *memset(void *d, int c, size_t n) {
    unsigned char *p = d;
    while (n--) *p++ = (unsigned char)c;
    return d;
}

void *memcpy(void *d, const void *s, size_t n) {
    unsigned char *p = d;
    const unsigned char *q = s;
    while (n--) *p++ = *q++;
    return d;
}
