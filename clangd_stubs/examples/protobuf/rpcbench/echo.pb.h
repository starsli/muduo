#ifndef CLANGD_STUB_EXAMPLES_PROTOBUF_RPCBENCH_ECHO_PB_H
#define CLANGD_STUB_EXAMPLES_PROTOBUF_RPCBENCH_ECHO_PB_H

#include <google/protobuf/service.h>

#include <string>

namespace echo
{

class EchoRequest : public ::google::protobuf::MessageStub<EchoRequest>
{
 public:
  const std::string& payload() const
  {
    static const std::string empty;
    return empty;
  }
  void set_payload(const std::string&) {}
};

class EchoResponse : public ::google::protobuf::MessageStub<EchoResponse>
{
 public:
  const std::string& payload() const
  {
    static const std::string empty;
    return empty;
  }
  void set_payload(const std::string&) {}
};

class EchoService : public ::google::protobuf::Service
{
 public:
  virtual void Echo(::google::protobuf::RpcController*,
                    const EchoRequest*,
                    EchoResponse*,
                    ::google::protobuf::Closure*) = 0;

  class Stub
  {
   public:
    explicit Stub(::google::protobuf::RpcChannel* channel) : channel_(channel) {}

    void Echo(::google::protobuf::RpcController* controller,
              const EchoRequest* request,
              EchoResponse* response,
              ::google::protobuf::Closure* done)
    {
      channel_->CallMethod(NULL, controller, request, response, done);
    }

   private:
    ::google::protobuf::RpcChannel* channel_;
  };
};

}  // namespace echo

#endif
