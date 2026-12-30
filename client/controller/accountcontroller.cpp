#include "accountcontroller.h"

// 将账号密码打包成登录请求
Packet AccountController::login(const std::string& id, const std::string& password)const{
    std::string body = packFields({id, password});
    return wire::packet(wire::Login, {}, body);
}

// 退出登录请求
Packet AccountController::logout()const{
    return wire::packet(wire::Logout);
}


// 处理服务端返回的账号相关数据包
std::string AccountController::handle(ChatState& state, const Packet& result)const{
    // 退出登录
    if(result.type == wire::LoggedOut){
        state.clear();
        return result.body;
    }

    // 判断是否是登录包
    if(result.type != wire::LoginResult) return{};

    // 登陆失败
    if(result.metadata == wire::Error){
        return result.body;
    }

    // 检查登录是否有效
    if(result.metadata != wire::Ok || result.sender.empty()){
        return "登录结果格式错误";
    }

    // 保存当前信息
    state.clear();
    state.m_account.id = result.sender;
    state.m_account.phone = result.recipient;
    state.m_account.nickname = result.body;

    return "登录成功";
 }