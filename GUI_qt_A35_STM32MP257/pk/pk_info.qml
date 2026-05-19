import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.2
import "../components"

Item {
    id: root
    width: 1280
    height: 800
    property int selectedCharacter: -1
    property string selectedCharacterName: "林冲"
    property string pageType: "easy" // 默认页面类型

    Component.onCompleted: selectedCharacter = -1

    Image {
        source: "../image/0703.png"  // 确保路径和资源正确
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
    }
    Column {
        anchors.centerIn: parent
        width: parent.width * 0.85
        spacing: 30

        Column {
            width: parent.width
            spacing: 8
            anchors.horizontalCenter: parent.horizontalCenter

            Text {
                text: qsTr("【规则】双方各有四支箭。请先选择挑战人物，然后点击“开始比赛”。")
                font.pixelSize: 20; color: "#000000"
                font.bold: true
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                width: parent.width
            }
            Text {
                text: qsTr("【计分】按顺序投中分别获得10、20、30、40分，未投中不计分。")
                font.pixelSize: 20; color: "#000000"
                font.bold: true
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                width: parent.width
            }
            Text {
                text: qsTr("【胜负】双方轮流投箭，满分100分，最终得分高者获胜。")
                font.pixelSize: 20; color: "#000000"
                font.bold: true
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                width: parent.width
            }
        }

        Text {
            text: qsTr("请选择你要挑战的人物")
            font.pixelSize: 28
            color: "#000000"
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 60
            Repeater {
                Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                Layout.fillWidth: true
                anchors.horizontalCenter: parent.horizontalCenter
                model: [
                    { name: "郭舍人", image: "../image/guosheren.jpg", id: 1 },
                    { name: "林冲", image: "../image/linchong.jpg", id: 2 },
                    { name: "司马光", image: "../image/simaguang.jpg", id: 3 }
                ]

                delegate: Column {
                    spacing: 20

                    Rectangle {
                        id: imageContainer
                        width: 220; height: 220
                        radius: 15
                        clip: true
                        border.width: root.selectedCharacter === modelData.id ? 4 : 0
                        border.color: "yellow"
                        Image {
                            anchors.fill: parent
                            source: modelData.image
                            fillMode: Image.PreserveAspectCrop
                        }
                    }

                    CheckButton {
                        text: modelData.name
                        width: imageContainer.width; height: 50
                        fontSize:28
                        selected: root.selectedCharacter === modelData.id
                        onClicked: {
                            if (root.selectedCharacter !== modelData.id) {
                                root.selectedCharacter = modelData.id
                                root.selectedCharacterName = modelData.name
                            }
                        }
                    }
                }
            }
        }

        CustomButton {
            id: startMatchButton
            text: qsTr("开始比赛")
            fontSize:30
            width: root.width * 0.3
            height: root.height * 0.1
            anchors.horizontalCenter: parent.horizontalCenter
            backgroundImage: "../image/window-long.png"
            onClicked: {
                if (root.selectedCharacter === -1) {
                    selectionDialog.open()
                } else {
                    stackView.push(Qt.resolvedUrl("qrc:/pk/pk_ing.qml"),{ role: root.selectedCharacterName })
                    if (root.pageType === "easy") {
                        sendMsg.send("PK_STOP\n")
                    } else if (root.pageType === "hard") {
                        sendMsg.send("PK_MOVE\n")
                    }
                }
            }
        }
    }
    Dialog {
        id: selectionDialog
        title: qsTr("提示")
        modal: true
        anchors.centerIn: parent
        width: 400
        padding: 20

        contentItem: Text {
            text: qsTr("请先选择一个挑战人物！")
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
        }

        standardButtons: Dialog.Ok
    }
    // 返回按钮（保持左上角）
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
