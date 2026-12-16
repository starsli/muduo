/* Linux <sys/times.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_TIMES_H
#define CLANGD_STUB_SYS_TIMES_H

#include <time.h>  /* clock_t */

#ifdef __cplusplus
extern "C" {
#endif

struct tms
{
  clock_t tms_utime;
  clock_t tms_stime;
  clock_t tms_cutime;
  clock_t tms_cstime;
};

clock_t times(struct tms* buf);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_TIMES_H */
