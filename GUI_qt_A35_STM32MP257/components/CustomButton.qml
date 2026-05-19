import QtQuick 2.12
import QtQuick.Controls 2.12

Button {
    id: customButton
    
    // 可配置的属性
    // property color textColor: "#000000"
    property color normalOverlay: "#80FFFFFF" // 半透明白色
    property color pressedOverlay: "#80808080" // 半透明灰色
    property color disabledOverlay: "#40AAAAAA" // 禁用时半透明灰色
    property color overlayColor: normalOverlay // 初始化为正常状态的颜色
    property string backgroundImage: "../image/window.png"
    property real fontSize: 24
    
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
            name: "pressed"
            when: customButton.pressed && customButton.enabled
            PropertyChanges { target: customButton; overlayColor: pressedOverlay }
            PropertyChanges { target: customButton; scale: pressedScale }
        },
        State {
            name: "normal"
            when: !customButton.pressed && customButton.enabled
            PropertyChanges { target: customButton; overlayColor: normalOverlay }
            PropertyChanges { target: customButton; scale: normalScale }
        },
        State {
            name: "disabled"
            when: !customButton.enabled
            PropertyChanges { target: customButton; overlayColor: disabledOverlay }
            PropertyChanges { target: customButton; scale: normalScale }
        }
    ]
    transitions: [
        Transition {
            to: "pressed"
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
        },
        Transition {
            to: "normal"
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
        },
        Transition {
            to: "disabled"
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
        }
    ]

    background: Item {
        id: backgroundItem
        anchors.fill: parent
        Rectangle {
            anchors.fill: parent
            color: customButton.overlayColor
        }
        Image {
            anchors.fill: parent
            source: customButton.backgroundImage
            fillMode: Image.Stretch
        }
    }
}
