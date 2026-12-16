#ifndef CLANGD_STUB_BOOST_ASIO_HPP
#define CLANGD_STUB_BOOST_ASIO_HPP

#ifndef BOOST_VERSION
#define BOOST_VERSION 106000
#endif

#include <cstddef>
#include <cstdint>
#include <memory>
#include <ostream>
#include <sstream>
#include <string>
#include <arpa/inet.h>

namespace boost
{
namespace system
{

class error_code
{
 public:
  std::string message() const { return std::string(); }
  explicit operator bool() const { return false; }
};

}  // namespace system

namespace asio
{

class io_service
{
 public:
  std::size_t run() { return 0; }
};

class mutable_buffer {};
class const_buffer {};

inline mutable_buffer buffer(void* data, std::size_t size)
{
  (void)data;
  (void)size;
  return mutable_buffer();
}
inline const_buffer buffer(const void* data, std::size_t size)
{
  (void)data;
  (void)size;
  return const_buffer();
}

struct transfer_all_type {};
inline transfer_all_type transfer_all() { return transfer_all_type(); }

namespace ip
{

class tcp
{
 public:
  class endpoint
  {
   public:
    endpoint() {}
    endpoint(const tcp&, std::uint16_t port) : port_(port) {}

   private:
    std::uint16_t port_ = 0;
  };

  static tcp v4() { return tcp(); }

  class socket
  {
   public:
    explicit socket(io_service&) {}
    endpoint remote_endpoint() const { return endpoint(); }
  };

  class acceptor
  {
   public:
    acceptor(io_service& io, const endpoint&) : io_(io) {}
    void accept(socket&) {}
    io_service& get_io_service() { return io_; }

    template<typename Handler>
    void async_accept(socket&, Handler) {}

   private:
    io_service& io_;
  };
};

inline std::ostream& operator<<(std::ostream& out, const tcp::endpoint&)
{
  return out;
}

}  // namespace ip

template<typename Socket, typename Buffer>
std::size_t read(Socket&, const Buffer&, boost::system::error_code&)
{
  return 0;
}

template<typename Socket, typename Buffer>
std::size_t write(Socket&, const Buffer&)
{
  return 0;
}

template<typename Socket, typename Buffer, typename Handler>
void async_read(Socket&, const Buffer&, Handler)
{
}

template<typename Socket, typename Buffer, typename Handler>
void async_write(Socket&, const Buffer&, Handler)
{
}

}  // namespace asio
}  // namespace boost

#endif
