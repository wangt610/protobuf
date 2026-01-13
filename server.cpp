#include <iostream>
#include <memory>
#include <string>
#include <grpcpp/grpcpp.h>
#include "b.pb.h"
#include"b.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using fixbug::LogRequest;
using fixbug::LogResponse;
using fixbug::LogService;

// 实现LogService服务（继承自动生成的抽象类）
class LogServiceImpl final : public LogService::Service {
  // 重写Login接口（核心：实现远程调用的逻辑）
  Status Login(ServerContext* context, const LogRequest* request,
               LogResponse* response) override {
    // 1. 解析客户端的请求参数
    std::string msg = request->msg();
    int32_t level = request->level();
    std::cout << "收到客户端请求：" << std::endl;
    std::cout << "  日志内容：" << msg << std::endl;
    std::cout << "  日志级别：" << level << std::endl;

    // 2. 处理业务逻辑（这里模拟成功响应）
    response->set_success(true);
    response->set_msg("登录请求处理成功！");

    // 3. 返回响应状态
    return Status::OK;
  }
};

// 启动gRPC服务端
void RunServer() {
  // 服务端监听地址（本地+端口50051）
  std::string server_address("0.0.0.0:50051");
  LogServiceImpl service;

  // 构建gRPC服务器
  ServerBuilder builder;
  // 绑定监听地址（无认证）
  builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
  // 注册服务实现
  builder.RegisterService(&service);

  // 启动服务器
  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "gRPC服务端已启动，地址：" << server_address << std::endl;

  // 阻塞等待服务器停止（按Ctrl+C退出）
  server->Wait();
}

int main(int argc, char** argv) {
  RunServer();
  return 0;
}