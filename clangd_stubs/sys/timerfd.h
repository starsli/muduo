/* Linux <sys/timerfd.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_TIMERFD_H
#define CLANGD_STUB_SYS_TIMERFD_H

#include <sys/types.h>  /* struct timespec 与 struct itimerspec（MinGW 已提供） */
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/* MinGW 没有 CLOCK_MONOTONIC，按需补上 */
#ifndef CLOCK_REALTIME
#define CLOCK_REALTIME 0
#endif
#ifndef CLOCK_MONOTONIC
#define CLOCK_MONOTONIC 1
#endif

/* struct itimerspec 已由 MinGW <sys/types.h> 提供，不再重复定义 */

#define TFD_NONBLOCK 04000
#define TFD_CLOEXEC  02000000
#define TFD_TIMER_ABSTIME 1

int timerfd_create(int clockid, int flags);
int timerfd_settime(int fd, int flags, const struct itimerspec* new_value,
                    struct itimerspec* old_value);
int timerfd_gettime(int fd, struct itimerspec* curr_value);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_TIMERFD_H */
