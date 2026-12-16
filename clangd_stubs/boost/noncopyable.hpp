// boost::noncopyable 的最小实现，仅供 clangd 解析/跳转使用。
#ifndef CLANGD_STUB_BOOST_NONCOPYABLE_HPP
#define CLANGD_STUB_BOOST_NONCOPYABLE_HPP

namespace boost
{

class noncopyable
{
 protected:
  noncopyable() = default;
  ~noncopyable() = default;
  noncopyable(const noncopyable&) = delete;
  noncopyable& operator=(const noncopyable&) = delete;
};

}  // namespace boost

#endif  // CLANGD_STUB_BOOST_NONCOPYABLE_HPP
