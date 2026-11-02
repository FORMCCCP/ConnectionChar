#pragma once

#include <memory>
#include <asio.hpp>

#include "tcpConnection.h"

// 会话，每个连接持有一个
class Session : public std::enable_shared_from_this<Session>{
public:
    explicit Session(asio::ip::tcp::socket socket);

    void start();
    void send();

private:
    void handlePacket(std::string packet);

    std::shared_ptr<TcpConnection> m_connect;
};

