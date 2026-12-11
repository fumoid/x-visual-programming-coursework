import QtQuick
import QtQuick.Layouts
import "../palette.js" as Palette

Rectangle {
    id: root
    visible: app.lastError.length > 0 || app.lastInfo.length > 0
    radius: 10
    color: app.lastError.length > 0 ? "#F8E4E4" : "#E4F0E8"
    implicitHeight: visible ? Math.max(40, label.implicitHeight + 20) : 0
    Layout.fillWidth: true
    Text {
        id: label
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        anchors.margins: 10
        wrapMode: Text.WordWrap
        color: app.lastError.length > 0 ? Palette.danger : Palette.ok
        text: app.lastError.length > 0 ? app.lastError : app.lastInfo
    }
}
