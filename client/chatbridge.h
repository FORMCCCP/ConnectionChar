#pragma once

#include "chatclient.h"
#include "chatstate.h"
#include <QObject>

class ChatBridge : public QObject
{
    Q_OBJECT
public:
    explicit ChatBridge(const QString& address, unsigned short port, QObject* parent = nullptr);


    Q_INVOKABLE void sendMessage(const QString& text);
    Q_INVOKABLE void retryConnection();


private:
    ChatClient m_client;
    ChatState m_state;
    std::string m_address;
    unsigned short m_port;
};


