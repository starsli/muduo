#ifndef CLANGD_STUB_THRIFT_TPROCESSOR_H
#define CLANGD_STUB_THRIFT_TPROCESSOR_H

#include "boost/shared_ptr.hpp"

namespace apache
{
namespace thrift
{

namespace protocol { class TProtocol; }

class TProcessor
{
 public:
  virtual ~TProcessor() {}
  virtual bool process(const boost::shared_ptr<protocol::TProtocol>&,
                       const boost::shared_ptr<protocol::TProtocol>&,
                       void*)
  {
    return true;
  }
};

class TProcessorFactory
{
 public:
  virtual ~TProcessorFactory() {}
};

}  // namespace thrift
}  // namespace apache

#endif
