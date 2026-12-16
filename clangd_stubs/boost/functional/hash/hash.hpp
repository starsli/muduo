#ifndef CLANGD_STUB_BOOST_HASH_HPP
#define CLANGD_STUB_BOOST_HASH_HPP

#include <cstddef>
#include <functional>

namespace boost
{

template<typename T>
inline void hash_combine(std::size_t& seed, const T& value)
{
  seed ^= std::hash<T>()(value) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

template<typename Iterator>
inline std::size_t hash_range(Iterator first, Iterator last)
{
  std::size_t seed = 0;
  for (; first != last; ++first)
    hash_combine(seed, *first);
  return seed;
}

}  // namespace boost

#endif
