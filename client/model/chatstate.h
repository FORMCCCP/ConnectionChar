#pragma once
#include "account.h"
#include <string>

// 连接服务器和登录账号是两个不同的状态
enum class ConnectionState {
    Disconnected,    // 未连接
    Connecting,      // 正在连接
    Connected,       // 服务端已就绪
    Failed           // 连接失败或意外断线
};

class ChatState{
public:
    ChatState();

    Account m_account;     // 当前登录的账号
    std::string m_peer;    // 正在聊天的对方账号

    // 根据账号编号判断是否已登录，连接成功后仍需要登录
    bool loggedIn() const { return !m_account.id.empty(); }

    // 退出登录或断线时清空当前账号和聊天对象
    void clear(){
        m_account = {};
        m_peer.clear();
    }
};
