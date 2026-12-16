/* Linux <sys/syscall.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_SYSCALL_H
#define CLANGD_STUB_SYS_SYSCALL_H

#ifdef __cplusplus
extern "C" {
#endif

/* x86_64 系统调用号 */
#define __NR_gettid 186
#define SYS_gettid  __NR_gettid

long syscall(long number, ...);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_SYSCALL_H */
