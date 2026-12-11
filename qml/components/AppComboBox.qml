import QtQuick
import QtQuick.Controls
import "../palette.js" as Palette

ComboBox {
    id: root
    implicitHeight: 40
    font.pixelSize: 14
    leftPadding: 12
    rightPadding: 32
    palette.window: "#ffffff"
    palette.base: "#ffffff"
    palette.text: Palette.ink
    palette.button: "#ffffff"
    palette.buttonText: Palette.ink
    palette.highlightedText: "#ffffff"
    palette.highlight: Palette.forest
    palette.placeholderText: Palette.muted
    contentItem: Text {
        text: root.displayText
        color: Palette.ink
        font.pixelSize: 14
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
        leftPadding: 12
        rightPadding: 28
    }
    background: Rectangle {
        implicitHeight: 40
        radius: 10
        color: root.enabled ? "#ffffff" : "#f3eee6"
        border.color: root.activeFocus ? Palette.terracotta : Palette.line
        border.width: 1
    }
    indicator: Text {
        x: root.width - 22
        y: (root.height - implicitHeight) / 2
        text: "▾"
        color: Palette.muted
        font.pixelSize: 12
    }
    popup: Popup {
        y: root.height + 4
        width: root.width
        padding: 4
        background: Rectangle {
            color: "#ffffff"
            radius: 10
            border.color: Palette.line
        }
        contentItem: ListView {
            clip: true
            implicitHeight: Math.min(contentHeight, 240)
            model: root.popup.visible ? root.delegateModel : null
            currentIndex: root.highlightedIndex
        }
    }
    delegate: ItemDelegate {
        width: root.width
        implicitHeight: 36
        highlighted: root.highlightedIndex === index
        contentItem: Text {
            text: {
                if (root.textRole && typeof modelData === "object")
                    return modelData[root.textRole]
                if (root.textRole && model && model[root.textRole] !== undefined)
                    return model[root.textRole]
                return modelData
            }
            color: Palette.ink
            font.pixelSize: 14
            elide: Text.ElideRight
            verticalAlignment: Text.AlignVCenter
        }
        background: Rectangle {
            color: highlighted ? "#F7EFE4" : "transparent"
            radius: 8
        }
    }
}
