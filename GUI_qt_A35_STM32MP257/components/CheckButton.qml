import QtQuick 2.12
import QtQuick.Controls 2.12

Button {
    id: checkButton
    
    // 可配置的属性
    // property color textColor: "#000000"
    property color normalOverlay: "#80FFFFFF" // 半透明白色
    property color pressedOverlay: "#80808080" // 半透明灰色
    property color overlayColor: normalOverlay // 初始化为正常状态的颜色
    property string backgroundImage: "../image/window.png"
    property real fontSize: 24
    property bool selected : false // 是否选中状态
    checkable: false
    
    // width:
    // height: height

    property real normalScale: 1.0
    property real pressedScale: 0.95
    property real animDuration: 125
    text: "test"
    font.pixelSize: fontSize
    font.bold: true
    spacing: 0
    // 动画状态
    states: [
        State {
            name: "selected"
            when: checkButton.selected
            PropertyChanges { target: checkButton; overlayColor: pressedOverlay }
            PropertyChanges { target: checkButton; scale: pressedScale }
            PropertyChanges { target: checkButton; palette.buttonText: "#FFFFFF" }
        },
        State {
            name: "released"
            when: !checkButton.selected
            PropertyChanges { target: checkButton; overlayColor: normalOverlay }
            PropertyChanges { target: checkButton; scale: normalScale }
            PropertyChanges { target: checkButton; palette.buttonText: "#000000" }
        }
    ]
    transitions: [
        Transition {
            ColorAnimation {
                property: "overlayColor"
                duration: animDuration
                easing.type: Easing.InOutCubic
            }
            NumberAnimation {
                property: "scale"
                duration: animDuration
                easing.type: Easing.InOutCubic
            }
            ColorAnimation {
                property: "palette.buttonText"
                duration: animDuration
                easing.type: Easing.InOutCubic
            }
        }
    ]

    background: Item {
        id: backgroundItem
        anchors.fill: parent
        Rectangle {
            anchors.fill: parent
            color: checkButton.overlayColor
        }
        Image {
            anchors.fill: parent
            source: checkButton.backgroundImage
            fillMode: Image.Stretch
        }
    }
}
