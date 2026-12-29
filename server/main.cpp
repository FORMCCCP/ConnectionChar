#include <iostream>

#include "chatserver.h"

int main()
{
    sqlite::Database database = nullptr;

    int port = 8888;
    if(port < 1 || port > 65535) throw std::invalid_argument("invalid port");

    if(!sqlite::openSqlite(database, "server.db")){
        return 1;
    }

    ChatServer server(static_cast<unsigned short>(port), database);
    std::cout << "127.0.0.1:" << port << std::endl;

    server.run();

    sqlite3_close(database);
    return 0;
}
