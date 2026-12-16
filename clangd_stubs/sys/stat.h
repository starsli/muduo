#ifndef CLANGD_STUB_SYS_STAT_H_WRAPPER
#define CLANGD_STUB_SYS_STAT_H_WRAPPER

#include_next <sys/stat.h>

#ifdef __cplusplus
extern "C" {
#endif

int lstat(const char* path, struct stat* buf);

#ifdef __cplusplus
}
#endif

#ifndef S_ISLNK
#define S_ISLNK(mode) 0
#endif

#endif
