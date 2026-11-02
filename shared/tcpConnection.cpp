#include "tcpConnection.h"

// 客户端用法
TcpConnection::TcpConnection(asio::io_context& context)
    : m_socket(context), m_writeTimer(context) {}

// 服务端用法
TcpConnection::TcpConnection(asio::ip::tcp::socket socket)
    : m_socket(std::move(socket)), m_writeTimer(m_socket.get_executor()) {}


void TcpConnection::start(std::function<void(std::string)> onPacket){
    m_onPacket = std::move(onPacket);

    readHeader();   // 启动读循环
}


void TcpConnection::readHeader(){
    if(m_closed) return;

    auto selfConnection = this->shared_from_this(); // 获取该类指针

    m_cachePayload.clear();
    asio::async_read(m_socket, asio::buffer(selfConnection->m_cachePayload), [selfConnection](asio::error_code error, std::size_t){
        if(error || selfConnection->m_closed) {
            return;
        }


        auto handler = selfConnection->m_onPacket;
        if(handler) handler(selfConnection->m_cachePayload);

        selfConnection->readHeader();
    });
}