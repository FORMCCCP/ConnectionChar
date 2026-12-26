#pragma once
#include <vector>
#include <string>
// 连接状态统一定义在已有头文件中，不再新增 connectionstate.h。
enum class ConnectionState {
    Disconnected,  // 未连接
    Connecting,    // 正在建立 TCP 连接
    Connected,     // 服务端已就绪
    Failed         // 连接失败或意外断线
};

class ChatState {
public:
    ChatState();

    std::vector<std::string> m_historys;    // 消息记录



};
