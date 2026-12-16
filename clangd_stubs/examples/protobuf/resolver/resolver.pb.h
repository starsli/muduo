#ifndef CLANGD_STUB_EXAMPLES_PROTOBUF_RESOLVER_RESOLVER_PB_H
#define CLANGD_STUB_EXAMPLES_PROTOBUF_RESOLVER_RESOLVER_PB_H

#include <google/protobuf/service.h>

#include <stdint.h>
#include <string>

namespace resolver
{

class ResolveRequest : public ::google::protobuf::MessageStub<ResolveRequest>
{
 public:
  const std::string& address() const
  {
    static const std::string empty;
    return empty;
  }
  void set_address(const std::string&) {}
};

class ResolveResponse : public ::google::protobuf::MessageStub<ResolveResponse>
{
 public:
  bool resolved() const { return false; }
  void set_resolved(bool) {}
  int ip_size() const { return 0; }
  uint32_t ip(int) const { return 0; }
  void add_ip(uint32_t) {}
  int port_size() const { return 0; }
  int32_t port(int) const { return 0; }
  void add_port(int32_t) {}
};

class ResolverService : public ::google::protobuf::Service
{
 public:
  virtual void Resolve(::google::protobuf::RpcController*,
                       const ResolveRequest*,
                       ResolveResponse*,
                       ::google::protobuf::Closure*) = 0;

  class Stub
  {
   public:
    explicit Stub(::google::protobuf::RpcChannel* channel) : channel_(channel) {}

    void Resolve(::google::protobuf::RpcController* controller,
                 const ResolveRequest* request,
                 ResolveResponse* response,
                 ::google::protobuf::Closure* done)
    {
      channel_->CallMethod(NULL, controller, request, response, done);
    }

   private:
    ::google::protobuf::RpcChannel* channel_;
  };
};

}  // namespace resolver

#endif
