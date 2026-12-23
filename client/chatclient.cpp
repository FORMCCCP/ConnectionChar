#include "chatclient.h"
#include <QDebug>
ChatClient::ChatClient() {}

ChatClient::~ChatClient(){
    disconnect();
}

void ChatClient::connectToSever(std::string address, unsigned short port){
    // 连接服务端
    disconnect();
    m_context.restart();
    m_stopping = false;

    asio::post(m_context, [this, address = std::move(address), port]{
        if(m_stopping) return;

        asio::error_code error;
        const auto ip = asio::ip::make_address(address, error);
        if(error || port == 0) {return;}

        m_connection = std::make_shared<TcpConnection>(m_context);

        // 连接计时器：超时说明客户端没有找到对于地址端口的服务端
        m_connectionTimer.expires_after(std::chrono::seconds(5));
        m_connectionTimer.async_wait([this](asio::error_code error){
            if(!error)qDebug()<<"连接失败：服务器超时";
        });

        m_connection->socket().async_connect(asio::ip::tcp::endpoint{ip, port}, [this](asio::error_code error){
            if(error) qDebug()<<"连接失败：无法连接服务器";   // 找到服务端，但无法连接，error为空。
            m_connectionTimer.cancel(); // 取消计时器

            m_connectionTimer.expires_after(std::chrono::seconds(8));
            m_connectionTimer.async_wait([this](asio::error_code error){
                if(!error)
                qDebug()<< "连接失败：服务器未就绪或响应超时";  // 服务器没有返回确认消息，无法确认通信可以正常使用
            });

            // 启动读循环
            m_connection->start([this](Packet packet){
                qDebug()<<"启动读循环";
                if(!m_serverConnected){
                    // 尝试连接服务端，连接成功返回ready消息
                    if(packet.type != "ready") {return;}
                    m_connectionTimer.cancel();
                    qDebug()<<"服务器已就绪";
                    m_serverConnected = true;
                }
            });
        });
    });


    // 网络部分放在后台线程
    m_workThread = std::thread([this]{m_context.run();});
}

void ChatClient::disconnect(){
    // 停止接收新任务
    m_context.stop();

    // 唤醒所有阻塞的线程
    if (m_workThread.joinable()) {
        m_workThread.join(); // 等待线程安全退出
    }

    // 销毁连接
    m_connection.reset();
}

bool ChatClient::sendText(const std::string& text){
    std::lock_guard lock(m_submissionMutex);
    Packet p{"","","","","","",text};// 打包消息
    enqueue(p);// 推入发送队列
    return true;
}

void ChatClient::enqueue(Packet packet){
    asio::post(m_context, [this, packet = std::move(packet)](){
        if(m_connection){
            m_connection->send(packet);
        }
    });
}