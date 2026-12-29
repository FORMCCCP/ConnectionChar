#pragma once
#include "sqliteFunctions.h"
#include "conversation.h"
#include <vector>

// 一个登录账号对应一个本地数据库
class LocalMessageMapper{
public:
    LocalMessageMapper() = default;
    ~LocalMessageMapper();    // 对象销毁时关闭当前账号的数据库


    // 登录成功后按账号编号打开本地库
    void open(const std::string& accountId);
    void close();    // 退出、断线或切换账号时关闭连接，保留聊天记录

    void save(const Message& message);    // 按消息编号保存消息，重复收到时只保留一条

    // 按消息编号查询，找到时写入 message 并返回 true
    bool find(const std::string& id, Message& message) const;

    // 更新消息状态，serverTime 为 0 时保留原来的消息时间
    void update(const std::string& id, MessageStatus status, std::int64_t serverTime = 0);
    bool markPending(const std::string& id);    // 仅将发送中的消息改为待确认，修改成功返回 true

    // 按时间从早到晚读取与指定账号的聊天记录
    std::vector<Message> history(const std::string& peer) const;

    // 按最近消息时间倒序列出会话，统计每个会话的未读数
    std::vector<Conversation> conversations() const;

private:
    sqlite::Database m_database = nullptr;  // 本地数据库连接，没有自动创建
    std::string m_accountId;                // 当前登录账号
};
