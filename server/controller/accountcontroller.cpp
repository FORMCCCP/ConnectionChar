#include "accountcontroller.h"
#include "session.h"
#include <stdexcept>
#include <vector>
#include <ctime>
#include <iomanip>

void AccountController::handle(const std::shared_ptr<Session>& session,const Packet& request){
    // 账号相关请求处理

    // 登出请求
    if(request.type == wire::Logout){
        m_sessions.remove(session);
        session->send(wire::packet(wire::LoggedOut, request.id, "已退出登录"));
        return;
    }
    // 登录请求
    if(request.type == wire::Login){
        login(session, request);
    }
}





// 处理登录请求
void AccountController::login(const std::shared_ptr<Session>& session, const Packet& packet){
    // 当前会话是否已经连接登录
    if(!session->accountId().empty()){
        session->send(wire::packet(wire::LoginResult, packet.id,"请先退出当前账号", false));
        return;
    }

    std::vector<std::string> accountPassword;

    try{
        // 拆包获取传入的账号和密码
        accountPassword = unpackFields(packet.body, 2);
    }catch(const std::runtime_error&){
        session->send(wire::packet(wire::LoginResult, packet.id, "登录格式错误", false));
        return;
    }

    Account account;
    // 查找账号并校验密码
    if(!m_accounts.authenticate(accountPassword[0], accountPassword[1], account)){
        session->send(wire::packet(wire::LoginResult, packet.id, "账号或密码错误", false));
        return;
    }

    // 登录成功，绑定账号
    m_sessions.bind(account.id, session);
    Packet reply = wire::packet(wire::LoginResult, packet.id, account.nickname, true);

    reply.sender = account.id;
    reply.recipient = account.phone;

    // 获取当前系统时间
    std::time_t now = std::time(nullptr);

    // 输出账号登录信息
    std::cout << "Account: " << account.id<< " Login time: "<< std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S")<< std::endl;

    session->send(reply);
}