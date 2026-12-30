#include "chatbridge.h"
#include <QTimer>


ChatBridge::ChatBridge(const QString& address, unsigned short port, QObject* parent)
    : QObject(parent), m_address(address.toStdString()), m_port(port){

    // 通知状态更新的回调函数
    m_client.setConnectionCallback([this](ConnectionState state){
        // 传递到调度器
        asio::post(m_uiContext, [this, state]{
            if(state == ConnectionState::Failed || state == ConnectionState::Disconnected){
                m_accountBusy = false;
                m_state.clear();
                m_notice = "连接已断开";
                m_stateChanged = true;
            }

            if(state==ConnectionState::Connecting){
                m_notice.clear();
                m_stateChanged = true;
            }
            m_connectionChanged = true; // 连接状态有变化
        });
    });

    // 设置处理服务端发来的信息的回调函数
    m_client.setPacketCallback([this](Packet packet){
        if(packet.type != wire::LoginResult && packet.type != wire::LoggedOut) return;

        // 将账号数据的处理交给界面线程
        asio::post(m_uiContext, [this, packet]{
            m_accountBusy = false;
            m_notice = m_accountController.handle(m_state, packet);
            m_stateChanged = true;
        });
    });


    // 计时器，每20毫秒执行一次网络线程到UI主线程的任务
    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]{
        if(m_uiContext.stopped()) m_uiContext.restart();    // 打开调度器
        m_uiContext.poll(); // 执行

        if(m_stateChanged){ // 账号状态改变
            m_stateChanged = false;
            emit stateChanged();
        }

        if(m_connectionChanged){    // 连接状态改变
            m_connectionChanged = false;
            emit connectionStateChanged();
        }
    });

    timer->start(20);
}


ChatBridge::~ChatBridge(){
    m_client.setConnectionCallback({});
    m_client.setPacketCallback({});
}



//=======================================================================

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



// 发送账号相关消息
void ChatBridge::sendAccountRequest(const Packet& packet){
    m_accountBusy = m_client.sendPacket(packet);

    if(m_accountBusy){
        m_notice.clear();
    }else{
        m_notice = "请先连接服务器";
    }

    emit stateChanged();
}




// 登录
void ChatBridge::login(const QString& id, const QString& password){
    if(m_accountBusy || m_state.loggedIn()) return; // 正在登录或正在请求

    // 检查输入内容
    QString loginId = id.trimmed();
    if(loginId.isEmpty() || password.isEmpty()){
        m_notice = "请输入账号和密码";
        emit stateChanged();
        return;
    }

    // 发送登录的请求数据包
    Packet packet = m_accountController.login(loginId.toStdString(), password.toStdString());
    sendAccountRequest(packet);
}
// 登出
void ChatBridge::logout(){
    if(m_accountBusy || !m_state.loggedIn()) return;
    sendAccountRequest(m_accountController.logout());
}

// 接入注册和私聊业务前，只更新提示，不发送请求
void ChatBridge::showUnavailable(const char* text){
    m_notice = text;
    emit stateChanged();
}

void ChatBridge::requestCode(const QString&){
    showUnavailable("验证码功能尚未完成");
}

void ChatBridge::registerAccount(const QString&, const QString&, const QString&, const QString&){
    showUnavailable("注册功能尚未完成");
}

void ChatBridge::openConversation(const QString&){
    showUnavailable("打开会话功能尚未完成");
}

bool ChatBridge::sendMessage(const QString&){
    showUnavailable("发送消息功能尚未完成");
    return false;
}

void ChatBridge::retryMessage(const QString&){
    showUnavailable("消息重发功能尚未完成");
}

void ChatBridge::markRead(const QString&){
    showUnavailable("已读回执功能尚未完成");
}
