#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include <stdexcept>
#include <optional>

/*
协议结构

一条消息的完整二进制布局：

┌────────────┬─────────────────────────────────────────────────────────┐
│ 4B 总长 N   │ payload (N 字节)                                         │
└────────────┴─────────────────────────────────────────────────────────┘
              ┌──────┬────────┬──────┬────────┬──────┬───────┬ ... ┌──────┬────────┐
              │4B len│ field0 │4B len│ field1 │4B len│ field2│     │4B len│ field6 │
              └──────┴────────┴──────┴────────┴──────┴───────┴ ... └──────┴────────┘


由七个带长度前缀的字段拼接成一个完整的消息帧
    类型、消息ID、发送者、接收者、时间、附加信息、正文

七个字段的固定编号：
    field0 = type，field1 = id，field2 = sender，field3 = recipient，
    field4 = time，field5 = metadata，field6 = body。

*/

struct Packet{
    std::string type;       // 消息类型
    std::string id;         // 请求编号或私聊消息编号，回包沿用原编号
    std::string sender;     // 发送者
    std::string recipient;  // 接收者
    std::string time;       // 消息时间
    std::string metadata;    // 附加信息
    std::string body;       // 正文内容
};

inline constexpr std::size_t packetFiledCount = 7;  // 一条消息必须有7个字段
inline constexpr std::size_t packetMinSize = packetFiledCount * 4;  // 一条消息的最小长度(字段都为空，只有7个4字节的长度前缀)
inline constexpr std::uint32_t packetMaxSize = 128 * 1024;  // 一条消息的最大长度：128KB


// 写长度:把长度前缀写入消息中
inline void appendSize(std::string& data, std::uint32_t size){
    // 长度数必须为4字节，也就是二进制的32位

    // 用循环4次的方式，依次把每个8位写入消息
    for(int shift = 24; shift >= 0; shift-=8){
        data.push_back(static_cast<unsigned char>((size >> shift) & 0xff));
    }
}

// 读长度:把长度从char类型重新还原成uint32_y类型
inline std::uint32_t decodeSize(const char* data){
    // 传入的data只取前4个字节
    std::uint32_t size = 0;
    for(int i = 0; i<4; ++i){
        size = (size << 8) | static_cast<unsigned char>(data[i]);
    }
    return size;
}

// 拼接字段：将已经准备好的七个字段计算各自的长度前缀并将其拼接在一起
inline std::string packFields(const std::vector<std::string>& fields){
    std::string result;
    for(const auto& field : fields){
        // 添加长度前缀
        appendSize(result, static_cast<std::uint32_t>(field.size()));
        result += field;
    }
    return result;
}

// 拆解字段：把包好的消息拆成 count 个字段
inline std::vector<std::string> unpackFields(const std::string& data, std::size_t count){
    std::vector<std::string> result;
    std::size_t offset = 0; // 偏移量,下一个尚未读取的字节位置

    while(result.size() < count){
        if(data.size() - offset < 4) throw std::runtime_error("消息不完全"); // 剩余量小于4，说明剩下的甚至都不是一个完整的长度前缀
        const auto size = decodeSize(data.data() + offset); // 读长度
        offset += 4;
        if(size > data.size() - offset) throw std::runtime_error("消息不完全");  // 剩余量小于将提取的长度，说明这个字段不符合长度前缀，消息有问题
        result.push_back(data.substr(offset, size));    // 提取字符串
        offset += size;
    }
    if(offset != data.size()) throw std::runtime_error("消息格式错误");   // 最后比较读取的长度和原消息长度是否一致，对不上说明发来的消息格式有误，有部分长度没有被前缀记录
    return result;
}

// 编码：把准备好的七个字段打包成完整的网络帧
inline std::string encodePacket(const Packet& packet){
    std::string payload;// 帧体，不含长度前缀的所有字段

    std::vector<std::string> fields;
    fields.push_back(packet.type);
    fields.push_back(packet.id);
    fields.push_back(packet.sender);
    fields.push_back(packet.recipient);
    fields.push_back(packet.time);
    fields.push_back(packet.metadata);
    fields.push_back(packet.body);

    payload = packFields(fields);
    fields.clear();

    if(payload.size() > packetMaxSize) return{};

    std::string frame;

    appendSize(frame, static_cast<std::uint32_t>(payload.size()));
    frame += payload;
    return frame;
}

