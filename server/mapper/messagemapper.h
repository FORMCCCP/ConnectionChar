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

    // 新消息写入成功或同一消息重试返回 true，编号冲突或写入失败返回 false
    bool save(const Message& message);

    // 接收方补收未送达消息，发送方补收尚未确认的送达和已读回执
    std::vector<Message> pending(const std::string& account) const;

    // 已达到或超过目标状态也算成功，迟到的回执不回退状态
    bool advance(const std::string& id, MessageStatus status);

    // 记录原发送方已确认的最高回执状态，记录失败返回 false
    bool confirmReceipt(const std::string& sender, const std::string& id, MessageStatus status);

private:
    sqlite::Database m_messageConnection;  // 消息数据库连接句柄
};
