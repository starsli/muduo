#ifndef CLANGD_STUB_BOOST_PROGRAM_OPTIONS_HPP
#define CLANGD_STUB_BOOST_PROGRAM_OPTIONS_HPP

#include <cstddef>
#include <ostream>
#include <string>

namespace boost
{
namespace program_options
{

class value_semantic
{
 public:
  virtual ~value_semantic() {}
};

template<typename T>
class typed_value : public value_semantic
{
 public:
  explicit typed_value(T* value) : value_(value) {}
  typed_value* default_value(const T& value)
  {
    if (value_) *value_ = value;
    return this;
  }

 private:
  T* value_;
};

template<typename T>
typed_value<T>* value(T* value)
{
  return new typed_value<T>(value);
}

class options_description
{
 public:
  class options_description_easy_init
  {
   public:
    explicit options_description_easy_init(options_description*) {}

    options_description_easy_init& operator()(const char*, const char*)
    {
      return *this;
    }

    options_description_easy_init& operator()(const char*, const value_semantic*, const char*)
    {
      return *this;
    }
  };

  explicit options_description(const std::string&) {}
  options_description_easy_init add_options() { return options_description_easy_init(this); }
};

inline std::ostream& operator<<(std::ostream& out, const options_description&)
{
  return out;
}

class parsed_options {};
class variables_map
{
 public:
  std::size_t count(const std::string&) const { return 0; }
};

inline parsed_options parse_command_line(int, char*[], const options_description&)
{
  return parsed_options();
}
inline void store(const parsed_options&, variables_map&) {}
inline void notify(variables_map&) {}

}  // namespace program_options
}  // namespace boost

#endif
