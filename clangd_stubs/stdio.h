/* 包装 MinGW <stdio.h>，补充其缺失的 GNU/POSIX 接口，仅供 clangd 跳转使用。 */
#ifndef CLANGD_STUB_STDIO_H_WRAPPER
#define CLANGD_STUB_STDIO_H_WRAPPER

#include_next <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

void setbuffer(FILE* stream, char* buf, size_t size);
size_t fwrite_unlocked(const void* ptr, size_t size, size_t n, FILE* stream);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_STDIO_H_WRAPPER */
