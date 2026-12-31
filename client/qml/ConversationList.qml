import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


// 左边会话列表
Item {
    Rectangle{
        id: panel
        required property var chatQML
        color: "white"

        // 信号连接
        Connections{
            target: panel.chatQML
        }

        ColumnLayout{
            anchors.fill: parent
            spacing: 10
            Label{
                text: "会话"
                font.pixelSize: 19
                color: "#1f3050"
                Layout.leftMargin: 18
                Layout.topMargin: 20
            }
            TextField{
                id: peerInput
                Layout.fillWidth: true
                Layout.preferredHeight: 38
                placeholderText: "输入账号或昵称"
                maximumLength: 19
            }
            // 会话展示
            ListView{
                id:list
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip:true
                spacing: 2
            }
        }
    }

}
