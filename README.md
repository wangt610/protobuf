protobuf是 Google 开源的语言无关、平台无关、可扩展的序列化数据格式，核心用于高效传输 / 存储结构化数据，是后端开发、微服务通信、跨语言交互的核心技术之一。
数据定义在一个.proto文件中
必须指定protobuf版本（推荐3，兼容性更好）
必须定义包名（避免命名冲突，对应C++的namespace、Java的package）package wangt.log;
定义消息： message -----{字段格式：类型 字段名 = 字段编号；}
c++编译格式：protoc --cpp_out=./output ----.proto


在 Protobuf 的.proto文件中，rpc定义的是远程过程调用（RPC）的接口，核心作用是描述跨服务 / 跨进程的函数调用协议，是 Protobuf 与 RPC 框架（如 gRPC）结合的关键。
你可以把rpc理解为 “在不同服务之间调用的函数”，.proto文件中的rpc定义是这个函数的契约说明书，包含：函数名；入参类型（请求消息）；出参类型（响应消息）。
函数定义的rpc服务：
service LogService {
  // rpc 函数名(请求消息) returns (响应消息)
  rpc SendLog(LogRequest) returns (LogResponse);
}

rpc的核心作用
1. .proto文件是 “通用语言”：无论服务是 C++ 写的，还是 Python/Java 写的，只要遵循这个rpc定义，就能互相调用；
比如：C++ 服务提供SendLog接口，Python 客户端可以直接调用这个接口，无需关心服务端的实现语言。
2. 自动生成 RPC 代码，配合 gRPC 等框架，protoc编译器会根据rpc定义，生成服务端的接口框架和客户端的调用代码：
服务端：生成LogService的抽象类，你只需要实现SendLog的具体逻辑；
客户端：生成LogServiceClient类，直接调用SendLog方法即可发起远程请求。
3. 统一序列化 / 反序列化RPC 调用的请求 / 响应数据，会自动用 Protobuf 序列化 / 反序列化，无需手动处理；相比 HTTP+JSON，Protobuf 的二进制格式体积更小、解析更快，适合高性能 RPC 场景。
