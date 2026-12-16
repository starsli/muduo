#ifndef CLANGD_STUB_THRIFT_TTRANSPORT_EXCEPTION_H
#define CLANGD_STUB_THRIFT_TTRANSPORT_EXCEPTION_H

#include <exception>

namespace apache
{
namespace thrift
{
namespace transport
{

class TTransportException : public std::exception
{
 public:
  const char* what() const noexcept override { return "TTransportException"; }
};

}  // namespace transport
}  // namespace thrift
}  // namespace apache

#endif
