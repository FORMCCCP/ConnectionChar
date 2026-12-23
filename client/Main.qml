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

    Text{
        anchors.bottom: textareaId.top
        anchors.verticalCenter: textareaId
    }

    TextArea{
        id: textareaId
        anchors.centerIn: parent
    }

    Button{
        anchors.top: textareaId.bottom
        anchors.verticalCenter: textareaId
        text: "发送"
        onClicked: {
            if(textareaId.text.length !== 0){
                console.log("发送消息：" + textareaId.text)
                chat.sendMessage(textareaId.text)
                textareaId.clear()
            }
        }
    }


}
