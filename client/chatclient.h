#pragma once
#include <thread>
#include <atomic>
#include <functional>
#include <asio.hpp>
#include "tcpConnection.h"
#include "chatstate.h"

// 客户端持有socket并执行接收发送等相关操作的网络类
// 公共操作由 Qt 主线程调用；socket 和计时器仅由网络线程操作。
class ChatClient {
public:
    ChatClient();
    ~ChatClient();

    void setConnectionCallback(std::function<void(ConnectionState)> cb);
    // 建立连接
    void connectToSever(std::string address, unsigned short port);
    // 断开连接（异步提交）
    void disconnect();
    bool sendText(const std::string& text);

    ConnectionState connectionState()const{return m_state.load();}

private:
    // 统一记录连接状态并通知上层
    void setState(ConnectionState state);
    void closeConnection();
    void fail(std::string error);
    void armTimeout(ConnectionState expected, int seconds, std::string error);


    asio::io_context m_context; // 网络上下文

    // 工作守卫：无任务时也保持网络线程运行
    asio::executor_work_guard<asio::io_context::executor_type> m_work{asio::make_work_guard(m_context)};

    asio::steady_timer m_timer{m_context}; // 连接专用计时器

    std::shared_ptr<TcpConnection> m_connection; // tcp网络连接的指针

    std::atomic<ConnectionState> m_state{ConnectionState::Disconnected};// 网络层连接状态

    std::function<void(ConnectionState)> m_callback; // 连接状态变化回调

    // 区分不同阶段的超时计时器，防止旧回调影响当前连接
    unsigned long long m_timerGeneration = 0;

    std::thread m_thread; // 网络工作线程
};
