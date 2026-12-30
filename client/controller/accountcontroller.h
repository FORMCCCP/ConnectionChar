#pragma once
#include "protocol.h"
#include "chatstate.h"

// 负责账号的登录登出注册等功能
class AccountController {
public:
    // 用手机号申请注册验证码
    Packet requestCode(const std::string& phone) const;

    // 注册字段顺序和 ChatBridge、服务端保持一致
    Packet registerAccount(const std::string& phone, const std::string& code,
                           const std::string& nickname, const std::string& password) const;

    // 使用账号或手机号登录，将登录标识和密码打包
    Packet login(const std::string& id, const std::string& password) const;
    Packet logout() const;    // 组装退出登录请求


    // 返回账号操作提示，只有登录成功才保存账号，注册成功由 ChatBridge 发出 registered 信号
    std::string handle(ChatState& state, const Packet& result) const;
};
