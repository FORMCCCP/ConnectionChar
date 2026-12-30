#pragma once
#include <memory>
#include <string>
#include <unordered_map>

class Session;

// 按账号管理在线会话，只有业务线程读写在线列表
class SessionManager{
public:
    // 将账号绑定到当前会话，同一账号再次登录时替换旧会话
    void bind(const std::string& id, const std::shared_ptr<Session>& session);

    // 只有账号仍绑定到该会话时才移除，避免旧连接断开时误删新连接
    void remove(const std::shared_ptr<Session>& session);

    // 按账号查找在线会话，用户不在线时返回空指针
    std::shared_ptr<Session> findSession(const std::string& id) const;

private:
    std::unordered_map<std::string, std::weak_ptr<Session>> m_online;   // 账号和对应的会话，每个已登录的账号只能有一个会话
};
