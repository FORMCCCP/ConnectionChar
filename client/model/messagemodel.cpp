#include "messagemodel.h"

// QML 列表使用的字段名
QHash<int, QByteArray> MessageModel::roleNames() const{
    return {
        {Id, "messageId"},
        {Sender, "sender"},
        {Content, "content"},
        {Time, "time"},
        {Status, "status"}
    };
}
