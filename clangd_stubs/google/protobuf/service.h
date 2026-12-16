#ifndef CLANGD_STUB_GOOGLE_PROTOBUF_SERVICE_H
#define CLANGD_STUB_GOOGLE_PROTOBUF_SERVICE_H

#include <google/protobuf/descriptor.h>
#include <google/protobuf/message.h>

namespace google
{
namespace protobuf
{

class Closure
{
 public:
  virtual ~Closure() = default;
  virtual void Run() = 0;
};

class RpcController
{
 public:
  virtual ~RpcController() = default;
};

class RpcChannel
{
 public:
  virtual ~RpcChannel() = default;

  virtual void CallMethod(const MethodDescriptor* method,
                          RpcController* controller,
                          const Message* request,
                          Message* response,
                          Closure* done) = 0;
};

class Service
{
 public:
  virtual ~Service() = default;
  virtual const ServiceDescriptor* GetDescriptor() { return NULL; }

  virtual const Message& GetRequestPrototype(const MethodDescriptor*) const
  {
    static const Message message;
    return message;
  }

  virtual const Message& GetResponsePrototype(const MethodDescriptor*) const
  {
    static const Message message;
    return message;
  }

  virtual void CallMethod(const MethodDescriptor*,
                          RpcController*,
                          const Message*,
                          Message*,
                          Closure*) {}
};

}  // namespace protobuf
}  // namespace google

template<typename T, typename... Args>
inline ::google::protobuf::Closure* NewCallback(T*, Args...)
{
  return NULL;
}

#endif
