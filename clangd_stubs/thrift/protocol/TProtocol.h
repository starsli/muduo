#ifndef CLANGD_STUB_THRIFT_TPROTOCOL_H
#define CLANGD_STUB_THRIFT_TPROTOCOL_H

#include "boost/shared_ptr.hpp"
#include "thrift/TProcessor.h"

namespace apache
{
namespace thrift
{
namespace transport { class TTransport; }
namespace protocol
{

class TProtocol
{
 public:
  virtual ~TProtocol() {}
};

class TProtocolFactory
{
 public:
  virtual ~TProtocolFactory() {}
  virtual boost::shared_ptr<TProtocol> getProtocol(
      const boost::shared_ptr<transport::TTransport>&)
  {
    return boost::shared_ptr<TProtocol>(new TProtocol());
  }
};

}  // namespace protocol
}  // namespace thrift
}  // namespace apache

#endif
