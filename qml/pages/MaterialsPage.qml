import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../components"
import "../palette.js" as Palette

Item {
    property int editingId: 0

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 28
        spacing: 12
        RowLayout {
            Text { text: "Склад"; font.pixelSize: 26; font.bold: true; color: Palette.ink; Layout.fillWidth: true }
            AppButton {
                text: "Новый материал"
                onClicked: {
                    editingId = 0
                    nameField.text = ""
                    typeBox.currentIndex = 0
                    unitField.text = "м"
                    stockField.text = "0"
                    priceField.text = "0"
                    dlg.open()
                }
            }
        }
        Text { text: "Ткани и фурнитура, текущие остатки"; color: Palette.muted }
        MessageBanner { Layout.fillWidth: true }
        Card {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                Rectangle {
                    Layout.fillWidth: true
                    height: 40
                    color: "#FBF6EE"
                    Row {
                        anchors.fill: parent
                        leftPadding: 16
                        Text { width: 280; text: "НАЗВАНИЕ"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 140; text: "ТИП"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 150; text: "ОСТАТОК"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 120; text: "ЦЕНА"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                    }
                }
                ListView {
                    id: list
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: app.materials
                    delegate: Rectangle {
                        width: list.width
                        height: 50
                        color: hover.hovered ? "#F7EFE4" : "transparent"
                        HoverHandler { id: hover }
                        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Palette.line }
                        Row {
                            anchors.verticalCenter: parent.verticalCenter
                            leftPadding: 16
                            Text { width: 280; text: name; color: Palette.ink; elide: Text.ElideRight; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 140; text: typeTitle; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 150; text: Number(stock).toFixed(2) + " " + unit; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 120; text: price + " ₽"; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                editingId = materialId
                                nameField.text = name
                                typeBox.currentIndex = type === "fittings" ? 1 : 0
                                unitField.text = unit
                                stockField.text = stock
                                priceField.text = price
                                dlg.open()
                            }
                        }
                    }
                }
            }
        }
    }

    Popup {
        id: dlg
        modal: true
        anchors.centerIn: Overlay.overlay
        width: 420
        padding: 20
        background: Rectangle { color: Palette.surface; radius: 16; border.color: Palette.line }
        ColumnLayout {
            width: parent.width
            spacing: 8
            Text { text: editingId === 0 ? "Новый материал" : "Материал"; font.bold: true; font.pixelSize: 18; color: Palette.ink }
            Text { text: "Название"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: nameField; Layout.fillWidth: true }
            Text { text: "Тип"; color: Palette.muted; font.pixelSize: 13 }
            AppComboBox {
                id: typeBox
                Layout.fillWidth: true
                model: [{id: "fabric", title: "Ткань"}, {id: "fittings", title: "Фурнитура"}]
                textRole: "title"
                valueRole: "id"
            }
            Text { text: "Единица"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: unitField; Layout.fillWidth: true }
            Text { text: "Цена за единицу"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: priceField; Layout.fillWidth: true }
            Text { text: "Начальный остаток"; visible: editingId === 0; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: stockField; visible: editingId === 0; Layout.fillWidth: true }
            Row {
                spacing: 10
                Layout.alignment: Qt.AlignRight
                AppButton { kind: "ghost"; text: "Отмена"; onClicked: dlg.close() }
                AppButton {
                    text: "Сохранить"
                    onClicked: {
                        if (app.saveMaterial(editingId, nameField.text, typeBox.currentValue, unitField.text,
                                             Number(stockField.text), Number(priceField.text)))
                            dlg.close()
                    }
                }
            }
        }
    }
}
