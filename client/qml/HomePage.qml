import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: root
    required property var chatQML

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 16

        Label {
            text: "欢迎，" + root.chatQML.nickname
            font.pixelSize: 24
            color: "#243751"
        }

        // 显示当前登录账号
        Label {
            text: "账号：" + root.chatQML.accountId
        }

        // 退出登录
        Button {
            Layout.fillWidth: true

            text: root.chatQML.accountBusy
                  ? "正在退出…"
                  : "退出登录"
            enabled: root.chatQML.connected &&
                     !root.chatQML.accountBusy
            onClicked: root.chatQML.logout()
        }
    }
}
