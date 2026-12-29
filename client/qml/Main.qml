import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    Component.onCompleted: {
        chat.retryConnection()
    }

    StackLayout{
        id: stackLayoutId
        anchors.fill: parent
        currentIndex: chat.accountId === "" ? 0 : 1


        LoginPage{
            id:login
            chatQML: chat
        }

        HomePage{
            id:home
            chatQML: chat
        }
    }
}
