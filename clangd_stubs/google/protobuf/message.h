#ifndef CLANGD_STUB_GOOGLE_PROTOBUF_MESSAGE_H
#define CLANGD_STUB_GOOGLE_PROTOBUF_MESSAGE_H

#include <google/protobuf/descriptor.h>

#include <stddef.h>
#include <stdint.h>
#include <string>

#define GOOGLE_PROTOBUF_VERSION 3009002
#define GOOGLE_PROTOBUF_VERIFY_VERSION ((void)0)

namespace google
{
namespace protobuf
{

class MessageLite
{
 public:
  virtual ~MessageLite() = default;

  virtual MessageLite* New() const { return new MessageLite; }
  virtual bool ParseFromArray(const void*, int) { return true; }
  virtual bool ParseFromString(const std::string&) { return true; }
  virtual bool SerializeToString(std::string*) const { return true; }
  virtual bool IsInitialized() const { return true; }

  std::string SerializeAsString() const { return std::string(); }
  std::string InitializationErrorString() const { return std::string(); }
  std::string GetTypeName() const { return std::string(); }
  int ByteSize() const { return 0; }
  size_t ByteSizeLong() const { return 0; }
  uint8_t* SerializeWithCachedSizesToArray(uint8_t* target) const { return target; }
};

class Message : public MessageLite
{
 public:
  Message* New() const override { return new Message; }
  virtual const Descriptor* GetDescriptor() const { return NULL; }
  std::string DebugString() const { return std::string(); }
  void PrintDebugString() const {}
};

template<typename Derived>
class MessageStub : public Message
{
 public:
  Message* New() const override
  {
    return new Derived(*static_cast<const Derived*>(this));
  }

  static const Derived& default_instance()
  {
    static const Derived instance;
    return instance;
  }

  static const Descriptor* descriptor()
  {
    static const Descriptor desc;
    return &desc;
  }

  const Descriptor* GetDescriptor() const override { return Derived::descriptor(); }
};

class LogMessageStub
{
 public:
  template<typename T>
  LogMessageStub& operator<<(const T&) { return *this; }
};

inline void ShutdownProtobufLibrary() {}

}  // namespace protobuf
}  // namespace google

#define GOOGLE_DCHECK(condition) ::google::protobuf::LogMessageStub()
#define GOOGLE_CHECK_EQ(expected, actual) ::google::protobuf::LogMessageStub()
#define GOOGLE_LOG(severity) ::google::protobuf::LogMessageStub()

#endif
