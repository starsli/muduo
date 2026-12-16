#ifndef CLANGD_STUB_HIREDIS_HIREDIS_H
#define CLANGD_STUB_HIREDIS_HIREDIS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define REDIS_OK 0
#define REDIS_ERR (-1)
#define REDIS_CONNECTED 0x0002
#define REDIS_REPLY_STRING 1
#define REDIS_REPLY_ARRAY 2
#define REDIS_REPLY_INTEGER 3
#define REDIS_REPLY_NIL 4
#define REDIS_REPLY_STATUS 5
#define REDIS_REPLY_ERROR 6

typedef struct redisContext
{
  int fd;
  int flags;
} redisContext;

typedef struct redisReply
{
  int type;
  long long integer;
  size_t len;
  char* str;
  size_t elements;
  struct redisReply** element;
} redisReply;

void freeReplyObject(void* reply);

#ifdef __cplusplus
}
#endif

#endif
