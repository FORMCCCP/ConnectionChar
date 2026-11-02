#include "session.h"

#include <iostream>

namespace {

}


Session::Session(asio::ip::tcp::socket socket)
    : m_connect(std::make_shared<TcpConnection>(std::move(socket))) {}


void Session::start(){
    auto selfSession = shared_from_this();

    m_connect->start([selfSession](std::string packet){
        selfSession->handlePacket(packet);
    });
}


void Session::handlePacket(std::string packet){
    std::cout << "发送消息：" <<packet << std::endl;
}