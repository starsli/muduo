#ifndef CLANGD_STUB_EXAMPLES_PROTOBUF_CODEC_QUERY_PB_H
#define CLANGD_STUB_EXAMPLES_PROTOBUF_CODEC_QUERY_PB_H

#include <google/protobuf/message.h>

#include <stdint.h>
#include <string>

namespace muduo
{

class Query : public ::google::protobuf::MessageStub<Query>
{
 public:
  int64_t id() const { return 0; }
  void set_id(int64_t) {}
  const std::string& questioner() const { return emptyString(); }
  void set_questioner(const std::string&) {}
  int question_size() const { return 0; }
  const std::string& question(int) const { return emptyString(); }
  void add_question(const std::string&) {}

 private:
  static const std::string& emptyString()
  {
    static const std::string empty;
    return empty;
  }
};

class Answer : public ::google::protobuf::MessageStub<Answer>
{
 public:
  int64_t id() const { return 0; }
  void set_id(int64_t) {}
  const std::string& questioner() const { return emptyString(); }
  void set_questioner(const std::string&) {}
  const std::string& answerer() const { return emptyString(); }
  void set_answerer(const std::string&) {}
  int solution_size() const { return 0; }
  const std::string& solution(int) const { return emptyString(); }
  void add_solution(const std::string&) {}

 private:
  static const std::string& emptyString()
  {
    static const std::string empty;
    return empty;
  }
};

class Empty : public ::google::protobuf::MessageStub<Empty>
{
 public:
  int32_t id() const { return 0; }
  void set_id(int32_t) {}
};

}  // namespace muduo

#endif
