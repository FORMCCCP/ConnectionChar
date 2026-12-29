#pragma once
#include <cstdint>
#include <string>


enum class MessageStatus {
    Failed = -1,    // 发送失败
    Pending = 0,    //
    Sending = 1,    //
    Sent = 2,       //
    Delivered = 3,  //
    Read = 4        //
};


// 一条消息(只含有文字)
struct Message {
    std::string id;         // 消息id
    std::string sender;     // 发送着
    std::string recipient;  // 接收者
    std::string content;    // 正文内容
    std::int64_t time = 0;  // 发送时间
    MessageStatus status = MessageStatus::Sending;  // 消息状态
};
