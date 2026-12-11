import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../palette.js" as Palette

Popup {
    id: root
    property string titleText: "Подтверждение"
    property string message: ""
    property var onConfirm: function() {}
    modal: true
    anchors.centerIn: Overlay.overlay
    width: 440
    padding: 22
    background: Rectangle {
        color: Palette.surface
        radius: 16
        border.color: Palette.line
    }
    ColumnLayout {
        width: parent.width
        spacing: 14
        Text { text: root.titleText; font.pixelSize: 18; font.bold: true; color: Palette.ink }
        Text { text: root.message; wrapMode: Text.WordWrap; Layout.fillWidth: true; color: Palette.muted }
        Row {
            spacing: 10
            Layout.alignment: Qt.AlignRight
            AppButton { kind: "ghost"; text: "Отмена"; onClicked: root.close() }
            AppButton { text: "Подтвердить"; onClicked: { root.onConfirm(); root.close() } }
        }
    }
}
