#ifndef CLANGD_STUB_CURL_CURL_H
#define CLANGD_STUB_CURL_CURL_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void CURL;
typedef void CURLM;
typedef int CURLcode;
typedef int CURLMcode;

#define CURLE_OK 0
#define CURLM_OK 0
#define CURLM_CALL_MULTI_PERFORM (-1)
#define CURL_SOCKET_TIMEOUT (-1)
#define CURL_GLOBAL_NOTHING 0
#define CURL_GLOBAL_SSL 1
#define CURL_POLL_NONE 0
#define CURL_POLL_IN 1
#define CURL_POLL_REMOVE 2
#define CURL_POLL_OUT 4
#define CURLMSG_DONE 1

#define CURLOPT_WRITEDATA 1
#define CURLOPT_URL 2
#define CURLOPT_PRIVATE 3
#define CURLOPT_WRITEFUNCTION 4
#define CURLOPT_HEADERFUNCTION 5
#define CURLOPT_HEADERDATA 6
#define CURLOPT_USERAGENT 7
#define CURLOPT_NOBODY 8
#define CURLOPT_RANGE 9
#define CURLOPT_FOLLOWLOCATION 10
#define CURLOPT_MAXREDIRS 11

#define CURLINFO_EFFECTIVE_URL 1
#define CURLINFO_REDIRECT_URL 2
#define CURLINFO_RESPONSE_CODE 3
#define CURLINFO_PRIVATE 4

#define CURLMOPT_SOCKETFUNCTION 1
#define CURLMOPT_SOCKETDATA 2
#define CURLMOPT_TIMERFUNCTION 3
#define CURLMOPT_TIMERDATA 4

CURL* curl_easy_init(void);
void curl_easy_cleanup(CURL* curl);
CURLcode curl_easy_setopt(CURL* curl, int option, ...);
CURLcode curl_easy_getinfo(CURL* curl, int info, ...);
CURLcode curl_global_init(long flags);

CURLM* curl_multi_init(void);
CURLMcode curl_multi_cleanup(CURLM* multi);
CURLMcode curl_multi_setopt(CURLM* multi, int option, ...);
CURLMcode curl_multi_add_handle(CURLM* multi, CURL* curl);
CURLMcode curl_multi_remove_handle(CURLM* multi, CURL* curl);
CURLMcode curl_multi_assign(CURLM* multi, int socket_fd, void* socketp);
CURLMcode curl_multi_socket_action(CURLM* multi, int socket_fd, int events,
                                   int* running_handles);

struct CURLMsg
{
  int msg;
  CURL* easy_handle;
  union
  {
    void* whatever;
    CURLcode result;
  } data;
};
typedef struct CURLMsg CURLMsg;

CURLMsg* curl_multi_info_read(CURLM* multi, int* msgs_in_queue);

#ifdef __cplusplus
}
#endif

#endif
