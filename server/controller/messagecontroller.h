#pragma once
#include "protocol.h"
#include "messagemapper.h"
#include "accountmapper.h"
#include "sessionmanager.h"

// 处理私聊消息、离线补发和回执
class MessageController{
public:
    // 使用消息库、账号库和在线会话列表处理私聊请求
    MessageController(MessageMapper& store, AccountMapper& users, SessionManager& online)
        : m_messages(store), m_accounts(users), m_sessions(online) {}


    // 区分发送私聊、同步消息和确认回执等请求
    void handle(const std::shared_ptr<Session>& session, const Packet& request);

private:
    // 从会话获取发送者账号，检查接收者并保存私聊消息
    void sendPrivate(const std::shared_ptr<Session>& session, const Packet& request);

    // 接收者在线时转发消息，离线时等对方同步
    void deliver(const Message& message);

    // 将消息已送达或已读的状态通知发送者
    void notifySender(const Message& message);

    // 按当前登录账号补发未送达的消息和未确认的回执
    void sync(const std::shared_ptr<Session>& session);

    // 核对当前会话是否属于接收方，再处理送达或已读回执
    void handleReceipt(const std::shared_ptr<Session>& session, const Packet& request);

    // 核对当前会话是否属于原发送方，再记录回执确认
    void confirmReceipt(const std::shared_ptr<Session>& session, const Packet& request);

    MessageMapper& m_messages;
    AccountMapper& m_accounts;
    SessionManager& m_sessions;
};
