import QtQuick
import QtQuick.Layouts
import "../palette.js" as Palette

Rectangle {
    id: root
    property string userName
    property string roleTitle
    property var items: []
    property int currentIndex: 0
    signal navClicked(int index)
    signal logoutClicked

    color: Palette.forest
    implicitWidth: 240

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 6

        Text {
            text: "Нить"
            color: "#F7F3EA"
            font.pixelSize: 22
            font.bold: true
        }
        Text {
            text: root.userName + "\n" + root.roleTitle
            color: "#d7e3da"
            font.pixelSize: 13
            Layout.bottomMargin: 12
        }
        Repeater {
            model: root.items
            NavItem {
                Layout.fillWidth: true
                label: modelData
                active: root.currentIndex === index
                onClicked: root.navClicked(index)
            }
        }
        Item { Layout.fillHeight: true }
        NavItem {
            Layout.fillWidth: true
            label: "Выход"
            onClicked: root.logoutClicked()
        }
    }
}
