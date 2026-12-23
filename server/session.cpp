#include "session.h"
#include "protocol.h"
#include <iostream>



Session::Session(asio::ip::tcp::socket socket)
    : m_connect(std::make_shared<TcpConnection>(std::move(socket))) {}


void Session::start(){
    // 启动会话
    auto selfSession = shared_from_this();

    m_connect->start([selfSession](Packet packet){
        // 把session的共享指针通过回调函数交给TcpConnection，这也该指针不会在main中被析构掉。
        // 服务端处理数据的函数回调
        selfSession->handlePacket(selfSession, packet);
    });


    send({.type="ready", .body="服务器已就绪"});
}


void Session::send(const Packet& packet){
    // 发送消息
    m_connect->send(packet);
}


void Session::handlePacket(const std::shared_ptr<Session>& session, Packet packet){
    // 处理消息

    std::cout << "发送消息：" << packet.body << std::endl;
}