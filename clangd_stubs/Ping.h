#ifndef CLANGD_STUB_THRIFT_PING_H
#define CLANGD_STUB_THRIFT_PING_H

#include "thrift/TProcessor.h"

namespace ping
{

class PingIf
{
 public:
  virtual ~PingIf() {}
  virtual void ping() = 0;
};

class PingProcessor : public apache::thrift::TProcessor
{
 public:
  explicit PingProcessor(const boost::shared_ptr<PingIf>& handler) : handler_(handler) {}
 private:
  boost::shared_ptr<PingIf> handler_;
};

}  // namespace ping

#endif
