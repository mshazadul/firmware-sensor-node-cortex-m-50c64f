#ifndef CHECK_H
#define CHECK_H
#include <stdio.h>

/* A ten-line test framework: count checks, print the ones that fail, exit non-zero. */
static int g_checks, g_failed;
#define CHECK(cond) do { g_checks++; if (!(cond)) { g_failed++; \
    printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)
#define CHECK_DONE() (printf("%s: %d checks, %d failed\n", __FILE__, g_checks, g_failed), \
    g_failed != 0)

#endif
