#ifndef CLANGD_STUB_STRING_H_WRAPPER
#define CLANGD_STUB_STRING_H_WRAPPER

#include_next <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* GNU 版本：muduo/base/Logging.cc 直接使用其返回值。 */
char* strerror_r(int errnum, char* buf, size_t buflen);
void* memmem(const void* haystack, size_t haystacklen,
             const void* needle, size_t needlelen);
char* basename(char* path);

#ifdef __cplusplus
}
#endif

#endif
