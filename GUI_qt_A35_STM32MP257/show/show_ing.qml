import QtQuick 2.12
import QtQuick.Controls 2.12
import "../components"

Item {
    id: root
    width: 1280
    height: 800
    property int success: 0    // 命中数，默认0，可外部赋值
    property int selectedCharacter: -1
    property bool enableVoice: true // 是否启用语音控制

    // 角色信息数据
    property var characterData: {
        1: {
            name: "郭舍人",
            description: "箭无虚发，常能连中数矢，技艺精湛，尤擅高难度投壶。"
        },
        2: {
            name: "林冲", 
            description: "力道万钧，出手迅猛，矢如流星，势不可挡。\n擅长远距离及移动目标投射。"
        },
        3: {
            name: "司马光",
            description: "沉稳老练，讲究策略，出手精准，从容不迫。\n虽不尚技巧，然命中十有八九。"
        }
    }

    // 当前角色信息
    property var currentCharacter: characterData[selectedCharacter] || characterData[1]

    Image {
        source: "../image/0703-board.png"
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
        opacity: 1
    }

    Column {
        id: characterInfoColumn1
        width: 735
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: parent.top
        anchors.topMargin: 100
        spacing: 15

        Text {
            id: _text
            text: qsTr(root.currentCharacter.name)
            font.pixelSize: 40
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            color: "black"
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width
            Text {
                text: qsTr("投壶特点:")
                width:characterInfoColumn1.width
                anchors.top: parent.bottom
                anchors.topMargin: 70
                font.pixelSize: 32
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                color: "black"
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
                padding: 5
            }
            Text {
                text: qsTr(root.currentCharacter.description)
                anchors.top: parent.bottom
                anchors.topMargin: 150
                font.pixelSize: 26
                color: "black"
                wrapMode: Text.WordWrap
                font.bold: true
                width:characterInfoColumn1.width
                horizontalAlignment: Text.AlignHCenter
                lineHeight: 1.2
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }
    }

    Text {
        id: hitRateText1
        text: qsTr("命中率: ") + root.success + "/4"
        font.pixelSize: 60
        color: "black"
        font.bold: true
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: root.height * 0.1
    }

    Connections {
        target: ttyReader
        onMessageReceived: function(msg) {
            if (msg === "ADD_ROBOT") {
                root.success += 1
            } else if (msg === "ADD_PEOPLE") {
                peopleScore += 1
            }
        }
    }

    CustomButton {
        property bool showChatBall: false
        id: speakButton
        width: root.width * 0.25
        height: 112
        text: qsTr("按住说话")
        fontSize: root.height * 0.06
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 48
        onPressed: {
            speakButton.showChatBall = true
            tcpClient.on_press()
        }
        onReleased: {
            speakButton.showChatBall = false
            tcpClient.on_release()
        }
        enabled: root.enableVoice && root.selectedCharacter !== -1
        visible: root.enableVoice
        
        // 圆形聊天球控件
        ChatBall {
            isVisible: speakButton.showChatBall
            id: chatBall
            ballSize: root.height * 0.1
            scaleFrom: 0.8
            scaleTo: 1.0
            anchors.right: parent.left
            anchors.rightMargin: root.width * 0.02
            anchors.verticalCenter: parent.verticalCenter
        }
    }

    // 返回按钮
    CustomButton {
        text: qsTr("返回")
        width: root.width * 0.06
        height: root.height * 0.05
        fontSize: root.height * 0.025
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 20
        onClicked: stackView.pop()
    }
}
