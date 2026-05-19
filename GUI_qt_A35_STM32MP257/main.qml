import QtQuick 2.12
import QtQuick.Window 2.12
import QtQuick.Controls 2.12

Window {
    id: main
    width: 1280
    height: 800
    opacity: 1
    visible: true
//    visibility: Window.FullScreen
    title: qsTr("智承古礼——基于AI多模态交互的智慧投壶机器人")

    // 启动时自动监听
    Component.onCompleted: {
        ttyReader.start()
        yoloDetector.start()
    }

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: Qt.resolvedUrl("qrc:/all_main.qml") // 确保路径正确
    }
}
