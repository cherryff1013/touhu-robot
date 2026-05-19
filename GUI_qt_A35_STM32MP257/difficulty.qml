import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import "components"

Item {
    id: root
    width: 1280
    height: 800

    property bool isPkMode: false // 是否为对弈模式

    // 背景图
    Image {
        source: "image/0703-board.png"  // 确保路径和资源正确
        anchors.fill: parent
        anchors.leftMargin: 0
        anchors.rightMargin: 0
        anchors.topMargin: 0
        anchors.bottomMargin: 0
        fillMode: Image.PreserveAspectCrop
    }

    // 主内容区整体垂直居中
    Column {
        id: mainContent
        width: 743
        height: 402
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: 0
        anchors.horizontalCenterOffset: 2
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: root.height * 0.06

        // 标题
        Text {
            width: parent.width
            text: root.isPkMode? qsTr("欢迎进入对弈模式！") : qsTr("欢迎进入表演模式！")
            anchors.top: parent.top
            anchors.topMargin: 12
            font.pixelSize: root.height * 0.05
            font.bold: true
            color: "#000000"
            horizontalAlignment: Text.AlignHCenter
            anchors.horizontalCenter: parent.horizontalCenter
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
        }

        // 说明文字
        Text {
            width: parent.width
            text: qsTr("请选择难度：")
            anchors.top: parent.top
            anchors.topMargin: 95
            font.pixelSize: root.height * 0.04
            font.bold: true
            color: "#000000"
            horizontalAlignment: Text.AlignHCenter
            anchors.horizontalCenter: parent.horizontalCenter
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
        }

        // 难度选择部分
        RowLayout {
            width: parent.width
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 60
            spacing:0

            // 简单模式
            ColumnLayout {
                Layout.preferredWidth: 300
                Layout.alignment: Qt.AlignHCenter | Qt.AlignTop
                Layout.fillWidth: true

                CustomButton {
                    text: qsTr("简单模式")
                    Layout.preferredHeight: 70
                    Layout.preferredWidth: 200
                    Layout.fillWidth: false
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignTop
                    fontSize: root.height * 0.035
                    onClicked: stackView.push(
                    root.isPkMode? Qt.resolvedUrl("qrc:/pk/pk_info.qml"):Qt.resolvedUrl("qrc:/show/show_info.qml"),
                    { pageType: "easy" })
                }

                Text {
                    id: _text
                    text: root.isPkMode? qsTr("与机器人进行静态投壶对决。"):qsTr("投壶处于静止状态下，\n机器人进行投壶操作。")
                    wrapMode: Text.WordWrap
                    Layout.topMargin: 15
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignTop
                    width: parent.width
                    font.pixelSize: root.height * 0.03
                    color: "#000000"
                    horizontalAlignment: Text.AlignHCenter
                    font.bold: true
                }
            }

            // 困难模式
            ColumnLayout {
                Layout.preferredWidth: 300
                Layout.alignment: Qt.AlignHCenter | Qt.AlignTop
                Layout.fillWidth: true

                CustomButton {
                    text: qsTr("困难模式")
                    Layout.preferredHeight: 70
                    Layout.preferredWidth: 200
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignTop
                    // width: root.width * 0.4
                    // height: root.height * 0.2
                    fontSize: root.height * 0.035
                    onClicked: stackView.push(
                        root.isPkMode? Qt.resolvedUrl("qrc:/pk/pk_info.qml"):Qt.resolvedUrl("qrc:/show/show_info.qml"),
                        { pageType: "hard" })
                }

                Text {
                    text: root.isPkMode? qsTr("与机器人进行动态投壶对决，\n更具挑战性！"):qsTr("投壶随机运动到一个位置，\n机器人进行投壶操作。")
                    wrapMode: Text.WordWrap
                    Layout.topMargin: 15
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignTop
                    width: parent.width
                    font.pixelSize: root.height * 0.03
                    color: "#000000"
                    horizontalAlignment: Text.AlignHCenter
                    font.bold: true
                }
            }
        }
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
