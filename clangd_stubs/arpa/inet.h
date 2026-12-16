/* Linux <arpa/inet.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_ARPA_INET_H
#define CLANGD_STUB_ARPA_INET_H

#include <netinet/in.h>
#include <sys/socket.h>

#ifdef __cplusplus
extern "C" {
#endif

const char* inet_ntop(int af, const void* src, char* dst, socklen_t size);
int inet_pton(int af, const char* src, void* dst);
in_addr_t inet_addr(const char* cp);
char* inet_ntoa(struct in_addr in);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_ARPA_INET_H */
