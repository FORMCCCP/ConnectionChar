#include <iostream>

#include "asio.hpp"

#include <functional>
#include "session.h"

int main()
{

    try{
        asio::io_context context;
        asio::ip::tcp::acceptor listener(context);

        listener.open(asio::ip::tcp::v4());
        listener.bind({asio::ip::tcp::v4(), static_cast<unsigned short>(8888)});
        listener.listen();


        std::function<void()> acceptNext;
        acceptNext = [&]{
            listener.async_accept([&](asio::error_code error, asio::ip::tcp::socket socket){
                if(!error){
                    std::cout << "有用户连接" << std::endl;
                    std::make_shared<Session>(std::move(socket))->start();  // 一个共享指针就表示一个设备连接到服务端
                }
                if(listener.is_open()){
                    acceptNext();
                }
            });
        };

        acceptNext();
        std::cout << "服务端启动: ipv4, port 8888" << std::endl;

        context.run();
    }catch(const std::exception& e){
        std::cout << e.what();
        return 1;
    }
}
