/* Linux <sys/uio.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_UIO_H
#define CLANGD_STUB_SYS_UIO_H

#include <sys/types.h>
#include <stddef.h>  /* size_t, ssize_t */

#ifdef __cplusplus
extern "C" {
#endif

struct iovec
{
  void* iov_base;
  size_t iov_len;
};

ssize_t readv(int fd, const struct iovec* iov, int iovcnt);
ssize_t writev(int fd, const struct iovec* iov, int iovcnt);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_UIO_H */
