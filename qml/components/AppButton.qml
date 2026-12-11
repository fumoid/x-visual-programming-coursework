import QtQuick
import QtQuick.Controls
import "../palette.js" as Palette

Button {
    id: root
    property string kind: "primary"
    flat: true
    focusPolicy: Qt.NoFocus
    hoverEnabled: true
    implicitHeight: 40
    leftPadding: 16
    rightPadding: 16
    font.pixelSize: 14
    contentItem: Text {
        text: root.text
        color: root.kind === "ghost" ? Palette.ink : "#ffffff"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        font.pixelSize: 14
        font.bold: root.kind !== "ghost"
    }
    background: Rectangle {
        radius: 10
        color: {
            if (!root.enabled)
                return Palette.line
            if (root.kind === "secondary")
                return hover.hovered ? "#3d5e4e" : Palette.forest
            if (root.kind === "danger")
                return hover.hovered ? "#7e2626" : Palette.danger
            if (root.kind === "ghost")
                return hover.hovered ? "#f3eee6" : "transparent"
            return hover.hovered ? Palette.terracottaDark : Palette.terracotta
        }
        border.color: root.kind === "ghost" ? Palette.line : "transparent"
        border.width: root.kind === "ghost" ? 1 : 0
        HoverHandler { id: hover }
        Behavior on color { ColorAnimation { duration: 120 } }
    }
}
