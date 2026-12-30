#include "session.h"
#include "protocol.h"

Session::Session(asio::ip::tcp::socket socket)
    : m_connect(std::make_shared<TcpConnection>(std::move(socket))) {}


void Session::start(){
    // 启动会话
    auto selfSession = shared_from_this();

    m_connect->start(
    [selfSession](Packet packet) {
        selfSession->handlePacket(selfSession, std::move(packet));
    },
    [selfSession](asio::error_code) {
        if (selfSession->onDisconnect){
                selfSession->onDisconnect(selfSession);
        }
    });// 该lambda函数为传入两个可回调函数，一个为对消息处理的函数，一个为对错误进行处理的函数

    send(wire::packet(wire::Ready));    // 通知客户端已连接
}


void Session::send(const Packet& packet){
    // 发送消息
    asio::post(m_connect->socket().get_executor(), [link = m_connect, packet] {
        link->send(packet);
    });
}


void Session::handlePacket(const std::shared_ptr<Session>& session, Packet packet){
    // 处理消息
    if (onRequest) {
        onRequest(session, std::move(packet));
    }
}
