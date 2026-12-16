#ifndef CLANGD_STUB_EXAMPLES_ACE_LOGGING_LOGRECORD_PB_H
#define CLANGD_STUB_EXAMPLES_ACE_LOGGING_LOGRECORD_PB_H

#include <google/protobuf/message.h>

#include <stddef.h>
#include <stdint.h>
#include <string>

namespace logging
{

class LogRecord_Heartbeat : public ::google::protobuf::MessageStub<LogRecord_Heartbeat>
{
 public:
  void set_hostname(const std::string&) {}
  void set_process_name(const std::string&) {}
  void set_process_id(int32_t) {}
  void set_process_start_time(int64_t) {}
  void set_username(const std::string&) {}
};

class LogRecord : public ::google::protobuf::MessageStub<LogRecord>
{
 public:
  typedef LogRecord_Heartbeat Heartbeat;

  bool has_heartbeat() const { return false; }
  LogRecord_Heartbeat* mutable_heartbeat()
  {
    static LogRecord_Heartbeat heartbeat;
    return &heartbeat;
  }
  const LogRecord_Heartbeat& heartbeat() const
  {
    static const LogRecord_Heartbeat heartbeat;
    return heartbeat;
  }
  void clear_heartbeat() {}

  void set_level(int32_t) {}
  void set_thread_id(int32_t) {}
  void set_timestamp(int64_t) {}
  void set_message(const std::string&) {}
  void set_message(const char*, size_t) {}
};

}  // namespace logging

#endif
