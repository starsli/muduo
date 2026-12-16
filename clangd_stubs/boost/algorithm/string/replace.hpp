#ifndef CLANGD_STUB_BOOST_STRING_REPLACE_HPP
#define CLANGD_STUB_BOOST_STRING_REPLACE_HPP

#include <cstddef>

namespace boost
{

template<typename SequenceT, typename SearchT, typename ReplaceT>
SequenceT replace_all_copy(const SequenceT& input,
                           const SearchT& search,
                           const ReplaceT& replacement)
{
  SequenceT result(input);
  const SequenceT needle(search);
  const SequenceT value(replacement);
  if (needle.empty()) return result;

  std::size_t pos = 0;
  while ((pos = result.find(needle, pos)) != SequenceT::npos)
  {
    result.replace(pos, needle.size(), value);
    pos += value.size();
  }
  return result;
}

}  // namespace boost

#endif
