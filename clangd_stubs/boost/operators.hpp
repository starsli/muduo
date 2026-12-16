// boost::operators 的最小实现，仅供 clangd 解析/跳转使用。
#ifndef CLANGD_STUB_BOOST_OPERATORS_HPP
#define CLANGD_STUB_BOOST_OPERATORS_HPP

namespace boost
{

// 由 operator== 推导 operator!=
template<typename T>
struct equality_comparable
{
  friend bool operator!=(const T& lhs, const T& rhs) { return !(lhs == rhs); }
};

// 由 operator< 推导 > <= >=
template<typename T>
struct less_than_comparable
{
  friend bool operator>(const T& lhs, const T& rhs) { return rhs < lhs; }
  friend bool operator<=(const T& lhs, const T& rhs) { return !(rhs < lhs); }
  friend bool operator>=(const T& lhs, const T& rhs) { return !(lhs < rhs); }
};

}  // namespace boost

#endif  // CLANGD_STUB_BOOST_OPERATORS_HPP
