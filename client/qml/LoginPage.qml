import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: loginPage

    required property var chatQML
    property bool registration: false

    function submitLogin(){
        if(!loginButton.enabled) return
        chatQML.login(username.text, password.text)
    }

    Rectangle {
        anchors.centerIn: parent
        width: 440
        height: form.implicitHeight + 48
        color: "white"
        radius: 18
        border.color: "#e3e8f0"
        ColumnLayout {
            id: form
            anchors.fill: parent
            anchors.margins: 24
            spacing: 12
            Label { text: loginPage.registration ? "创建账号" : "欢迎回来"; font.pixelSize: 25; font.bold: true; color: "#243751" }
            Label { text: loginPage.registration ? "注册后登录，即可添加好友开始聊天" : "登录你的账号，与好友开始聊天"; color: "#8a95a6" }

            Item { Layout.preferredHeight: 4 }

            RowLayout {
                Layout.fillWidth: true
                Rectangle {
                    width: 8; height: 8; radius: 4
                    // 根据连接状态显示绿、橙、红三种颜色
                    color: chatQML.connected ? "#25a66e" : chatQML.connecting ? "#d97706" : "#e82121"
                }
                Label {
                    text: chatQML.connectionStatus
                    color: chatQML.connected ? "#25a66e" : chatQML.connecting ? "#d97706" : "#e82121"
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                }
                Button {
                    id: connectButton
                    visible: !chatQML.connected && !chatQML.connecting
                    onClicked: chatQML.retryConnection()

                    background: Rectangle {
                           radius: 9
                           border.color: "#F1F3F6"
                           border.width: 2

                           color: connectButton.down ? "#C7DBFF"
                                : connectButton.hovered ? "#DCE8FF"
                                : "#EDF3FF"
                       }

                    contentItem: Text {
                        text: "重新连接"
                        font: connectButton.font
                        color: connectButton.hovered ? "#214DBA" : "#2855C5"
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }
            }
            TextField {
                id: username;
                placeholderText: "输入用户名或手机号";
                visible: !loginPage.registration
                enabled: !chatQML.accountBusy
                maximumLength: 32;
                Layout.fillWidth: true
                // 按回车切换到密码输入
                onAccepted: if(username.length !== 0)password.forceActiveFocus()
            }
            TextField{
                id: phonenumber
                placeholderText: "输入手机号"
                visible: loginPage.registration
                enabled: !chatQML.accountBusy
                maximumLength: 32;
                Layout.fillWidth: true
                onAccepted: if(phonenumber.length !== 0)password.forceActiveFocus()
            }

            TextField {
                id: password
                placeholderText: "密码"
                echoMode: TextInput.Password
                maximumLength: 128
                Layout.fillWidth: true
                // 按回车登录
                function confirmationFunction(){
                    if(password.length !== 0)confirmation.forceActiveFocus()
                }

                onAccepted: loginPage.registration ? confirmationFunction() : loginPage.submitLogin()
            }
            TextField {
                id: confirmation
                visible: loginPage.registration
                placeholderText: "再次输入密码"
                echoMode: TextInput.Password
                maximumLength: 128
                Layout.fillWidth: true
            }
            RowLayout{
                id:veriificationId
                Layout.fillWidth: true
                spacing: 20
                visible: loginPage.registration
                Label{
                    text:"验证码"
                }
                TextField{
                    id:veriificationField
                    Layout.fillWidth: true
                    placeholderText: "输入验证码"
                }
            }

            Label{
                Layout.fillWidth: true
                text: chatQML.notice
                visible:!loginPage.registration && text !== ""
                color: "#b45309"
                wrapMode: Text.Wrap
            }

            Button {
                id: loginButton
                enabled: chatQML.connected && !loginPage.registration && !chatQML.accountBusy
                highlighted: true
                Layout.fillWidth: true
                hoverEnabled: true

                onClicked: loginPage.submitLogin()

                background: Rectangle {
                       radius: 8
                       border.color: "#2879ae"
                       border.width: 1

                       color: loginButton.down ? "#92c3e5"
                            : loginButton.hovered ? "#e2f2fc"
                            : "#c9e2f3"
                   }

                contentItem: Text {
                    text: loginPage.registration ? "注册" : "登录"
                    font: loginButton.font
                    color: "#243751"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

            }
            RowLayout{

                Text{
                    text:"找回密码"
                    Layout.fillWidth: true
                    color: "#243751"
                    horizontalAlignment: Text.AlignRight
                    MouseArea{
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                    }
                }
                Text{
                    text:"|"
                    font.bold: true
                    color: "#243751"
                }

                Text {
                    text: loginPage.registration ? "返回登陆" : "注册账号"
                    Layout.fillWidth: true
                    enabled: !chatQML.accountBusy
                    color: "#243751"

                    MouseArea{
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {loginPage.registration = !loginPage.registration;
                                    password.clear();
                                    confirmation.clear() }
                    }
                }
            }
        }
    }
}
