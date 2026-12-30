#pragma once
#include "sqliteFunctions.h"
#include "message.h"
#include <vector>

// 保存私聊消息，记录送达、已读和回执确认状态
class MessageMapper{
public:
    // 使用服务端已打开的数据库连接，连接由外部关闭
    explicit MessageMapper(sqlite::Database connection);

    // 按消息编号查找，找到时写入 message 并返回 true
    bool find(const std::string& id, Message& message) const;

    // 保存一条私聊消息
    void save(const Message& message);

    // 查询需要补发给该账号的消息，以及该账号尚未确认的回执
    std::vector<Message> pending(const std::string& account) const;

    // 更新消息的送达或已读状态，避免迟到的回执使状态倒退
    void advance(const std::string& id, MessageStatus status);

    // 记录发送者已确认的回执状态，避免下次同步时重复补发
    void confirmReceipt(const std::string& sender, const std::string& id, MessageStatus status);

private:
    sqlite::Database m_messageConnection;  // 消息数据库连接句柄
};
