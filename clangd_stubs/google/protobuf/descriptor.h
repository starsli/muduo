#ifndef CLANGD_STUB_GOOGLE_PROTOBUF_DESCRIPTOR_H
#define CLANGD_STUB_GOOGLE_PROTOBUF_DESCRIPTOR_H

#include <string>

namespace google
{
namespace protobuf
{

class Message;

class Descriptor
{
 public:
  const std::string& name() const
  {
    static const std::string empty;
    return empty;
  }

  const std::string& full_name() const
  {
    static const std::string empty;
    return empty;
  }
};

class ServiceDescriptor;

class MethodDescriptor
{
 public:
  const ServiceDescriptor* service() const { return NULL; }
  const Descriptor* input_type() const { return NULL; }
  const Descriptor* output_type() const { return NULL; }

  const std::string& name() const
  {
    static const std::string empty;
    return empty;
  }
};

class ServiceDescriptor
{
 public:
  const MethodDescriptor* FindMethodByName(const std::string&) const { return NULL; }

  const std::string& full_name() const
  {
    static const std::string empty;
    return empty;
  }
};

class DescriptorPool
{
 public:
  static const DescriptorPool* generated_pool()
  {
    static const DescriptorPool pool;
    return &pool;
  }

  const Descriptor* FindMessageTypeByName(const std::string&) const { return NULL; }
};

class MessageFactory
{
 public:
  static MessageFactory* generated_factory()
  {
    static MessageFactory factory;
    return &factory;
  }

  const Message* GetPrototype(const Descriptor*) { return NULL; }
};

}  // namespace protobuf
}  // namespace google

#endif
