#ifndef CLANGD_STUB_ARES_H
#define CLANGD_STUB_ARES_H

#include <sys/time.h>

#ifdef __cplusplus
extern "C" {
#endif

struct hostent;
struct ares_channeldata;
typedef struct ares_channeldata* ares_channel;

#define ARES_SUCCESS 0
#define ARES_SOCKET_BAD (-1)
#define ARES_FLAG_NOCHECKRESP 0x0001
#define ARES_FLAG_STAYOPEN 0x0002
#define ARES_FLAG_IGNTC 0x0004
#define ARES_OPT_FLAGS 0x0001
#define ARES_OPT_TIMEOUT 0x0002
#define ARES_OPT_LOOKUPS 0x0004
#define ARES_OPT_SOCK_STATE_CB 0x0008

struct ares_options
{
  int flags;
  int timeout;
  char* lookups;
  void (*sock_state_cb)(void* data, int socket_fd, int readable, int writable);
  void* sock_state_cb_data;
};

int ares_init_options(ares_channel* channel, struct ares_options* options, int optmask);
void ares_destroy(ares_channel channel);
void ares_set_socket_callback(ares_channel channel,
                              int (*callback)(int socket_fd, int type, void* data),
                              void* data);
void ares_gethostbyname(ares_channel channel, const char* name, int family,
                        void (*callback)(void* data, int status, int timeouts,
                                         struct hostent* hostent),
                        void* data);
struct timeval* ares_timeout(ares_channel channel, struct timeval* maxtv,
                             struct timeval* tv);
void ares_process_fd(ares_channel channel, int read_fd, int write_fd);

#ifdef __cplusplus
}
#endif

#endif
