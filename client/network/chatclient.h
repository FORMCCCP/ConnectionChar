#pragma once
#include <thread>
#include <atomic>
#include <functional>
#include <asio.hpp>
#include "tcpConnection.h"
#include "chatstate.h"

// 管理客户端的网络连接和数据收发
// 界面线程提交网络操作，网络线程处理 socket 和计时器
class ChatClient {
public:
    ChatClient();    // 启动网络线程
    ~ChatClient();    // 断开连接并等待网络线程退出

    // 设置连接状态变化时的回调，回调在网络线程执行
    void setConnectionCallback(std::function<void(ConnectionState)> cb);

    // 连接指定地址和端口，收到 ready 包后才算连接成功
    void connectToServer(std::string address, unsigned short port);

    // 提交断开连接的任务，保留网络线程以便重连
    void disconnect();
    bool sendPacket(Packet packet);    // 未连接时返回 false，返回 true 表示任务已提交

    // 设置收包回调，连接就绪后在网络线程交给上层处理
    void setPacketCallback(std::function<void(Packet)> cb);
    bool sendText(const std::string& text);    // 把文本封装成聊天包并提交，包中未指定接收账号

    // 读取当前连接状态，供界面判断是否可以发送请求
    ConnectionState connectionState()const{return m_state.load();}

private:
    // 统一记录连接状态并通知上层
    void setState(ConnectionState state);
    void closeConnection();    // 取消计时并关闭当前连接
    void fail(std::string error);    // 记录错误，关闭连接并通知界面连接失败

    // 启动超时计时器，到期时仍处于指定状态才判定超时
    void armTimeout(ConnectionState expected, int seconds, std::string error);

    asio::io_context m_context; // 网络上下文

    // 工作守卫：无任务时也保持网络线程运行
    asio::executor_work_guard<asio::io_context::executor_type> m_work{asio::make_work_guard(m_context)};

    asio::steady_timer m_timer{m_context}; // 连接专用计时器

    std::shared_ptr<TcpConnection> m_connection; // tcp网络连接的指针

    std::atomic<ConnectionState> m_state{ConnectionState::Disconnected};// 网络层连接状态

    std::function<void(ConnectionState)> m_callback; // 连接状态变化回调
    std::function<void(Packet)> m_packets;


    // 区分不同阶段的超时计时器，防止旧回调影响当前连接
    unsigned long long m_timerGeneration = 0;



    std::thread m_thread; // 网络工作线程
};
