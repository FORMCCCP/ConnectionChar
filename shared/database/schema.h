#pragma once

// 所需SQL语句
namespace schema {

// 账号表
inline constexpr auto accounts = R"(
CREATE TABLE IF NOT EXISTS accounts(
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    phone TEXT NOT NULL UNIQUE,
    nickname TEXT NOT NULL,
    salt TEXT NOT NULL,
    password_hash TEXT NOT NULL,
    created_at TEXT NOT NULL
);)";

inline constexpr auto initaccount = R"(
INSERT INTO accounts(
    id,
    phone,
    nickname,
    salt,
    password_hash,
    created_at
)
VALUES(
    '100000',
    '18883846620',
    '测试用户',
    'f84dfcf6a0f14b0c185e965d81f24feb',
    'f8bdfd3b408fba42c0ce20baccfe3e135b835a0cd320401052eee55c821fc413',
    datetime('now')
)
)";

// 中转消息表
inline constexpr auto messages = R"(
CREATE TABLE IF NOT EXISTS messages(
    id TEXT PRIMARY KEY,
    sender TEXT NOT NULL,
    recipient TEXT NOT NULL,
    content TEXT NOT NULL,
    time TEXT NOT NULL,
    status TEXT NOT NULL DEFAULT 2,
    receipt_ack TEXT NOT NULL DEFAULT 2
);)";

// 在消息表上建联合索引，涉及接收者、状态、时间
inline constexpr auto messagesInboxIndex = R"(
CREATE INDEX IF NOT EXISTS inbox ON messages(recipient,status,time);
)";

// 在消息表上建联合索引，涉及发送者和时间
inline constexpr auto messagesOutboxIndex = R"(
CREATE INDEX IF NOT EXISTS outbox ON messages(sender,time);
)";

// 当前账号独占这个库，消息编号就是主键
inline constexpr auto localMessages = R"(
CREATE TABLE IF NOT EXISTS local_messages(
    id TEXT NOT NULL,
    sender TEXT NOT NULL,
    recipient TEXT NOT NULL,
    content TEXT NOT NULL,
    time TEXT NOT NULL,
    status TEXT NOT NULL,
    PRIMARY KEY(id)
);)";

// 在消息表内，按time查询/排序
inline constexpr auto localMessagesHistoryIndex = R"(
CREATE INDEX IF NOT EXISTS history ON local_messages(time);
)";

}
