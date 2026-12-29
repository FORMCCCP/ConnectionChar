#include "chatclient.h"
#include <QDebug>
#include <QString>
#include <chrono>

// 网络部分放在后台线程，启动网络线程
ChatClient::ChatClient()
    : m_thread([this]{
        m_context.run();
    }) {}

ChatClient::~ChatClient(){
    // 投递关闭任务后释放工作守卫，等待所有取消回调执行完毕
    disconnect();
    m_work.reset();
    if(m_thread.joinable())
        m_thread.join();
}


void ChatClient::setConnectionCallback(std::function<void(ConnectionState)> cb){
    // 通过同一执行器设置回调，避免跨线程访问。
    asio::post(m_context, [this, cb = std::move(cb)]() mutable {
        m_callback = std::move(cb);
    });
}

void ChatClient::setPacketCallback(std::function<void(Packet)> cb) {
    // 设置包裹回调函数
    asio::post(m_context, [this, cb = std::move(cb)]() mutable {
        m_packets = std::move(cb);
    });
}



void ChatClient::setState(ConnectionState state){
    // 确定并通知当前连接的状态
    auto old = m_state.exchange(state);
    if(old != state  && m_callback) {
        m_callback(state);
    }
}

void ChatClient::closeConnection(){
    // 清理上一次连接，真正关闭 socket
    ++m_timerGeneration;
    m_timer.cancel();
    auto old = std::move(m_connection);
    if(old) old->close();
}

void ChatClient::fail(std::string error){
    qDebug() << "连接失败：" << QString::fromStdString(error);
    closeConnection();
    setState(ConnectionState::Failed);
}




void ChatClient::armTimeout(ConnectionState expected, int seconds, std::string error){
    // 计时器绑定本次连接，避免旧连接的回调影响新连接。
    auto connection = m_connection;
    auto generation = ++m_timerGeneration;

    m_timer.expires_after(std::chrono::seconds(seconds));   // 启动计时器

    // 确保计时器、连接对象和连接状态均有效
    m_timer.async_wait([this, connection, expected, generation, error = std::move(error)](asio::error_code ec){
        if(!ec && m_connection == connection && m_state == expected && generation == m_timerGeneration){
            fail(error);
        }
    });
}

void ChatClient::connectToServer(std::string address, unsigned short port){
    // 连接服务端

    // 投递到网络线程
    asio::post(m_context, [this, address = std::move(address), port]{
        if(m_state == ConnectionState::Connecting || m_state == ConnectionState::Connected){
            return;
        }
        closeConnection();
        setState(ConnectionState::Connecting);

        asio::error_code ec;
        auto ip = asio::ip::make_address(address, ec);
        if(ec || !port){ fail("地址或端口非法"); return; }
        // 建立处理网络连接和传输的共享指针

        auto connection = std::make_shared<TcpConnection>(m_context);
        m_connection = connection;

        // 连接计时器：限制 TCP 建立连接的等待时间
        armTimeout(ConnectionState::Connecting, 5, "TCP 连接超时");
        connection->socket().async_connect({ip, port}, [this, connection](asio::error_code ec){
            if(m_connection != connection || m_state != ConnectionState::Connecting) return;
            if(ec){
                fail("无法连接服务器: " + ec.message());
                return;
            }

            m_timer.cancel();


            // 重新打开8秒计时器，等待服务器确认消息
            armTimeout(ConnectionState::Connecting, 8, "服务器就绪超时");

            std::weak_ptr<TcpConnection> weak = connection; // 弱指针

            // 启动读循环
            connection->start([this, weak](Packet packet){
                auto current = weak.lock();
                if(!current || m_connection != current) return;

                if(m_state == ConnectionState::Connecting){
                    // 尝试连接服务端，连接成功返回ready消息
                    if(packet.type != "ready"){
                        fail("服务器就绪协议错误");
                        return; }
                    m_timer.cancel();
                    setState(ConnectionState::Connected);
                }
                else if (m_packets) m_packets(std::move(packet));

            }, [this, weak](asio::error_code error){
                auto current = weak.lock();
                if(current && m_connection == current){
                    fail("连接断开: " + error.message());
                }
            });
        });
    });
}


void ChatClient::disconnect(){
    // 仅主线程调用；异步清理，不阻塞界面，也不停止网络上下文。
    asio::post(m_context, [this]{
        closeConnection();
        setState(ConnectionState::Disconnected);
    });
}

bool ChatClient::sendText(const std::string& text){
    return sendPacket(wire::packet(wire::Chat, {}, text));
}


bool ChatClient::sendPacket(Packet packet) {
    if (m_state != ConnectionState::Connected) return false;
    asio::post(m_context, [this, packet = std::move(packet)] {
        if (m_connection && m_state == ConnectionState::Connected)
            m_connection->send(packet);
    });
    return true; // 仅表示已提交，送达由业务回执确认
}
