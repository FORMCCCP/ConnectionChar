#pragma once
#include <QAbstractListModel>
#include "conversation.h"
#include <vector>

// 左侧会话列表，显示最后一条消息和未读数
class ConversationModel : public QAbstractListModel{
public:
    enum Role {
        Peer = Qt::UserRole + 1,    // 好友账户
        Preview,                    // 最后一条消息
        Time,                       // 退后一条消息的时间
        Unread };                   // 未读数

    // 返回会话列表的行数
    int rowCount(const QModelIndex& parent = {}) const override;

    // 根据行号和角色读取对方账号、消息预览、时间或未读数
    QVariant data(const QModelIndex& index, int role) const override;

    // 指定 QML 通过哪些属性名读取这一行的数据
    QHash<int, QByteArray> roleNames() const override;

    // 替换整个会话列表，刷新最后一条消息和未读数
    void setConversations(std::vector<Conversation> items);

private:
    std::vector<Conversation> m_conversations;
};
