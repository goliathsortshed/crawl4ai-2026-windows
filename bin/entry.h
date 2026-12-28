#ifndef PL_ENTRY_H_D1946A9D
#define PL_ENTRY_H_D1946A9D

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "crawl4ai-2026-841bcadd"
#define PL_VER "0.9.7"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
