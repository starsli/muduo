/* 包装 MinGW <fcntl.h>，补充 Linux 特有的打开标志，仅供 clangd 跳转使用。 */
#ifndef CLANGD_STUB_FCNTL_H_WRAPPER
#define CLANGD_STUB_FCNTL_H_WRAPPER

#include_next <fcntl.h>

#ifndef O_NONBLOCK
#define O_NONBLOCK 04000
#endif
#ifndef O_CLOEXEC
#define O_CLOEXEC 02000000
#endif
#ifndef FD_CLOEXEC
#define FD_CLOEXEC 1
#endif
#ifndef F_GETFL
#define F_GETFL 3
#endif
#ifndef F_SETFL
#define F_SETFL 4
#endif
#ifndef F_GETFD
#define F_GETFD 1
#endif
#ifndef F_SETFD
#define F_SETFD 2
#endif

#endif /* CLANGD_STUB_FCNTL_H_WRAPPER */
