import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.0
import "../components" as MyComp

Item {
    id: root

    // 数据属性
    property int robotScore: 0
    property int robotHitCount: 0
    property int challengerScore: 0
    property int challengerHitCount: 0
    property string role : "司马光"
    width: 1280
    height: 800

    // 背景图
    Image {
        source: "../image/0703.png"  // 确保路径和资源正确
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
        opacity: 1
    }

    // 主体内容
    ColumnLayout {
        anchors.centerIn: parent
        width: parent.width * 0.9
        height: 456
        spacing: 50

        // 标题
        Text {
            text: qsTr("对弈模式 - 比赛进行中")
            font.pixelSize: 48
            color: "black"
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
        }

        // 两个信息框
        Row {
            Layout.alignment: Qt.AlignHCenter
            spacing: 80

            Item {
                width: root.width * 0.35
                height: 300

                // 背景图片
                Image {
                    anchors.fill: parent
                    source: "../image/score-board.png"
                    smooth: true
                }

                // 内容叠加在图片上
                Column {
                    width: parent.width
                    anchors.centerIn: parent
                    spacing: 25

                    Text {
                        text: root.role
                        font.pixelSize: 36
                        color: "white"
                        font.bold: true
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        text: qsTr("得分: ") + root.robotScore
                        font.pixelSize: 28
                        color: "white"
                        font.bold: true
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    Text {
                        text: qsTr("命中率: ") + root.robotHitCount + "/4"
                        font.pixelSize: 28
                        font.bold: true
                        color: "white"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }
            }

            // 挑战者面板（图片背景）
                Item {
                    width: root.width * 0.35
                    height: 300

                    Image {
                        anchors.fill: parent
                        source: "../image/score-board.png"
                        smooth: true
                    }

                    Column {
                        width: parent.width
                        anchors.centerIn: parent
                        spacing: 25

                        Text {
                            text: qsTr("挑战者")
                            font.pixelSize: 36
                            color: "white"
                            font.bold: true
                            anchors.horizontalCenter: parent.horizontalCenter
                        }

                        Text {
                            text: qsTr("得分: ") + root.challengerScore
                            font.pixelSize: 28
                            font.bold: true
                            color: "white"
                            anchors.horizontalCenter: parent.horizontalCenter
                        }

                        Text {
                            text: qsTr("命中率: ") + root.challengerHitCount + "/4"
                            font.pixelSize: 28
                            font.bold: true
                            color: "white"
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                    }

            }
        }
    }

    Connections {
        target: ttyReader
        onMessageReceived: function(msg) {
            if (msg === "ADD_ROBOT") {
                root.robotHitCount += 1
            } else if (msg === "ADD_PEOPLE") {
                root.challengerHitCount += 1
            }
        }
    }
    // 返回按钮（保持左上角）
    MyComp.CustomButton {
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
