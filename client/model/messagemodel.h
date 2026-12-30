#pragma once
#include <QAbstractListModel>
#include "message.h"
#include <vector>

// 聊天窗口显示的消息列表
class MessageModel : public QAbstractListModel{
public:
    enum Role {
        Id = Qt::UserRole + 1,    // 消息编号
        Sender,    // 发送者账号
        Content,    // 消息正文
        Time,    // 消息时间，单位为毫秒
        Status    // 消息状态，对应 MessageStatus 的数值
    };

    // 返回列表中的消息条数
    int rowCount(const QModelIndex& parent = {}) const override;

    // 根据行号和角色读取消息编号、发送者、正文、时间或状态
    QVariant data(const QModelIndex& index, int role) const override;

    // 指定 QML 通过哪些属性名读取这一行的数据
    QHash<int, QByteArray> roleNames() const override;

    // 替换当前会话的消息列表，刷新聊天内容和消息状态
    void setMessages(std::vector<Message> items);

private:
    std::vector<Message> m_messages;
};
