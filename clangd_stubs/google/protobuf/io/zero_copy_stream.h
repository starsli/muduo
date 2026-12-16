#ifndef CLANGD_STUB_GOOGLE_PROTOBUF_IO_ZERO_COPY_STREAM_H
#define CLANGD_STUB_GOOGLE_PROTOBUF_IO_ZERO_COPY_STREAM_H

#include <stdint.h>

namespace google
{
namespace protobuf
{
namespace io
{

class ZeroCopyOutputStream
{
 public:
  virtual ~ZeroCopyOutputStream() = default;
  virtual bool Next(void** data, int* size) = 0;
  virtual void BackUp(int count) = 0;
  virtual int64_t ByteCount() const = 0;
};

class ZeroCopyInputStream
{
 public:
  virtual ~ZeroCopyInputStream() = default;
  virtual bool Next(const void** data, int* size) = 0;
  virtual void BackUp(int count) = 0;
  virtual bool Skip(int count) = 0;
  virtual int64_t ByteCount() const = 0;
};

}  // namespace io
}  // namespace protobuf
}  // namespace google

#endif
