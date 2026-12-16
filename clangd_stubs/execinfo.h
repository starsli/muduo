/* Linux <execinfo.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_EXECINFO_H
#define CLANGD_STUB_EXECINFO_H

#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

int backtrace(void** buffer, int size);
char** backtrace_symbols(void* const* buffer, int size);
void backtrace_symbols_fd(void* const* buffer, int size, int fd);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_EXECINFO_H */
