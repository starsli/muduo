#ifndef CLANGD_STUB_ASSERT_H_WRAPPER
#define CLANGD_STUB_ASSERT_H_WRAPPER

#include_next <assert.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void __assert_perror_fail(int errnum, const char* file, unsigned int line,
                          const char* function) __attribute__((noreturn));

#ifdef __cplusplus
}
#endif

#endif
