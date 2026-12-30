#pragma once
#include "accountmapper.h"
#include "sessionmanager.h"
#include "verificationservice.h"
#include "protocol.h"

// 处理验证码、注册、登录和退出请求
class AccountController{
public:
    // 使用账号数据库和在线会话列表处理账号请求
    AccountController(AccountMapper& users, SessionManager& online) : m_accounts(users), m_sessions(online) {}

    // 根据请求类型选择对应的账号操作
    void handle(const std::shared_ptr<Session>& session, const Packet& request);

private:
    // 校验账号或手机号和密码，成功后将账号绑定到当前会话
    void login(const std::shared_ptr<Session>& session, const Packet& packet);

    // 检查手机号是否已注册，再申请验证码并提示有效时间
    void requestCode(const std::shared_ptr<Session>& session, const Packet& packet);

    // 校验手机号、验证码、昵称和密码，创建账号后作废验证码并返回账号编号
    void registerAccount(const std::shared_ptr<Session>& session, const Packet& packet);

    AccountMapper& m_accounts;
    SessionManager& m_sessions;
    VerificationService m_codes;    // 验证码处理
};
