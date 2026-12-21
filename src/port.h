#ifndef PORT_H
#define PORT_H
#include <stdint.h>

/* The only things the app asks of the board. The host port and the QEMU port
 * each implement them; nothing under src/ knows which one it is running on. */
void port_putc(char c);
void port_burn_ms(uint32_t ms);   /* stay busy for ms ticks; interrupts keep firing */

#endif
