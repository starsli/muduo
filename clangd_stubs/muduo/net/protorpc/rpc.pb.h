#ifndef CLANGD_STUB_MUDUO_NET_PROTORPC_RPC_PB_H
#define CLANGD_STUB_MUDUO_NET_PROTORPC_RPC_PB_H

#include <google/protobuf/message.h>

#include <stdint.h>
#include <string>

namespace muduo
{
namespace net
{

enum MessageType
{
  REQUEST = 1,
  RESPONSE = 2,
  ERROR = 3
};

enum ErrorCode
{
  NO_ERROR = 0,
  WRONG_PROTO = 1,
  NO_SERVICE = 2,
  NO_METHOD = 3,
  INVALID_REQUEST = 4,
  INVALID_RESPONSE = 5,
  TIMEOUT = 6
};

class RpcMessage : public ::google::protobuf::MessageStub<RpcMessage>
{
 public:
  MessageType type() const { return REQUEST; }
  void set_type(MessageType) {}

  uint64_t id() const { return 0; }
  void set_id(uint64_t) {}

  const std::string& service() const { return emptyString(); }
  void set_service(const std::string&) {}

  const std::string& method() const { return emptyString(); }
  void set_method(const std::string&) {}

  const std::string& request() const { return emptyString(); }
  void set_request(const std::string&) {}

  bool has_response() const { return false; }
  const std::string& response() const { return emptyString(); }
  void set_response(const std::string&) {}

  bool has_error() const { return false; }
  ErrorCode error() const { return NO_ERROR; }
  void set_error(ErrorCode) {}

 private:
  static const std::string& emptyString()
  {
    static const std::string empty;
    return empty;
  }
};

}  // namespace net
}  // namespace muduo

#endif
