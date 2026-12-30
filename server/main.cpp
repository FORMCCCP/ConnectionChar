#include <iostream>

#include "chatserver.h"
#include "schema.h"

int main()
{
    sqlite::Database database = nullptr;

    int port = 8888;
    if(port < 1 || port > 65535) throw std::invalid_argument("invalid port");

    if(!sqlite::openSqlite(database, "server.db")){
        return 1;
    }

    // 建账号表
    if(!sqlite::execute(database, schema::accounts)){
        sqlite3_close(database);
        return 1;
    }
    sqlite::execute(database, schema::initaccount);

    std::cout<< "creat test accounter\n account:100000 \n phone:18883846620 \n password:ChatTest_123" << std::endl;

    ChatServer server(static_cast<unsigned short>(port), database);
    std::cout << "127.0.0.1:" << port << std::endl;

    server.run();

    sqlite3_close(database);
    return 0;
}
