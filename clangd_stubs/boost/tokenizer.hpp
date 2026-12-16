#ifndef CLANGD_STUB_BOOST_TOKENIZER_HPP
#define CLANGD_STUB_BOOST_TOKENIZER_HPP

#include <cstddef>
#include <string>

namespace boost
{

template<typename Char>
class char_separator
{
 public:
  explicit char_separator(const Char* dropped, const Char* = 0)
    : dropped_(dropped) {}

  void reset() {}

  template<typename InputIterator, typename Token>
  bool operator()(InputIterator& next, InputIterator end, Token& token)
  {
    while (next != end && dropped_.find(*next) != std::basic_string<Char>::npos)
      ++next;
    if (next == end)
    {
      token = Token();
      return false;
    }

    InputIterator start = next;
    while (next != end && dropped_.find(*next) == std::basic_string<Char>::npos)
      ++next;
    token = Token(start, next);
    return true;
  }

 private:
  std::basic_string<Char> dropped_;
};

template<typename Separator,
         typename Iterator = std::string::const_iterator,
         typename Token = std::string>
class tokenizer
{
 public:
  class iterator
  {
   public:
    iterator() : separator_(0), valid_(false) {}

    iterator(Iterator next, Iterator end, Separator* separator)
      : next_(next), end_(end), separator_(separator), valid_(false)
    {
      advance();
    }

    const Token& operator*() const { return token_; }
    const Token* operator->() const { return &token_; }

    iterator& operator++()
    {
      advance();
      return *this;
    }

    iterator operator++(int)
    {
      iterator old(*this);
      advance();
      return old;
    }

    bool operator==(const iterator& other) const
    {
      if (valid_ != other.valid_) return false;
      return !valid_ || next_ == other.next_;
    }
    bool operator!=(const iterator& other) const { return !(*this == other); }

   private:
    void advance()
    {
      valid_ = separator_ && (*separator_)(next_, end_, token_);
    }

    Iterator next_;
    Iterator end_;
    Separator* separator_;
    Token token_;
    bool valid_;
  };

  explicit tokenizer(const std::string& input, const Separator& separator = Separator())
    : separator_(separator), first_(input.begin()), last_(input.end()) {}

  tokenizer(Iterator first, Iterator last, const Separator& separator = Separator())
    : separator_(separator), first_(first), last_(last) {}

  iterator begin() { return iterator(first_, last_, &separator_); }
  iterator end() { return iterator(); }

 private:
  Separator separator_;
  Iterator first_;
  Iterator last_;
};

}  // namespace boost

#endif
