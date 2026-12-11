import QtQuick
import QtQuick.Controls
import "../palette.js" as Palette

TextField {
    id: root
    color: Palette.ink
    placeholderTextColor: Palette.muted
    selectedTextColor: "#fff"
    selectionColor: Palette.terracotta
    font.pixelSize: 14
    leftPadding: 12
    rightPadding: 12
    topPadding: 8
    bottomPadding: 8
    implicitHeight: 40
    background: Rectangle {
        implicitHeight: 40
        radius: 10
        color: root.enabled ? "#ffffff" : "#f3eee6"
        border.color: root.activeFocus ? Palette.terracotta : Palette.line
        border.width: root.activeFocus ? 2 : 1
    }
}
