import QtQuick 2.12
import QtQuick.Controls 2.12
import "components" as MyComp

Item {
    id: root
    width: 1280
    height: 800

    Image {
        id: backgroundImage
        source: "image/0703.png"  // 确保路径和资源正确
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop

    }

    Column {
        id: contentColumn
        anchors.centerIn: parent
        spacing: root.height * 0.05
        width: root.width * 0.3

//        Text {
//            text: qsTr("智承古礼")
//            font.pixelSize: root.height * 0.08
//            font.bold: true
//            color: "#FFFFFF"
//            anchors.horizontalCenter: parent.horizontalCenter
//            horizontalAlignment: Text.AlignHCenter
//        }
        Image {
            id: image
            x: 205
            y: -25
            width: 500
            height: 120
            source: "image/title.png"
            fillMode: Image.PreserveAspectFit
            anchors.horizontalCenter: parent.horizontalCenter
            horizontalAlignment: Text.AlignHCenter
        }

        MyComp.CustomButton {
            width: root.width * 0.25
            height: root.height * 0.14
            text: qsTr("表演模式")
            fontSize: root.height * 0.06
            anchors.horizontalCenter: parent.horizontalCenter
            // onClicked: stackView.push(Qt.resolvedUrl("show/show_main.qml"))
            onClicked: stackView.push(
                    Qt.resolvedUrl("qrc:/difficulty.qml"),
                    { isPkMode: false })
        }

        MyComp.CustomButton {
            width: root.width * 0.25
            height: root.height * 0.14
            text: qsTr("对弈模式")
            fontSize: root.height * 0.06
            anchors.horizontalCenter: parent.horizontalCenter
            // onClicked: stackView.push(Qt.resolvedUrl("pk/pk_main.qml"))
            onClicked: stackView.push(
                    Qt.resolvedUrl("qrc:/difficulty.qml"),
                    { isPkMode: true })
        }

        MyComp.CustomButton {
            property bool showChatBoll: false
            id: speakButton
            width: root.width * 0.25
            height: root.height * 0.14
            text: qsTr("按住说话")
            fontSize: root.height * 0.06
            anchors.horizontalCenter: parent.horizontalCenter
            onPressed: {
                speakButton.showChatBoll=true
                tcpClient.on_press()
            }
            onReleased: {
                speakButton.showChatBoll=false
                tcpClient.on_release()
            }
            
            // 圆形聊天球控件
            MyComp.ChatBall {
                isVisible: speakButton.showChatBoll
                id: chatBall
                ballSize: root.height * 0.1
                scaleFrom:0.8
                scaleTo: 1.0
                anchors.right: parent.left
                anchors.rightMargin: root.width * 0.02
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
}
