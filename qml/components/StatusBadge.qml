import QtQuick
import "../palette.js" as Palette

Item {
    id: root
    property string status: "new"
    property string label: ""
    implicitHeight: 24
    implicitWidth: 110
    width: 110

    Rectangle {
        anchors.verticalCenter: parent.verticalCenter
        height: 24
        width: Math.max(72, badgeText.implicitWidth + 16)
        radius: 99
        color: {
            switch (root.status) {
            case "in_progress": return "#D9E4DB"
            case "ready": return "#F3E0C4"
            case "issued": return "#D7E6F0"
            case "cancelled": return "#F0D5D5"
            default: return "#E8D9C4"
            }
        }
        Text {
            id: badgeText
            anchors.centerIn: parent
            text: root.label
            color: Palette.ink
            font.pixelSize: 12
        }
    }
}
