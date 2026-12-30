#pragma once

#include <asio.hpp>
#include "protocol.h"
#include <functional>
#include <deque>
#include <memory>
#include <array>

// tcp连接，持有每个连接的socket
class TcpConnection : public std::enable_shared_from_this<TcpConnection>{
public:

    explicit TcpConnection(asio::io_context& context);      // 客户端：socket未连接
    explicit TcpConnection(asio::ip::tcp::socket socket);   // 服务端：socket已连接

    asio::ip::tcp::socket& socket(){return m_socket;}    // 获取socket

    // 启动。onPacket是处理包裹函数， onError是处理错误函数
    void start(std::function<void(Packet)> onPacket, std::function<void(asio::error_code)> onError = {});
    void close(); // 关闭连接

    void send(const Packet& packet);   // 发送数据包

private:
    // 发送的队列元素
    struct Outgoing{
        std::string frame;  // 要发送的完整帧
    };

    void fail(asio::error_code error); // 统一处理连接错误

    void readHeader();  // 读头部
    void writeNext();   // 写下一帧



    asio::ip::tcp::socket m_socket;     // socket(服务端/客户端)
    asio::steady_timer m_writeTimer;    // 写超时计时器

    std::deque<Outgoing> m_pending;     // 待消息发送队列

    std::array<char, 4> m_header;   // 消息的头部
    std::string m_cachePayload;     // 缓存

    std::function<void(Packet)> m_onPacket;   // 消息包处理回调
    std::function<void(asio::error_code)> m_onError; // 连接错误或断开连接处理回调

    std::shared_ptr<Outgoing> m_activeFrame; // 当前发送帧，异步操作期间保持有效

    bool m_closed = false; // 关闭socket标志
    bool m_writing = false; // 正在写入的标志
};