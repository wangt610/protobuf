#include <iostream>
#include <memory>
#include <string>
#include <grpcpp/grpcpp.h>
#include "b.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using fixbug::LogRequest;
using fixbug::LogResponse;
using fixbug::LogService;

// 客户端类（封装gRPC调用）
class LogServiceClient {
 public:
  // 构造函数：传入gRPC通道（连接服务端）
  LogServiceClient(std::shared_ptr<Channel> channel)
      : stub_(LogService::NewStub(channel)) {}

  // 调用远程的Login接口
  std::pair<bool, std::string> Login(const std::string& msg, int32_t level) {
    // 1. 构造请求消息
    LogRequest request;
    request.set_msg(msg);
    request.set_level(level);

    // 2. 接收响应消息
    LogResponse response;
    ClientContext context;

    // 3. 发起远程调用（同步）
    Status status = stub_->Login(&context, request, &response);

    // 4. 处理调用结果
    if (status.ok()) {
      return {response.success(), response.msg()};
    } else {
      std::cout << "调用失败：" << status.error_code() << ": " << status.error_message() << std::endl;
      return {false, "调用失败"};
    }
  }

 private:
  // gRPC客户端桩（自动生成的调用接口）
  std::unique_ptr<LogService::Stub> stub_;
};

int main(int argc, char** argv) {
  // 连接服务端（本地地址+端口50051，无认证）
  LogServiceClient client(grpc::CreateChannel(
      "localhost:50051", grpc::InsecureChannelCredentials()));

  // 调用远程Login接口
  std::string msg = "用户wangt610登录请求";
  int32_t level = 2;
  auto [success, resp_msg] = client.Login(msg, level);

  // 输出调用结果
  std::cout << "客户端调用结果：" << std::endl;
  std::cout << "  是否成功：" << (success ? "是" : "否") << std::endl;
  std::cout << "  响应消息：" << resp_msg << std::endl;

  return 0;
}