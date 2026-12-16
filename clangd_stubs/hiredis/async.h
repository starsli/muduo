#ifndef CLANGD_STUB_HIREDIS_ASYNC_H
#define CLANGD_STUB_HIREDIS_ASYNC_H

#include "hiredis/hiredis.h"
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct redisAsyncContext redisAsyncContext;
typedef void redisConnectCallback(const redisAsyncContext*, int status);
typedef void redisDisconnectCallback(const redisAsyncContext*, int status);
typedef void redisCallbackFn(redisAsyncContext*, void* reply, void* privdata);

struct redisAsyncContext
{
  redisContext c;
  char errstr[128];
  struct
  {
    void* data;
    void (*addRead)(void* privdata);
    void (*delRead)(void* privdata);
    void (*addWrite)(void* privdata);
    void (*delWrite)(void* privdata);
    void (*cleanup)(void* privdata);
  } ev;
  redisConnectCallback* onConnect;
  redisDisconnectCallback* onDisconnect;
};

redisAsyncContext* redisAsyncConnect(const char* ip, int port);
void redisAsyncFree(redisAsyncContext* context);
int redisAsyncDisconnect(redisAsyncContext* context);
int redisAsyncSetConnectCallback(redisAsyncContext* context, redisConnectCallback* fn);
int redisAsyncSetDisconnectCallback(redisAsyncContext* context, redisDisconnectCallback* fn);
void redisAsyncHandleRead(redisAsyncContext* context);
void redisAsyncHandleWrite(redisAsyncContext* context);
int redisvAsyncCommand(redisAsyncContext* context, redisCallbackFn* fn,
                       void* privdata, const char* format, va_list ap);
int redisAsyncCommand(redisAsyncContext* context, redisCallbackFn* fn,
                      void* privdata, const char* format, ...);

#ifdef __cplusplus
}
#endif

#endif
