#ifndef CLANGD_STUB_EXAMPLES_PROTOBUF_RPC_SUDOKU_PB_H
#define CLANGD_STUB_EXAMPLES_PROTOBUF_RPC_SUDOKU_PB_H

#include <google/protobuf/service.h>

#include <string>

namespace sudoku
{

class SudokuRequest : public ::google::protobuf::MessageStub<SudokuRequest>
{
 public:
  const std::string& checkerboard() const
  {
    static const std::string empty;
    return empty;
  }
  void set_checkerboard(const std::string&) {}
};

class SudokuResponse : public ::google::protobuf::MessageStub<SudokuResponse>
{
 public:
  bool solved() const { return false; }
  void set_solved(bool) {}
  const std::string& checkerboard() const
  {
    static const std::string empty;
    return empty;
  }
  void set_checkerboard(const std::string&) {}
};

class SudokuService : public ::google::protobuf::Service
{
 public:
  virtual void Solve(::google::protobuf::RpcController*,
                     const SudokuRequest*,
                     SudokuResponse*,
                     ::google::protobuf::Closure*) = 0;

  class Stub
  {
   public:
    explicit Stub(::google::protobuf::RpcChannel* channel) : channel_(channel) {}

    void Solve(::google::protobuf::RpcController* controller,
               const SudokuRequest* request,
               SudokuResponse* response,
               ::google::protobuf::Closure* done)
    {
      channel_->CallMethod(NULL, controller, request, response, done);
    }

   private:
    ::google::protobuf::RpcChannel* channel_;
  };
};

}  // namespace sudoku

#endif
