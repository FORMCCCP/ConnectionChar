#pragma once
#include "protocol.h"
#include "chatstate.h"

// 负责账号的登录登出注册等功能
class AccountController {
public:
    // 用手机号申请注册验证码
    Packet requestCode(const std::string& phone) const;

    // 把手机号、验证码、密码打包成注册请求
    Packet registerAccount(const std::string& phone, const std::string& code, const std::string& password) const;

    // 使用账号或手机号登录，将登录标识和密码打包
    Packet login(const std::string& id, const std::string& password) const;
    Packet logout() const;    // 组装退出登录请求


    // 处理服务端回复，登录成功时保存账号信息，返回给界面显示的提示
    std::string handle(ChatState& state, const Packet& result) const;
};
