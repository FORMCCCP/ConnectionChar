#pragma once

#include <asio.hpp>
#include "protocol.h"
#include <functional>
#include <deque>


class TcpConnection : public std::enable_shared_from_this<TcpConnection>{
public:

    explicit TcpConnection(asio::io_context& context);      // 客户端：socket未连接
    explicit TcpConnection(asio::ip::tcp::socket socket);   // 服务端：socket已连接

    asio::ip::tcp::socket& socket(){return m_socket;}    // 获取socket

    void start(std::function<void(Packet)> onPacket);   // 启动
    void send(const Packet& packet);   // 发送数据包

private:
    // 发送的队列元素
    struct Outgoing{
        std::string frame;  // 要发送的完整帧
    };

    void readHeader();// 读头部
    void writeNext(); //写下一帧



    asio::ip::tcp::socket m_socket;     // socket(服务端/客户端)
    asio::steady_timer m_writeTimer;    // 写超时计时器
    std::deque<Outgoing> m_pending;     // 待发送队列

    std::array<char, 4> m_header;   // 消息的头部
    std::string m_cachePayload;     // 缓存

    std::function<void(Packet)> m_onPacket;   // 消息包处理回调


    bool m_closed = false; // 关闭socket标志
    bool m_writing = false; // 正在写入的标志
};