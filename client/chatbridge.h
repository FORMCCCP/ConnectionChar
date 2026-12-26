#pragma once
#include "chatclient.h"
#include "chatstate.h"
#include <QObject>


// 桥，cpp和qml的数据桥
class ChatBridge : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY connectionStateChanged)
    Q_PROPERTY(bool connecting READ connecting NOTIFY connectionStateChanged)
    Q_PROPERTY(QString connectionStatus READ connectionStatus NOTIFY connectionStateChanged)

public:
    explicit ChatBridge(const QString& address, unsigned short port, QObject* parent = nullptr);
    ~ChatBridge() override;


    Q_INVOKABLE bool sendMessage(const QString& text); // 发送文字消息
    Q_INVOKABLE void retryConnection(); // 服务器重连
    Q_INVOKABLE void disconnectServer();// 断开服务器

    bool connected() const { return connectionState() == ConnectionState::Connected; }   // 当前是否是已连接
    bool connecting() const { return connectionState() == ConnectionState::Connecting;}  // 当前是否是连接中
    QString connectionStatus() const;   // 状态的文字描述

    ConnectionState connectionState() const { return m_client.connectionState(); }   // 当前后台的状态

signals:
    void connectionStateChanged();

private:

    ChatState m_state; // 管理登陆账号的部分，同时保存界面状态副本

    std::string m_address; // 服务端ip地址
    unsigned short m_port; // 服务端端口

    ChatClient m_client; // 管理客户端的网络部分
};
