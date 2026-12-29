#pragma once
#include "chatclient.h"
#include "chatstate.h"
#include <QObject>
#include <QAbstractItemModel>

// 在 QML 和 C++ 之间传递界面请求和客户端状态
class ChatBridge : public QObject {
    Q_OBJECT
    // 是否连接(已连接/未连接)
    Q_PROPERTY(bool connected READ connected NOTIFY connectionStateChanged)
    // 是否再连接中
    Q_PROPERTY(bool connecting READ connecting NOTIFY connectionStateChanged)
    // 当前连接状态文字描述(已连接/未连接/连接中/连接失败)
    Q_PROPERTY(QString connectionStatus READ connectionStatus NOTIFY connectionStateChanged)
    // 账号id
    Q_PROPERTY(QString accountId READ accountId NOTIFY stateChanged)
    // 账号昵称
    Q_PROPERTY(QString nickname READ nickname NOTIFY stateChanged)
    // 当前会话好友的id
    Q_PROPERTY(QString currentPeer READ currentPeer NOTIFY stateChanged)
    // 提示信息
    Q_PROPERTY(QString notice MEMBER m_notice NOTIFY stateChanged)
    // 私聊消息模型
    Q_PROPERTY(QAbstractItemModel* messages MEMBER m_messages CONSTANT)
    // 左侧会话模型
    Q_PROPERTY(QAbstractItemModel* conversations MEMBER m_conversations CONSTANT)

public:
    // 返回当前账号id，未登录时为空
    QString accountId() const { return QString::fromStdString(m_state.m_account.id); }

    // 返回当前账号的昵称
    QString nickname() const { return QString::fromStdString(m_state.m_account.nickname); }

    // 返回正在聊天的对方账号
    QString currentPeer() const { return QString::fromStdString(m_state.m_peer); }

    // 保存服务器地址和端口，监听连接状态变化
    explicit ChatBridge(const QString& address, unsigned short port, QObject* parent = nullptr);
    ~ChatBridge() override;    // 销毁前取消网络回调

    // 提交文字发送任务，返回 true 只表示已提交，送达需要等回执
    Q_INVOKABLE bool sendMessage(const QString& text);
    Q_INVOKABLE void retryConnection();    // 未连接时尝试连接服务器
    Q_INVOKABLE void disconnectServer();    // 请求断开当前连接

    // 收到服务端就绪消息后返回 true
    bool connected() const { return m_client.connectionState() == ConnectionState::Connected; }

    // 正在建立连接或等待服务端就绪时返回 true
    bool connecting() const { return m_client.connectionState() == ConnectionState::Connecting;}
    QString connectionStatus() const;    // 返回界面显示的连接状态文字


signals:
    void connectionStateChanged();          // 通知qml刷新连接状态
    void stateChanged();                    // 通知qml刷新账号、聊天对象和提示信息
    void registered(const QString& id);     // 注册成功后把新账号编号传给登录页

    // 以下是界面请求信号，需连接到相应的业务处理函数
    //=====================================================================
    void requestCode(const QString& phone);    // 请求注册验证码

    // 提交手机号、验证码、密码，申请注册
    void registerAccount(const QString& phone, const QString& code, const QString& password);

    void login(const QString& id, const QString& password);    // 用账号或手机号发起登录
    void logout();    // 登出当前账号

    void openConversation(const QString& peer);     // 请求打开与指定账号的会话
    void retryMessage(const QString& id);           // 按消息编号请求重发
    void markRead(const QString& id);               // 按消息编号请求标为已读

private:
    QString m_notice;   // 提示信息
    QAbstractItemModel* m_messages = nullptr;
    QAbstractItemModel* m_conversations = nullptr;

    ChatState m_state;    // 保存当前登录账号和聊天对象

    std::string m_address; // 服务端ip地址
    unsigned short m_port; // 服务端端口

    ChatClient m_client; // 管理客户端的网络部分
};
