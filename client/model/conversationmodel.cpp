#include "conversationmodel.h"

// QML 列表使用的字段名
QHash<int, QByteArray> ConversationModel::roleNames() const{
    return {
        {Peer, "peer"},
        {Preview, "preview"},
        {Time, "time"},
        {Unread, "unread"}
    };
}
