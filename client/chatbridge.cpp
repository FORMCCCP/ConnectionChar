#include "chatbridge.h"

ChatBridge::ChatBridge(const QString& address, unsigned short port, QObject* parent)
    :QObject(parent), m_address(address.toStdString()), m_port(port){}


void ChatBridge::sendMessage(const QString& text){
    const auto content = text.toStdString();
    m_client.sendText(content);
}

void ChatBridge::retryConnection(){
    m_client.connectToSever(m_address, m_port);
}