import QtQuick 2.12

Item {
    id: root
    property real ballSize: 80
    property int animationDuration: 1700
    property real scaleFrom: 1.0
    property real scaleTo: 1.2
    property bool isVisible: false
    
    width: ballSize
    height: ballSize
    
    // 设置初始透明度
    opacity: 0
    visible: opacity > 0
    
    // 淡入淡出动画
    Behavior on opacity {
        NumberAnimation {
            duration: 300
            easing.type: Easing.InOutQuad
        }
    }
    
    // 监听 isVisible 属性变化
    onIsVisibleChanged: {
        opacity = isVisible ? 1.0 : 0.0
    }
    
    Image {
        id: ballImage
        width: parent.width
        height: parent.height
        source: "../image/chat-ball.png"
        
        // 呼吸效果动画
        SequentialAnimation {
            id: breathingAnimation
            running: root.isVisible && root.opacity > 0
            loops: Animation.Infinite
            
            PropertyAnimation {
                target: ballImage
                property: "scale"
                from: root.scaleFrom
                to: root.scaleTo
                duration: root.animationDuration
                easing.type: Easing.InOutQuad
            }
            
            PropertyAnimation {
                target: ballImage
                property: "scale"
                from: root.scaleTo
                to: root.scaleFrom
                duration: root.animationDuration
                easing.type: Easing.InOutQuad
            }
        }
    }
}
