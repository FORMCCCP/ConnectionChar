#pragma once
#include "message.h"

// 会话列表对象
struct Conversation {
    std::string peerId;     // 账号id
    Message lastMessage;    // 最后一条消息
    int unreadCount = 0;    // 未读数
};
