import QtQuick 2.12
// 引入自定义按钮组件
import "components" as MyComp


Item {
    MyComp.CustomButton {
        text: "自定义按钮"
        width: 300
        height: 120
        fontSize: 32
        anchors.centerIn: parent
    }

}
