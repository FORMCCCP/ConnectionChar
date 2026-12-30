#include "chatserver.h"
#include "session.h"
#include <iostream>
#include <ctime>
#include <iomanip>

ChatServer::ChatServer(unsigned short port, sqlite::Database database) :
    m_accounts(database),
    m_messages(database),
    m_accountController(m_accounts, m_sessions),
    m_messageController(m_messages, m_accounts, m_sessions){
}



void ChatServer::run(){
    // 启动服务端
    try{
        asio::ip::tcp::acceptor m_listener(m_context);

        m_listener.open(asio::ip::tcp::v4());
        m_listener.bind({asio::ip::tcp::v4(), static_cast<unsigned short>(8888)});
        m_listener.listen();

        acceptNext(m_listener); // 进入监听循环
        std::cout << "Server start: ipv4, port 8888" << std::endl;

        m_context.run();
    }catch(const std::exception& error){
        std::cerr << error.what() << std::endl;
    }
}

void ChatServer::acceptNext(asio::ip::tcp::acceptor& listener){
    // 监听客户端连接
    listener.async_accept([&](asio::error_code error, asio::ip::tcp::socket socket){
        if(!error){
            startSession(socket);   // 打开一个会话
        }
        if(listener.is_open()){
            acceptNext(listener);
        }
    });
}

void ChatServer::startSession(asio::ip::tcp::socket& socket){
    // 打开会话
    std::time_t now = std::time(nullptr);
    asio::ip::tcp::endpoint endpoint = socket.remote_endpoint();
    std::cout << "TCP: Get a connection from: "<< endpoint.address().to_string() << " : "<< endpoint.port();
    std::cout << ". Created new session for it. Time: "<< std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S") << std::endl;
    auto session = std::make_shared<Session>(std::move(socket));  // 一个共享指针就表示一个设备连接到服务端

    // 收到客户端请求时进行处理
    session->onRequest = [this](std::shared_ptr<Session> session, Packet packet){
        dispatch(session, packet);
    };

    // 客户端断开连接时移除在线账号
    session->onDisconnect = [this, endpoint](std::shared_ptr<Session> session){
        std::time_t now = std::time(nullptr);
        std::cout << "TCP: connection has unconnected: "<< endpoint.address().to_string() << " : "<< endpoint.port() << ". Time: "<< std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S")<<std::endl;
        m_sessions.remove(session);
    };

    session->start();
}

// 获取消息，根据消息类型分发给处理相关操作的控制器或管理器类，进行处理
void ChatServer::dispatch(const std::shared_ptr<Session>& session, const Packet& request){
    if(request.type == wire::Login || request.type == wire::Logout){
        m_accountController.handle(session, request);
    }


    // 具体的操作。。。。。。。
}