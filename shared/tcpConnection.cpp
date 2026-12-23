#include "tcpConnection.h"

// 客户端用法
TcpConnection::TcpConnection(asio::io_context& context)
    : m_socket(context), m_writeTimer(context) {}

// 服务端用法
TcpConnection::TcpConnection(asio::ip::tcp::socket socket)
    : m_socket(std::move(socket)), m_writeTimer(m_socket.get_executor()) {}


void TcpConnection::start(std::function<void(Packet)> onPacket){

    m_onPacket = std::move(onPacket);   // 对读取的数据进行处理的回调(在服务端，把数据写入数据库/ 在客户端，把数据交给bridget + QML显示)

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
    // 读循环
    if(m_closed) return;

    auto selfConnection = this->shared_from_this(); // 获取该类指针
    m_cachePayload.resize(4);

    asio::async_read(m_socket, asio::buffer(m_header), [selfConnection](asio::error_code error, std::size_t){
        if(error || selfConnection->m_closed){
            return;
        }
        const auto size = decodeSize(selfConnection->m_header.data());

        if(size < packetMinSize || size > packetMaxSize){
            return;
        }
        selfConnection->m_cachePayload.assign(size, '\0');

        asio::async_read(selfConnection->m_socket, asio::buffer(selfConnection->m_cachePayload), [selfConnection](asio::error_code error, std::size_t){
            if(error || selfConnection->m_closed) {
                return;
            }
            Packet packet;
            decodePacket(selfConnection->m_cachePayload, packet);   // 解码传来的消息

            auto handler = selfConnection->m_onPacket;
            if(handler) handler(std::move(packet));    // 用回调函数处理数据

            selfConnection->readHeader();
        });
    });
}




void TcpConnection::writeNext(){
    if(m_closed || m_writing || m_pending.empty()) return;

    m_writing = true;

    auto selfConnection = shared_from_this();

    m_writeTimer.expires_after(std::chrono::seconds(2));
    m_writeTimer.async_wait([selfConnection](asio::error_code error){

    });

    asio::async_write(m_socket, asio::buffer(m_pending.front().frame), [selfConnection](asio::error_code error, std::size_t){
        selfConnection->m_writeTimer.cancel();

        auto outgong = std::move(selfConnection->m_pending.front());
        selfConnection->m_pending.pop_front();

        selfConnection->m_writing = false;

        if(error){

        }else{
            selfConnection->writeNext();
        }
    });
}