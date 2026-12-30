#pragma once
#include "localmessagemapper.h"
#include "chatstate.h"
#include "protocol.h"

class ChatClient;

// 处理当前账号的文字私聊
class MessageController{
public:
    // 与界面共用登录状态、本地消息库和网络连接
    MessageController(ChatState& state, LocalMessageMapper& local, ChatClient& client);

    void sync();    // 登录后补收离线消息和回执
    void openConversation(const std::string& peer);    // 选择聊天对象，peer 是对方账号

    // 返回本地保存的消息编号，未能提交时返回空字符串
    std::string sendMessage(const std::string& text);
    void retry(const std::string& id);    // 用原消息编号重发，避免重复保存

    // 发送超时后把仍在发送中的消息改为待确认，修改成功返回 true
    bool timeout(const std::string& id);
    void receive(const Packet& packet);    // 处理收到的私聊消息、发送结果和送达或已读回执
    void markRead(const std::string& id);    // 将收到的消息标为已读并通知服务端

private:
    bool submit(const Message& message);    // 返回网络层是否接受发送任务
    // 本地保存后确认送达，实际查看后确认已读
    void sendReceipt(const std::string& id, MessageStatus status);
    // 原发送方更新本地状态后，确认收到对应的送达或已读回执
    void confirmReceipt(const std::string& id, MessageStatus status);

    ChatState& m_state;
    LocalMessageMapper& m_local;
    ChatClient& m_client;
};
