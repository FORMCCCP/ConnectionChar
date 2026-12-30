#pragma once
#include "chatclient.h"
#include "chatstate.h"
#include "accountcontroller.h"
#include <QObject>
#include <QAbstractItemModel>

// 在 QML 和 C++ 之间传递界面请求和客户端状态
class ChatBridge : public QObject {
    Q_OBJECT
    // 是否连接(已连接/未连接)
    Q_PROPERTY(bool connected READ connected NOTIFY connectionStateChanged)
    // 是否正在连接
    Q_PROPERTY(bool connecting READ connecting NOTIFY connectionStateChanged)
    // 当前连接状态文字描述(已连接/未连接/连接中/连接失败)
    Q_PROPERTY(QString connectionStatus READ connectionStatus NOTIFY connectionStateChanged)

    // 账号id
    Q_PROPERTY(QString accountId READ accountId NOTIFY stateChanged)
    // 账号昵称
    Q_PROPERTY(QString nickname READ nickname NOTIFY stateChanged)
    // 当前私聊对象的账号
    Q_PROPERTY(QString currentPeer READ currentPeer NOTIFY stateChanged)
    // 提示信息
    Q_PROPERTY(QString notice READ notice NOTIFY stateChanged)
    // 是否正在等待验证码、注册、登录或退出结果
    Q_PROPERTY(bool accountBusy READ accountBusy  NOTIFY stateChanged)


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
    // 返回提示信息
    QString notice()const{return QString::fromStdString(m_notice);}
    // 返回账号请求是否等待中
    bool accountBusy()const{return m_accountBusy;}


    // 保存服务器地址和端口，监听连接状态变化
    explicit ChatBridge(const QString& address, unsigned short port, QObject* parent = nullptr);
    ~ChatBridge() override;    // 销毁前取消网络回调

    Q_INVOKABLE void retryConnection();    // 未连接时尝试连接服务器
    Q_INVOKABLE void disconnectServer();    // 请求断开当前连接

    // 收到服务端就绪消息后返回 true
    bool connected() const { return m_client.connectionState() == ConnectionState::Connected; }

    // 正在建立连接或等待服务端就绪时返回 true
    bool connecting() const { return m_client.connectionState() == ConnectionState::Connecting;}
    QString connectionStatus() const;    // 返回界面显示的连接状态文字


    // 账号操作，验证码和注册结果的提示通过 notice 显示
    Q_INVOKABLE void requestCode(const QString& phone);
    Q_INVOKABLE void registerAccount(const QString& phone, const QString& code,
                                     const QString& nickname, const QString& password);
    Q_INVOKABLE void login(const QString& id, const QString& password);
    Q_INVOKABLE void logout();

    // 直接按对方账号打开私聊
    Q_INVOKABLE void openConversation(const QString& peer);
    // 提交成功才清空输入框，最终状态由消息列表显示
    Q_INVOKABLE bool sendMessage(const QString& text);
    Q_INVOKABLE void retryMessage(const QString& id);    // 使用原消息编号重试
    Q_INVOKABLE void markRead(const QString& id);        // 只确认实际查看过的消息

signals:
    void registered(const QString& id);    // 注册成功后把新账号编号传给登录页
    void connectionStateChanged();          // 通知qml刷新连接状态
    void stateChanged();                    // 通知qml刷新账号、聊天对象和提示信息

private:
    void sendAccountRequest(const Packet& packet);    // 向服务端发送账号操作请求
    void showUnavailable(const char* text);           // 功能接入前显示临时提示

//=============================================================================
    asio::io_context m_uiContext;
    // 主线程和网络线程的调度器，主要负责把网络线程给予的任务在主线程中执行


    std::string m_notice;   // 提示信息
    bool m_accountBusy = false; // 是否在等待服务端对账号的操作
    bool m_stateChanged = false;
    bool m_connectionChanged = false;

    QAbstractItemModel* m_messages = nullptr;
    QAbstractItemModel* m_conversations = nullptr;

    ChatState m_state;    // 保存当前登录账号和聊天对象
    AccountController m_accountController; // 账号控制器

    std::string m_address; // 服务端ip地址
    unsigned short m_port; // 服务端端口

    ChatClient m_client; // 管理客户端的网络部分
};
