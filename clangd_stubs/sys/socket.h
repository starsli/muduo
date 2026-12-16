/* Linux <sys/socket.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_SOCKET_H
#define CLANGD_STUB_SYS_SOCKET_H

#include <sys/types.h>
#include <stddef.h>   /* size_t, ssize_t (MinGW stddef.h) */
#include <stdint.h>
/* glibc 的 sys/socket.h 会引入 struct iovec（msghdr 需要），此处模拟，
 * 否则 SocketsOps.h 中的 struct iovec 会被错误地前向声明到 sockets 命名空间。 */
#include <sys/uio.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef CLANGD_STUB_SA_FAMILY_T
#define CLANGD_STUB_SA_FAMILY_T
typedef unsigned short sa_family_t;
#endif

#ifndef CLANGD_STUB_SOCKLEN_T
#define CLANGD_STUB_SOCKLEN_T
typedef unsigned int socklen_t;
#endif

struct sockaddr
{
  sa_family_t sa_family;
  char sa_data[14];
};

struct sockaddr_storage
{
  sa_family_t ss_family;
  char __ss_padding[126];
};

/* address families */
#define AF_UNSPEC   0
#define AF_UNIX     1
#define AF_LOCAL    1
#define AF_INET     2
#define AF_INET6    10
#define PF_UNSPEC   AF_UNSPEC
#define PF_UNIX     AF_UNIX
#define PF_LOCAL    AF_LOCAL
#define PF_INET     AF_INET
#define PF_INET6    AF_INET6

/* socket types */
#define SOCK_STREAM    1
#define SOCK_DGRAM     2
#define SOCK_RAW       3
#define SOCK_SEQPACKET 5
#define SOCK_NONBLOCK  04000
#define SOCK_CLOEXEC   02000000

/* socket options */
#define SOL_SOCKET   1
#ifndef SOL_TCP
#define SOL_TCP      6
#endif
#define SO_REUSEADDR 2
#define SO_ERROR     4
#define SO_BROADCAST 6
#define SO_SNDBUF    7
#define SO_RCVBUF    8
#define SO_KEEPALIVE 9
#define SO_OOBINLINE 10
#define SO_LINGER    13
#define SO_REUSEPORT 15
#define SO_RCVTIMEO  20
#define SO_SNDTIMEO  21

#define SOMAXCONN 128

/* shutdown how */
#define SHUT_RD   0
#define SHUT_WR   1
#define SHUT_RDWR 2

/* message flags */
#define MSG_OOB      0x01
#define MSG_PEEK     0x02
#define MSG_DONTWAIT 0x40
#define MSG_NOSIGNAL 0x4000

struct linger
{
  int l_onoff;
  int l_linger;
};

int socket(int domain, int type, int protocol);
int socketpair(int domain, int type, int protocol, int sv[2]);
int bind(int sockfd, const struct sockaddr* addr, socklen_t addrlen);
int listen(int sockfd, int backlog);
int accept(int sockfd, struct sockaddr* addr, socklen_t* addrlen);
int accept4(int sockfd, struct sockaddr* addr, socklen_t* addrlen, int flags);
int connect(int sockfd, const struct sockaddr* addr, socklen_t addrlen);
int shutdown(int sockfd, int how);

int getsockopt(int sockfd, int level, int optname, void* optval, socklen_t* optlen);
int setsockopt(int sockfd, int level, int optname, const void* optval, socklen_t optlen);
int getsockname(int sockfd, struct sockaddr* addr, socklen_t* addrlen);
int getpeername(int sockfd, struct sockaddr* addr, socklen_t* addrlen);

ssize_t send(int sockfd, const void* buf, size_t len, int flags);
ssize_t recv(int sockfd, void* buf, size_t len, int flags);
ssize_t sendto(int sockfd, const void* buf, size_t len, int flags,
               const struct sockaddr* dest_addr, socklen_t addrlen);
ssize_t recvfrom(int sockfd, void* buf, size_t len, int flags,
                 struct sockaddr* src_addr, socklen_t* addrlen);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_SOCKET_H */
