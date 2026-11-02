#include <iostream>

#include <asio.hpp>

#include <functional>
#include "session.h"

int main()
{

    asio::io_context context;
    asio::ip::tcp::acceptor listener(context);

    listener.open(asio::ip::tcp::v4());
    listener.bind({asio::ip::tcp::v4(), static_cast<unsigned short>(8888)});
    listener.listen();

    std::function<void()> acceptNext;
    acceptNext = [&]{
        listener.async_accept([&](asio::error_code error, asio::ip::tcp::socket socket){
            if(!error){
                std::make_shared<Session>(std::move(socket))->start();
            }
            if(listener.is_open()){
                acceptNext();
            }
        });
    };
    acceptNext();
    std::cout << "服务端启动: ipv4, port 8888" << std::endl;

    context.run();
}
