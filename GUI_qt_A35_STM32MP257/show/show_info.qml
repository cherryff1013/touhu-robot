import QtQuick 2.12
import QtQuick.Controls 2.12
import QtGraphicalEffects 1.12
import "../components"

Item {
    id: root
    width: 1280
    height: 800
    property string pageType: "easy" // 默认页面类型

    property int selectedMode: -1
    property int selectedCharacter: -1
    property string selectedCharacterName: ""

    // 背景图
    Image {
        source: "../image/0703.png"
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
        opacity: 1
    }

    Column {
        id: contentColumn
        anchors.centerIn: parent
        anchors.verticalCenterOffset: -40
        width: parent.width * 0.9
        spacing: 25

        // 标题
        Text {
            text: root.pageType === "easy" ? qsTr("简单模式") : qsTr("困难模式")
            font.pixelSize: 40
            color: "#000000"
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
        }

        // 第一步：选择投箭模式
        Column {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 15

            Text {
                text: qsTr("第一步：请选择投箭模式")
                font.pixelSize: 24
                color: "#000000"
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 40

                Repeater {
                    model: [
                        { name: "自动投箭", id: 0 },
                        { name: "语音控制投箭", id: 1 }
                    ]

                    delegate: CheckButton {
                        text: modelData.name
                        width: root.width * 0.25
                        height: root.height * 0.08
                        fontSize:28
                        selected: root.selectedMode === modelData.id
                        onClicked: root.selectedMode = modelData.id
                    }
                }
            }
        }

        // 第二步：选择表演人物
        Column {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 15

            Text {
                text: qsTr("第二步：请选择表演人物")
                font.pixelSize: 24
                color: "#000000"
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 60

                Repeater {
                    model: [
                        { name: "郭舍人", image: "../image/guosheren.jpg", id: 1 },
                        { name: "林冲", image: "../image/linchong.jpg", id: 2 },
                        { name: "司马光", image: "../image/simaguang.jpg", id: 3 }
                    ]

                    delegate: Column {
                        spacing: 10
                        Rectangle {
                            width: 220
                            height: 220
                            radius: 15
                            clip: true
                            border.width: root.selectedCharacter === modelData.id ? 4 : 0
                            border.color: "gold"

                            Image {
                                anchors.fill: parent
                                source: modelData.image
                                fillMode: Image.PreserveAspectCrop
                            }
                        }

                        CheckButton {
                            text: modelData.name
                            width: 220
                            height: 50
                            fontSize:28
                            selected: root.selectedCharacter === modelData.id
                            onClicked: {
                                if (root.selectedMode === -1)
                                    modeSelectionDialog.open()
                                else
                                    root.selectedCharacter = modelData.id
                            }
                        }
                    }
                }
            }
        }

        // 开始按钮
        CustomButton {
            id: startButton
            text: qsTr("开始投壶")
            width: root.width * 0.3
            height: root.height * 0.1
            anchors.horizontalCenter: parent.horizontalCenter
            enabled: root.selectedMode !== -1 && root.selectedCharacter !== -1
            backgroundImage: "../image/window-long.png"
            fontSize:30
            onClicked: {
                if(root.selectedMode === 0)// 自动投箭
                {
                    stackView.push(Qt.resolvedUrl("../show/show_ing.qml"),
                    { selectedCharacter: root.selectedCharacter, enableVoice: false })
                    if(root.pageType === "easy")
                        sendMsg.send("AUTO_STOP\n") // 简单模式- 静止自动投箭
                    else if(root.pageType === "hard")
                        sendMsg.send("AUTO_MOVE\n") // 困难模式
                }
                else if(root.selectedMode === 1) // 语音控制投箭
                {
                    stackView.push(Qt.resolvedUrl("../show/show_ing.qml"),
                    { selectedCharacter: root.selectedCharacter, enableVoice: true })
                }
            }
            ToolTip.visible: !parent.enabled
            ToolTip.text: qsTr("请先选择投箭模式和表演人物")
        }
    }

    // 模式未选提示对话框
    Dialog {
        id: modeSelectionDialog
        title: qsTr("提示")
        modal: true
        anchors.centerIn: parent
        standardButtons: Dialog.Ok
        contentItem: Text {
            padding: 20
            text: qsTr("请先选择投箭模式！")
            font.pixelSize: 18
            horizontalAlignment: Text.AlignHCenter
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
