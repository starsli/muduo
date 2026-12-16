/* 包装 MinGW <sys/types.h>，补充 muduo 需要的 POSIX 类型，仅供 clangd 跳转使用。 */
#ifndef CLANGD_STUB_SYS_TYPES_H_WRAPPER
#define CLANGD_STUB_SYS_TYPES_H_WRAPPER

/* 阻止 MinGW 将 pid_t 定义为 64 位 _pid_t；muduo 按 Linux 语义要求 pid_t 为 int。 */
#ifndef _PID_T_
#define _PID_T_
#define CLANGD_STUB_DEFINE_PID_T
#endif

#include_next <sys/types.h>

#ifdef CLANGD_STUB_DEFINE_PID_T
typedef int pid_t;
#endif

/* MinGW 完全没有 uid_t/gid_t，补上（Linux 语义） */
#ifndef CLANGD_STUB_UID_GID_T
#define CLANGD_STUB_UID_GID_T
typedef int uid_t;
typedef int gid_t;
#endif

/* NO_OLDNAMES 下 MinGW 会屏蔽这些旧式名字，这里按 Linux 类型补回。 */
#ifdef NO_OLDNAMES
#ifndef CLANGD_STUB_POSIX_OLDNAME_TYPES
#define CLANGD_STUB_POSIX_OLDNAME_TYPES
typedef unsigned short mode_t;
typedef unsigned int dev_t;
typedef unsigned short ino_t;
#endif
#endif

#endif /* CLANGD_STUB_SYS_TYPES_H_WRAPPER */
