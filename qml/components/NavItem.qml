import QtQuick
import "../palette.js" as Palette

Item {
    id: root
    property string label
    property bool active: false
    signal clicked
    width: parent ? parent.width : 204
    height: 42

    Rectangle {
        anchors.fill: parent
        radius: 8
        color: root.active ? Qt.rgba(1, 1, 1, 0.14) : (hover.hovered ? Qt.rgba(1, 1, 1, 0.08) : "transparent")
    }
    Text {
        anchors.fill: parent
        anchors.leftMargin: 10
        text: root.label
        color: "#F7F3EA"
        verticalAlignment: Text.AlignVCenter
        font.pixelSize: 14
        font.bold: root.active
    }
    HoverHandler { id: hover }
    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
