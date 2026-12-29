#pragma once

#include <sqlite3.h>
// #include <stdexcept>
#include <string>
#include <iostream>

namespace sqlite {

// 使用结束后先 sqlite3_finalize(stmt)，再 sqlite3_close(db)。
// 两个是SQLite库定义的结构体类型
using Database = sqlite3*;          // 表示数据库的连接句柄
using Statement = sqlite3_stmt*;    // 表示预编译后的SQL语句句柄


// 统一的错误检查
// 检查SQLite操作是否成功，如果失败抛出异常
inline bool check(int result, Database db) {
    if (result == SQLITE_OK) {  // 每一次操作后会返回int状态码，SQLITE_OK表示执行成功
        return true; // 成功直接退出
    }

    std::cout << sqlite3_errmsg(db);

    return false;
}

// 打开数据库与执行 SQL
// 打开指定路径的数据库；文件不存在时 SQLite 会尝试创建。
inline bool openSqlite(Database& connection, const std::string& path) {
    int result = sqlite3_open(path.c_str(), &connection);// 根据路径打开或创建数据库
    if(!check(result, connection)){
        if(connection != nullptr){
            sqlite3_close_v2(connection);
            connection = nullptr;
        }
        return false;
    }
    return true;
}


// 执行无参数SQL语句
inline bool execute(Database connection, const std::string& sql) {
    // 比如创建表或者查找对应数据这些不需要额外参数的语句
    int result = sqlite3_exec(connection, sql.c_str(), nullptr, nullptr, nullptr);

    return check(result, connection);
}




// 将sql文本编译成sql句柄
inline bool prepare(Statement& statement,Database connection, const std::string& sql) {

    int result = sqlite3_prepare_v2(connection, sql.c_str() ,-1 ,&statement ,nullptr);

    if(check(result, connection)){
        return true;
    } else{
        statement = nullptr;
        return false;
    }
}





// 参数绑定：SQL 参数下标从 1 开始
inline bool bindText(Statement statement, int index, const std::string& text) {
    Database connection = sqlite3_db_handle(statement);

    int result = sqlite3_bind_text64(statement, index, text.c_str(), text.size(), SQLITE_TRANSIENT, SQLITE_UTF8);

    return check(result, connection);
}


// 执行与复用预编译语句
inline bool step(Statement statement) {
    // 将读取行往下继续执行
    // 如果还有行返回true，没有返回false

    int result = sqlite3_step(statement);

    if (result == SQLITE_ROW)  return true;
    if (result == SQLITE_DONE) return false;
    return false;
}


// 重置语句并清除旧参数，以便重新绑定和执行
inline bool reset(Statement statement) {
    Database connection = sqlite3_db_handle(statement);

    int resetResult = sqlite3_reset(statement);
    check(resetResult, connection);

    int clearResult = sqlite3_clear_bindings(statement);
    if(check(clearResult, connection)){
        return true;
    }
    return false;
}


// 读取文本
inline std::string columnText(Statement statement, int column) {
    // 读取unsigned char类型的文本指针
    const unsigned char* text = sqlite3_column_text(statement, column);

    if (text == nullptr) {
        return std::string();
    }

    // std::string需要const char*类型，故进行指针类型转换
    const char* characters = reinterpret_cast<const char*>(text);
    int length = sqlite3_column_bytes(statement, column);

    return std::string(characters, length);
}

}

/*
例子
    建表
    sqlite::execute(database, R"(
    CREATE TABLE IF NOT EXISTS users (
        id    TEXT PRIMARY KEY,
        name  TEXT NOT NULL,
        age   TEXT,
        email TEXT
    );)");

    写入
    sqlite::Statement stmt = nullptr;
    sqlite::prepare(stmt, database,
                    "INSERT INTO users(id, name, age, email) VALUES(?, ?, ?, ?)");
    sqlite::bindText(stmt, 1, "1");
    sqlite::bindText(stmt, 2, "A");
    sqlite::bindText(stmt, 3, "30");
    sqlite::bindText(stmt, 4, "aaa@.Com");

    sqlite::step(stmt);
    sqlite::reset(stmt);

    读出
    sqlite::prepare(stmt, database, "SELECT id, name, age, email FROM users");
    std::string id;
    std::string name;
    std::string age;
    std::string email;
    while(sqlite::step(stmt)){
        id = sqlite::columnText(stmt, 0);
        name = sqlite::columnText(stmt, 1);
        age = sqlite::columnText(stmt, 2);
        email = sqlite::columnText(stmt, 3);
    }


    std::cout << "get : " << id << name << age << email << std::endl;
    sqlite3_finalize(stmt);

*/