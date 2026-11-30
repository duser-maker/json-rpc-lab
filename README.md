# JSON RPC 学习项目

在 WSL2 Ubuntu 环境中手敲学习的 C++17 RPC 项目。

## 功能

- 同步、异步 future、回调方式的 RPC 调用
- 服务注册、发现及上下线通知
- 服务地址缓存和轮询选择
- Topic 发布订阅

## 运行验证

已验证直连 RPC、错误参数处理、服务注册发现、服务上下线、
主题创建与删除、订阅与取消订阅，以及多订阅者广播。

## 依赖

- C++17 编译器
- JsonCpp
- Boost 头文件
- Muduo 头文件及编译库

## 目录

- code/common：消息、协议、网络适配、分发和公共工具
- code/client：客户端组件
- code/server：服务端组件
- code/test/test_rpc：直连 RPC 示例
- code/test/test_registry：注册发现示例
- code/test/test_topic：发布订阅示例及接口检查程序

## 本地修正

- 修正 RpcCaller 头文件引用中的零宽字符。
- 在取消订阅分支补上 break，避免误入发布分支。

当前示例编译使用参考项目中已有的 Muduo 库。
在其他机器上构建时，需要准备 Muduo 并配置对应的头文件和库搜索路径。
