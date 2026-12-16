/* Linux <sys/wait.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_WAIT_H
#define CLANGD_STUB_SYS_WAIT_H

#include <sys/types.h>  /* pid_t */

#ifdef __cplusplus
extern "C" {
#endif

#define WNOHANG    1
#define WUNTRACED  2

#define WIFEXITED(status)   (((status) & 0x7f) == 0)
#define WEXITSTATUS(status) (((status) & 0xff00) >> 8)
#define WIFSIGNALED(status) ((((status) & 0x7f) + 1) >= 2)
#define WTERMSIG(status)    ((status) & 0x7f)

pid_t wait(int* status);
pid_t waitpid(pid_t pid, int* status, int options);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_WAIT_H */
