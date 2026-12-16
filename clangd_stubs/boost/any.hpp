// boost::any 的最小实现，仅供 clangd 在 Windows 上解析/跳转使用。
// 不参与真实编译：Linux 构建走 CMake + 真实 Boost，不会包含本文件。
#ifndef CLANGD_STUB_BOOST_ANY_HPP
#define CLANGD_STUB_BOOST_ANY_HPP

#include <typeinfo>
#include <type_traits>
#include <utility>

namespace boost
{

class any
{
 public:
  struct placeholder
  {
    virtual ~placeholder() {}
    virtual placeholder* clone() const = 0;
    virtual const std::type_info& type() const = 0;
  };

  template<typename ValueType>
  struct holder : placeholder
  {
    explicit holder(const ValueType& value) : held(value) {}
    placeholder* clone() const override { return new holder<ValueType>(held); }
    const std::type_info& type() const override { return typeid(ValueType); }
    ValueType held;
  };

  any() : content_(0) {}

  template<typename ValueType>
  any(const ValueType& value) : content_(new holder<ValueType>(value)) {}

  any(const any& other)
    : content_(other.content_ ? other.content_->clone() : 0) {}

  ~any() { delete content_; }

  any& operator=(const any& rhs)
  {
    if (this != &rhs)
    {
      any tmp(rhs);
      std::swap(content_, tmp.content_);
    }
    return *this;
  }

  any& swap(any& rhs)
  {
    std::swap(content_, rhs.content_);
    return *this;
  }

  bool empty() const { return content_ == 0; }

  const std::type_info& type() const
  {
    return content_ ? content_->type() : typeid(void);
  }

  placeholder* content_;
};

class bad_any_cast : public std::bad_cast
{
 public:
  const char* what() const noexcept override { return "boost::bad_any_cast"; }
};

template<typename ValueType>
const ValueType* any_cast(const any* operand)
{
  if (operand && operand->content_ && operand->content_->type() == typeid(ValueType))
    return &static_cast<any::holder<ValueType>*>(operand->content_)->held;
  return 0;
}

template<typename ValueType>
ValueType* any_cast(any* operand)
{
  if (operand && operand->content_ && operand->content_->type() == typeid(ValueType))
    return &static_cast<any::holder<ValueType>*>(operand->content_)->held;
  return 0;
}

template<typename ValueType>
ValueType any_cast(const any& operand)
{
  typedef typename std::remove_reference<ValueType>::type nonref;
  const nonref* result = any_cast<nonref>(&operand);
  if (!result)
    throw bad_any_cast();
  return static_cast<ValueType>(*result);
}

template<typename ValueType>
ValueType any_cast(any& operand)
{
  typedef typename std::remove_reference<ValueType>::type nonref;
  nonref* result = any_cast<nonref>(&operand);
  if (!result)
    throw bad_any_cast();
  return static_cast<ValueType>(*result);
}

}  // namespace boost

#endif  // CLANGD_STUB_BOOST_ANY_HPP
