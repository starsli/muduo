/* Linux <sys/prctl.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_PRCTL_H
#define CLANGD_STUB_SYS_PRCTL_H

#ifdef __cplusplus
extern "C" {
#endif

#define PR_SET_NAME 15
#define PR_GET_NAME 16

int prctl(int option, ...);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_PRCTL_H */
