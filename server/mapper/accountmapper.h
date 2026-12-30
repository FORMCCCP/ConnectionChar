#pragma once
#include "sqliteFunctions.h"
#include "account.h"

// 查询账号和保存注册信息
class AccountMapper{
public:
    // 使用服务端已打开的数据库连接，连接由外部关闭
    explicit AccountMapper(sqlite::Database connection);

    // 按账号编号检查用户是否存在
    bool exists(const std::string& id) const;

    // 检查手机号是否已经注册
    bool phoneUsed(const std::string& phone) const;

    // 保存新用户的注册信息，返回包含新账号编号的用户信息
    Account insert(const std::string& phone, const std::string& nickname, const std::string& password);

    // 用账号或手机号和密码验证身份，成功时将用户信息写入 account
    bool authenticate(const std::string& login, const std::string& password, Account& account) const;

private:
    sqlite::Database m_accountConnection;  // 账号数据库连接句柄
};
