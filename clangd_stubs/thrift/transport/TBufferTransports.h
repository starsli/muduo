#ifndef CLANGD_STUB_THRIFT_TBUFFER_TRANSPORTS_H
#define CLANGD_STUB_THRIFT_TBUFFER_TRANSPORTS_H

#include "boost/shared_ptr.hpp"
#include <cstdint>

namespace apache
{
namespace thrift
{
namespace transport
{

class TTransport
{
 public:
  virtual ~TTransport() {}
  virtual void close() {}
};

class TNullTransport : public TTransport {};

class TMemoryBuffer : public TTransport
{
 public:
  enum MemoryPolicy { COPY };
  TMemoryBuffer() {}
  TMemoryBuffer(void*, std::uint32_t) {}
  void resetBuffer(std::uint8_t*, std::uint32_t, MemoryPolicy) {}
  void resetBuffer() {}
  std::uint8_t* getWritePtr(std::uint32_t) { return 0; }
  void wroteBytes(std::uint32_t) {}
  void getBuffer(std::uint8_t** buf, std::uint32_t* size)
  {
    *buf = 0;
    *size = 0;
  }
};

class TTransportFactory
{
 public:
  virtual ~TTransportFactory() {}
  virtual boost::shared_ptr<TTransport> getTransport(
      const boost::shared_ptr<TTransport>& transport)
  {
    return transport;
  }
};

}  // namespace transport
}  // namespace thrift
}  // namespace apache

#endif
