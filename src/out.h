#ifndef OUT_H
#define OUT_H
#include <stdint.h>

/* Tiny output helpers: no printf on bare metal, so we format digits ourselves. */
void out_str(const char *s);
void out_u32(uint32_t v);
void out_milli(int32_t m);   /* 25125 prints as 25.125 */

#endif
