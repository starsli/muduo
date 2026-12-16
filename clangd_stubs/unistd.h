#ifndef CLANGD_STUB_UNISTD_H_WRAPPER
#define CLANGD_STUB_UNISTD_H_WRAPPER

#include_next <unistd.h>
#include <sys/types.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _SC_CLK_TCK
#define _SC_CLK_TCK 2
#endif
#ifndef _SC_PAGE_SIZE
#define _SC_PAGE_SIZE 30
#endif
#ifndef _SC_PAGESIZE
#define _SC_PAGESIZE _SC_PAGE_SIZE
#endif
#ifndef _SC_NPROCESSORS_ONLN
#define _SC_NPROCESSORS_ONLN 84
#endif

long sysconf(int name);
ssize_t pread(int fd, void* buf, size_t count, off_t offset);
ssize_t pwrite(int fd, const void* buf, size_t count, off_t offset);
uid_t getuid(void);
uid_t geteuid(void);
gid_t getgid(void);
gid_t getegid(void);
int gethostname(char* name, size_t len);
ssize_t readlink(const char* path, char* buf, size_t bufsiz);
pid_t fork(void);
pid_t getppid(void);
int daemon(int nochdir, int noclose);
int pipe(int pipefd[2]);
int pipe2(int pipefd[2], int flags);

#ifdef __cplusplus
}
#endif

#endif
