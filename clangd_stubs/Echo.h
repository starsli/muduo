#ifndef CLANGD_STUB_THRIFT_ECHO_H
#define CLANGD_STUB_THRIFT_ECHO_H

#include "thrift/TProcessor.h"
#include <string>

namespace echo
{

class EchoIf
{
 public:
  virtual ~EchoIf() {}
  virtual void echo(std::string& result, const std::string& value) = 0;
};

class EchoProcessor : public apache::thrift::TProcessor
{
 public:
  explicit EchoProcessor(const boost::shared_ptr<EchoIf>& handler) : handler_(handler) {}
 private:
  boost::shared_ptr<EchoIf> handler_;
};

}  // namespace echo

#endif
