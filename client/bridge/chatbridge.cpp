#include "chatbridge.h"
#include <QMetaObject>


ChatBridge::ChatBridge(const QString& address, unsigned short port, QObject* parent)
    : QObject(parent), m_address(address.toStdString()), m_port(port){

    m_client.setConnectionCallback([this](ConnectionState){
        emit connectionStateChanged();  // 通知连接状态更新的回调函数
    });
}


ChatBridge::~ChatBridge(){
    m_client.setConnectionCallback({});
}


QString ChatBridge::connectionStatus() const {
    // 连接状态的文字描述
    switch(m_client.connectionState()){
    case ConnectionState::Disconnected: return QStringLiteral("未连接");
    case ConnectionState::Connecting: return QStringLiteral("正在连接");
    case ConnectionState::Connected: return QStringLiteral("已连接");
    case ConnectionState::Failed: return QStringLiteral("连接失败");
    }
    return {};
}

bool ChatBridge::sendMessage(const QString& text){
    return m_client.sendText(text.toStdString());
}

void ChatBridge::retryConnection(){
    // 重连/连接服务器
    if(connecting() || connected()) return; // 如果处于连接中或者已经连接，不能再进行连接
    m_client.connectToServer(m_address, m_port);
}

void ChatBridge::disconnectServer(){
    // 断开服务器
    if(m_client.connectionState() == ConnectionState::Disconnected) return;
    m_client.disconnect();
}
