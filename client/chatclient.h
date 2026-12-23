#pragma once

#include <thread>
#include <mutex>
#include <atomic>

#include <asio.hpp>
#include "tcpConnection.h"


// 客户端持有socket并执行接收发送等相关操作的网络类
class ChatClient
{
public:
    ChatClient();
    ~ChatClient();

    // 建立连接
    void connectToSever(std::string address, unsigned short port);
    // 断开连接
    void disconnect();


    bool sendText(const std::string& text);

private:
    // 消息投送队列
    void enqueue(Packet packet);


    asio::io_context m_context;
    asio::steady_timer m_connectionTimer{m_context};

    std::shared_ptr<TcpConnection> m_connection;    // tcp网络连接

    std::thread m_workThread;       // 网络工作线程
    std::mutex m_submissionMutex;


    std::atomic_bool m_stopping{true};  // 是否停止
    std::atomic_bool m_serverConnected{false};  // 是否连接服务端

};

