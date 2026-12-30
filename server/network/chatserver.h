#pragma once
#include <asio.hpp>
#include "sqliteFunctions.h"
#include "accountcontroller.h"
#include "messagecontroller.h"

// 管理客户端连接，按请求类型分发数据包
class ChatServer{
public:
    // 用数据库连接初始化账号和消息模块，当前 run 固定监听 8888 端口
    ChatServer(unsigned short port, sqlite::Database database);

    // 开始监听客户端连接，运行网络事件循环
    void run();

private:
    // 等待下一个客户端连接
    void acceptNext(asio::ip::tcp::acceptor& listener);
    // 为新连接创建会话，设置请求和断开连接的回调
    void startSession(asio::ip::tcp::socket& socket);

    // 根据消息类型把请求交给对应控制器
    void dispatch(const std::shared_ptr<Session>& session, const Packet& request);

    SessionManager m_sessions;  // 会话管理，管理多个会话，一个会话表示一次连接

    AccountMapper m_accounts;   // 账号数据，管理已经登录的用户账号
    MessageMapper m_messages;   // 消息数据

    AccountController m_accountController;  // 处理账号相关操作
    MessageController m_messageController;  // 处理消息相关操作

    asio::io_context m_context; // 网络核心上下文
};
