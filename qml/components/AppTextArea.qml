import QtQuick
import QtQuick.Controls
import "../palette.js" as Palette

TextArea {
    id: root
    color: Palette.ink
    placeholderTextColor: Palette.muted
    selectedTextColor: "#fff"
    selectionColor: Palette.terracotta
    font.pixelSize: 14
    wrapMode: TextEdit.Wrap
    leftPadding: 12
    rightPadding: 12
    topPadding: 8
    bottomPadding: 8
    background: Rectangle {
        radius: 10
        color: root.enabled ? "#ffffff" : "#f3eee6"
        border.color: root.activeFocus ? Palette.terracotta : Palette.line
        border.width: 1
    }
}
