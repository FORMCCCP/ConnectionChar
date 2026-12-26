#pragma once

#include <memory>
#include <asio.hpp>

#include "tcpConnection.h"

// 会话，每个连接就持有一个
class Session : public std::enable_shared_from_this<Session>{
public:
    explicit Session(asio::ip::tcp::socket socket);

    void start();   // 启动会话
    void send(const Packet& packet);    // 发送消息

private:
    void handlePacket(const std::shared_ptr<Session>& session, Packet packet); // 处理消息

    std::shared_ptr<TcpConnection> m_connect;
};

