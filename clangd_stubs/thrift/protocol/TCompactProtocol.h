#ifndef CLANGD_STUB_THRIFT_TCOMPACT_PROTOCOL_H
#define CLANGD_STUB_THRIFT_TCOMPACT_PROTOCOL_H

#include "thrift/protocol/TProtocol.h"

namespace apache
{
namespace thrift
{
namespace protocol
{

class TCompactProtocolFactory : public TProtocolFactory {};

}  // namespace protocol
}  // namespace thrift
}  // namespace apache

#endif
