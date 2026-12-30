#include "sessionmanager.h"
#include "session.h"
#include "protocol.h"
#include <ctime>
#include <iomanip>
#include <iostream>


// 根据账号查在线会话
std::shared_ptr<Session> SessionManager::findSession(const std::string& id)const{
    auto it = m_online.find(id);

    if(it == m_online.end()) return nullptr;

    // 从虚指针变成共享指针
    return it->second.lock();
}

// 移除已登录的在线会话
void SessionManager::remove(const std::shared_ptr<Session>& session){
    const std::string& id = session->accountId();
    // 未登录的不需删除
    if(id.empty()) return;

    // 确认这个账号和这个会话仍对应着
    if(findSession(id) == session){
        m_online.erase(id);

        // 输出账号退出时间
        std::time_t now = std::time(nullptr);

        std::cout << "Account: " << id << " logout time: "<< std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S")<< std::endl;
    }
    // 清除该会话绑定的账号
    session->bindAccount("");
}

// 将账号和该会话绑定
void SessionManager::bind(const std::string& id, const std::shared_ptr<Session>& session){
    if(id.empty()) return;

    // 如果该会话已经绑定了其他账号，清除原账号
    if(!session->accountId().empty() && session->accountId()!= id){
        remove(session);
    }

    // 查找该账号现在是否在其他会话中绑定
    auto oldSession = findSession(id);

    // 绑定账号并更新在线账号表
    session->bindAccount(id);
    m_online[id] = session;

    // 顶号
    if(oldSession && oldSession != session){
        oldSession->bindAccount("");
        std::time_t now = std::time(nullptr);
        std::cout << "Account: " << id<< " forced logout time: "<< std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S")<< std::endl;
        oldSession->send(wire::packet(wire::LoggedOut,{},"账号已在其他设备登录"));
    }
}