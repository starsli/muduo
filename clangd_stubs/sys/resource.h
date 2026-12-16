/* Linux <sys/resource.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_RESOURCE_H
#define CLANGD_STUB_SYS_RESOURCE_H

#include <sys/time.h>  /* struct timeval */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct rusage
{
  struct timeval ru_utime;
  struct timeval ru_stime;
  long ru_maxrss;
  long ru_ixrss;
  long ru_idrss;
  long ru_isrss;
  long ru_minflt;
  long ru_majflt;
  long ru_nswap;
  long ru_inblock;
  long ru_oublock;
  long ru_msgsnd;
  long ru_msgrcv;
  long ru_nsignals;
  long ru_nvcsw;
  long ru_nivcsw;
};

#define RUSAGE_SELF     0
#define RUSAGE_CHILDREN (-1)

typedef uint64_t rlim_t;
#define RLIM_INFINITY (~(rlim_t)0)

struct rlimit
{
  rlim_t rlim_cur;
  rlim_t rlim_max;
};

#define RLIMIT_CORE   4
#define RLIMIT_NOFILE 7
#define RLIMIT_AS     9

int getrusage(int who, struct rusage* usage);
int getrlimit(int resource, struct rlimit* rlim);
int setrlimit(int resource, const struct rlimit* rlim);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_RESOURCE_H */
