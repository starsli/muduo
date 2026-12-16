#ifndef CLANGD_STUB_MALLOC_H_WRAPPER
#define CLANGD_STUB_MALLOC_H_WRAPPER

#include_next <malloc.h>

#ifdef __cplusplus
extern "C" {
#endif

void malloc_stats(void);

#ifdef __cplusplus
}
#endif

#endif
