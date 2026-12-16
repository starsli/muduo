#ifndef CLANGD_STUB_THRIFT_TSERVE_H
#define CLANGD_STUB_THRIFT_TSERVE_H

#include "thrift/TProcessor.h"
#include "thrift/protocol/TProtocol.h"
#include "thrift/transport/TBufferTransports.h"

namespace apache
{
namespace thrift
{
namespace server
{

class TServer
{
 public:
  explicit TServer(const boost::shared_ptr<TProcessorFactory>&)
    : inputTransportFactory_(new transport::TTransportFactory()),
      outputTransportFactory_(new transport::TTransportFactory()),
      inputProtocolFactory_(new protocol::TProtocolFactory()),
      outputProtocolFactory_(new protocol::TProtocolFactory()) {}

  explicit TServer(const boost::shared_ptr<TProcessor>& processor)
    : processor_(processor),
      inputTransportFactory_(new transport::TTransportFactory()),
      outputTransportFactory_(new transport::TTransportFactory()),
      inputProtocolFactory_(new protocol::TProtocolFactory()),
      outputProtocolFactory_(new protocol::TProtocolFactory()) {}

  virtual ~TServer() {}

  void setInputTransportFactory(const boost::shared_ptr<transport::TTransportFactory>& f) { inputTransportFactory_ = f; }
  void setOutputTransportFactory(const boost::shared_ptr<transport::TTransportFactory>& f) { outputTransportFactory_ = f; }
  void setInputProtocolFactory(const boost::shared_ptr<protocol::TProtocolFactory>& f) { inputProtocolFactory_ = f; }
  void setOutputProtocolFactory(const boost::shared_ptr<protocol::TProtocolFactory>& f) { outputProtocolFactory_ = f; }

  boost::shared_ptr<transport::TTransportFactory> getInputTransportFactory() { return inputTransportFactory_; }
  boost::shared_ptr<transport::TTransportFactory> getOutputTransportFactory() { return outputTransportFactory_; }
  boost::shared_ptr<protocol::TProtocolFactory> getInputProtocolFactory() { return inputProtocolFactory_; }
  boost::shared_ptr<protocol::TProtocolFactory> getOutputProtocolFactory() { return outputProtocolFactory_; }

  boost::shared_ptr<TProcessor> getProcessor(
      const boost::shared_ptr<protocol::TProtocol>&,
      const boost::shared_ptr<protocol::TProtocol>&,
      const boost::shared_ptr<transport::TTransport>&)
  {
    return processor_;
  }

 private:
  boost::shared_ptr<TProcessor> processor_;
  boost::shared_ptr<transport::TTransportFactory> inputTransportFactory_;
  boost::shared_ptr<transport::TTransportFactory> outputTransportFactory_;
  boost::shared_ptr<protocol::TProtocolFactory> inputProtocolFactory_;
  boost::shared_ptr<protocol::TProtocolFactory> outputProtocolFactory_;
};

}  // namespace server
}  // namespace thrift
}  // namespace apache

#endif
