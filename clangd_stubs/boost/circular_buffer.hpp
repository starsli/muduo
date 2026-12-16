// boost::circular_buffer 的最小实现，仅供 clangd 解析/跳转使用。
#ifndef CLANGD_STUB_BOOST_CIRCULAR_BUFFER_HPP
#define CLANGD_STUB_BOOST_CIRCULAR_BUFFER_HPP

#include <cstddef>
#include <deque>
#include <utility>

namespace boost
{

template<typename T>
class circular_buffer
{
 public:
  typedef T value_type;
  typedef std::size_t size_type;
  typedef typename std::deque<T>::iterator iterator;
  typedef typename std::deque<T>::const_iterator const_iterator;

  circular_buffer() : capacity_(0) {}
  explicit circular_buffer(size_type capacity) : capacity_(capacity) {}

  bool empty() const { return data_.empty(); }
  bool full() const { return capacity_ != 0 && data_.size() >= capacity_; }
  size_type size() const { return data_.size(); }
  size_type capacity() const { return capacity_; }

  void push_back(const T& item)
  {
    if (full()) data_.pop_front();
    data_.push_back(item);
  }
  void push_back(T&& item)
  {
    if (full()) data_.pop_front();
    data_.push_back(std::move(item));
  }

  T& front() { return data_.front(); }
  const T& front() const { return data_.front(); }
  T& back() { return data_.back(); }
  const T& back() const { return data_.back(); }

  void pop_front() { data_.pop_front(); }
  void pop_back() { data_.pop_back(); }
  void clear() { data_.clear(); }
  void resize(size_type size) { data_.resize(size); }

  iterator begin() { return data_.begin(); }
  iterator end() { return data_.end(); }
  const_iterator begin() const { return data_.begin(); }
  const_iterator end() const { return data_.end(); }

  T& operator[](size_type i) { return data_[i]; }
  const T& operator[](size_type i) const { return data_[i]; }

 private:
  std::deque<T> data_;
  size_type capacity_;
};

}  // namespace boost

#endif  // CLANGD_STUB_BOOST_CIRCULAR_BUFFER_HPP
