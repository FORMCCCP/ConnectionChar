#pragma once

#include <memory>
#include <asio.hpp>

#include "tcpConnection.h"

// 每个客户端连接对应一个会话，但是一个会话不代表一个已经登录的用户，同时每个用户只能拥有一个会话
class Session : public std::enable_shared_from_this<Session>{
public:
    // 接管已连接的套接字
    explicit Session(asio::ip::tcp::socket socket);
    asio::ip::tcp::socket& getSocket()const {return m_connect->socket();}


    // 处理请求时同时传入当前会话和收到的数据包
    std::function<void(std::shared_ptr<Session>, Packet)> onRequest;    // 收到请求时调用
    std::function<void(std::shared_ptr<Session>)> onDisconnect;         // 连接断开时调用


    // 读取当前会话绑定的账号，服务端用它确定发送者身份
    const std::string& accountId() const { return m_accountId; }
    // 登录成功后绑定账号，退出登录时传入空字符串
    void bindAccount(std::string id) { m_accountId = std::move(id); }


    // 开始接收数据包，向客户端发送 ready 表示连接就绪
    void start();
    // 把数据包交给网络线程发送
    void send(const Packet& packet);

private:
    // 处理消息
    void handlePacket(const std::shared_ptr<Session>& session, Packet packet);

    std::string m_accountId;    // 账号
    std::shared_ptr<TcpConnection> m_connect = nullptr;   // 处理网络传输
};
