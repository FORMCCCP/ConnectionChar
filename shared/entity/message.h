#pragma once
#include <cstdint>
#include <string>


enum class MessageStatus {
    Failed = -1,    // 发送失败
    Pending = 0,    // 待确认，等待服务端结果超时
    Sending = 1,    // 发送中，等待服务端确认
    Sent = 2,       // 已发送，服务端已保存
    Delivered = 3,  // 已送达，接收端已保存
    Read = 4        // 已读，接收者已查看
};


// 一条消息(只含有文字)
struct Message {
    std::string id;         // 消息编号，重试时保持不变
    std::string sender;     // 发送者
    std::string recipient;  // 接收者
    std::string content;    // 正文内容
    std::int64_t time = 0;  // Unix 时间戳，单位为毫秒，收到确认后使用服务端时间
    MessageStatus status = MessageStatus::Sending;  // 消息状态
};
