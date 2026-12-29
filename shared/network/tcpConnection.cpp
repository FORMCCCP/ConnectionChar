#include "tcpConnection.h"

// 客户端用法
TcpConnection::TcpConnection(asio::io_context& context)
    : m_socket(context), m_writeTimer(context) {}

// 服务端用法
TcpConnection::TcpConnection(asio::ip::tcp::socket socket)
    : m_socket(std::move(socket)), m_writeTimer(m_socket.get_executor()) {}


void TcpConnection::start(std::function<void(Packet)> onPacket,
                          std::function<void(asio::error_code)> onError){
    if(m_closed) return;

    m_onError = std::move(onError); // 保存连接错误回调
    m_onPacket = std::move(onPacket);   // 对读取的数据进行处理的回调(在服务端，把数据写入数据库.在客户端，把数据交给bridget 和 QML显示)

    readHeader();   // 启动读循环
}

void TcpConnection::send(const Packet& packet){
    // 发送消息

    // 把完整的包组成二进制帧
    auto frame = encodePacket(packet);

    if(m_closed || frame.empty()){
        return;
    }

    m_pending.push_back({std::move(frame)});

    if(!m_writing) writeNext();
}


void TcpConnection::readHeader(){
    // 读消息循环
    if(m_closed) return;

    auto selfConnection = this->shared_from_this(); // 获取该类指针

    // 异步读消息，先读消息的头部，然后根据大小拆分消息正文
    asio::async_read(m_socket, asio::buffer(m_header), [selfConnection](asio::error_code error, std::size_t){
        if(selfConnection->m_closed) return;
        if(error){
            selfConnection->fail(error); // 读头部失败，关闭连接并通知上层
            return;
        }
        const auto size = decodeSize(selfConnection->m_header.data());

        if(size < packetMinSize || size > packetMaxSize){
            selfConnection->fail(asio::error::invalid_argument); // 非法包长度
            return;
        }
        selfConnection->m_cachePayload.assign(size, '\0');

        asio::async_read(selfConnection->m_socket, asio::buffer(selfConnection->m_cachePayload), [selfConnection](asio::error_code error, std::size_t){
            if(selfConnection->m_closed) return;
            if(error) {
                selfConnection->fail(error); // 读取正文失败
                return;
            }
            Packet packet;
            if (!decodePacket(selfConnection->m_cachePayload, packet)) {
                selfConnection->fail(asio::error::invalid_argument);
                return;
            }

            auto handler = selfConnection->m_onPacket;
            if(handler) handler(std::move(packet));    // 用回调函数处理数据

            selfConnection->readHeader();
        });
    });
}


void TcpConnection::writeNext(){
    // 写下一帧
    if(m_closed || m_writing || m_pending.empty()) return;
    m_writing = true;   // 正在写状态

    auto selfConnection = shared_from_this();

    // 保留原有队列结构，独立持有正在发送的帧，避免关闭连接时缓冲区失效
    auto outgoing = std::make_shared<Outgoing>(std::move(m_pending.front()));
    m_pending.pop_front();
    m_activeFrame = outgoing;


    m_writeTimer.expires_after(std::chrono::seconds(2));
    m_writeTimer.async_wait([selfConnection, outgoing](asio::error_code error){
        // 仅处理当前发送帧的超时，忽略已取消或过期的回调
        if(!error && !selfConnection->m_closed && selfConnection->m_activeFrame == outgoing)
            selfConnection->fail(asio::error::timed_out);
    });

    // 异步写入
    asio::async_write(m_socket, asio::buffer(outgoing->frame), [selfConnection, outgoing](asio::error_code error, std::size_t){
        if(selfConnection->m_closed) return;

        selfConnection->m_writeTimer.cancel();  // 取消倒计时
        selfConnection->m_activeFrame.reset();  // 重置指针，无论消息是否发送成功
        selfConnection->m_writing = false;      // 正在写状态结束

        if(error){
            selfConnection->fail(error); // 写入失败，通知上层
        }else{
            selfConnection->writeNext();    // 进入下一步等待写入
        }
    });
}


// 主动关闭连接，取消计时器和未完成的网络操作
void TcpConnection::close(){
    if(m_closed) return;
    m_closed = true;
    asio::error_code ignored;
    m_writeTimer.cancel();
    m_socket.cancel(ignored);
    m_socket.shutdown(asio::ip::tcp::socket::shutdown_both, ignored);
    m_socket.close(ignored);
    m_pending.clear();
    m_activeFrame.reset(); // 异步回调仍持有正在发送的帧
    m_writing = false;
    m_onPacket = {};
    m_onError = {};
}

// 统一处理网络错误，先保存回调再关闭连接
void TcpConnection::fail(asio::error_code error){
    if(m_closed) return;
    auto handler = std::move(m_onError);
    close();
    if(handler) handler(error);
}