// 解码：把完好的消息（不含最外层的长度前缀）拆成各个完整的字段
inline bool decodePacket(const std::string& payload, Packet& packet){
    if(payload.size() < packetMinSize || payload.size() > packetMaxSize) return false;  // 大小限制

    const std::array<std::string*, packetFiledCount> fields{
            &packet.type, &packet.id, &packet.sender, &packet.recipient,
            &packet.time, &packet.metadata, &packet.body};  // 获取空包的指针，用于赋值字段

    try{
        std::vector<std::string> result = unpackFields(payload, packetFiledCount);   // 拆包
        int i = 0;
        for(auto& field : fields){
            *field = result[i]; // 赋值
            i++;
        }
    }catch(const std::exception& e){
        return false;
    }
    return true;
}


// 未使用的字段留空，账号和消息编号都用字符串
// 账号请求的 id 可以留空，结果包沿用请求 id，metadata 为 ok 或 error，失败时 body 写原因
// ready 只表示服务端就绪，不代表登录成功
// request_code 的 body 为手机号，code_result 成功时 body 为包含有效时间的提示
// register 的 body 用 packFields 依次存放手机号、验证码、昵称、密码
// register_result 成功时 sender 为新账号编号，body 为提示，不自动登录
// login 的 body 用 packFields 依次存放账号或手机号、密码
// login_result 成功时 sender 为账号编号，recipient 为手机号，body 为昵称
// logout 无需正文，logged_out 的 body 为退出或顶号提示

// 私聊及回执的 id 始终为原消息编号，由发送端生成 UUID，超时重试沿用原编号
// private_message 请求用 recipient 指定对方账号，body 放文字，服务端从会话取得 sender
// 服务端转发时补全 sender 和 time，time 为首次保存时的 Unix 毫秒时间戳，用十进制字符串表示
// message_ack 保存成功时 metadata 为 ok 并返回 time，拒绝时 metadata 为 error，body 写原因
// message_delivered 和 message_read 由接收方带 id 发送，服务端核对身份后转发给原发送方
// receipt_ack 由原发送方带 id 确认，metadata 填 message_delivered 或 message_read
// sync_messages 无需正文，按登录账号补发原消息和未确认的回执，沿用原类型和编号
namespace wire {
inline constexpr auto Ready = "ready";                      // 服务端准备好，客户端可以连接
inline constexpr auto Code = "request_code";                // 请求验证码
inline constexpr auto CodeResult = "code_result";           // 返回验证码申请结果
inline constexpr auto Register = "register";                // 注册请求
inline constexpr auto RegisterResult = "register_result";   // 返回注册结果
inline constexpr auto Login = "login";                      // 请求登录
inline constexpr auto LoginResult = "login_result";         // 返回登录结果
inline constexpr auto Logout = "logout";                    // 登出
inline constexpr auto LoggedOut = "logged_out";             // 返回登出结果
inline constexpr auto Chat = "private_message";             // 私聊消息
inline constexpr auto Ack = "message_ack";                  // 服务端返回消息保存结果
inline constexpr auto Delivered = "message_delivered";      // 消息已送达
inline constexpr auto Read = "message_read";                // 消息已被读
inline constexpr auto ReceiptAck = "receipt_ack";           // 确认收到送达和已读回执
inline constexpr auto Sync = "sync_messages";               // 请求同步离线消息和回执

// 用于附加信息
inline constexpr auto Error = "error";                      // 操作失败
inline constexpr auto Ok = "ok";                            // 操作成功

inline constexpr std::size_t maxTextBytes = 8152;       // 文字消息的最大值


// 创建数据包辅助函数
inline Packet packet(std::string type, std::string id = {}, std::string body = {}, std::optional<bool> okError = std::nullopt) {
    Packet p;
    p.type = type;
    p.id = id;
    p.body = body;

    if(okError.has_value()){
        if(okError.value()){
            p.metadata = wire::Ok;
        }else{
            p.metadata = wire::Error;
        }
    }

    return p;
}
}
