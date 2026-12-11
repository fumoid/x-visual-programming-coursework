import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../components"
import "../palette.js" as Palette

Item {
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 28
        spacing: 12
        RowLayout {
            Text { text: "Поставки"; font.pixelSize: 26; font.bold: true; color: Palette.ink; Layout.fillWidth: true }
            AppButton { text: "Оформить поставку"; onClicked: dlg.open() }
        }
        Text { text: "Поступление увеличивает остаток сразу"; color: Palette.muted }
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
                        Text { width: 120; text: "ДАТА"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 240; text: "МАТЕРИАЛ"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 100; text: "КОЛ-ВО"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 100; text: "ЦЕНА"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 260; text: "ПРИМЕЧАНИЕ"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                    }
                }
                ListView {
                    id: list
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: app.supplies
                    delegate: Rectangle {
                        width: list.width
                        height: 48
                        color: "transparent"
                        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Palette.line }
                        Row {
                            anchors.verticalCenter: parent.verticalCenter
                            leftPadding: 16
                            Text { width: 120; text: suppliedAt; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 240; text: materialName; color: Palette.ink; elide: Text.ElideRight; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 100; text: quantity; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 100; text: unitPrice + " ₽"; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 260; text: note; color: Palette.muted; elide: Text.ElideRight; anchors.verticalCenter: parent.verticalCenter }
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
            Text { text: "Поставка"; font.bold: true; font.pixelSize: 18; color: Palette.ink }
            Text { text: "Материал"; color: Palette.muted; font.pixelSize: 13 }
            AppComboBox {
                id: matBox
                Layout.fillWidth: true
                model: app.materials
                textRole: "name"
                valueRole: "materialId"
            }
            Text { text: "Количество"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: qtyField; text: "1"; Layout.fillWidth: true }
            Text { text: "Цена за единицу"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: priceField; text: "0"; Layout.fillWidth: true }
            Text { text: "Примечание"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: noteField; Layout.fillWidth: true }
            Row {
                spacing: 10
                Layout.alignment: Qt.AlignRight
                AppButton { kind: "ghost"; text: "Отмена"; onClicked: dlg.close() }
                AppButton {
                    text: "Провести"
                    onClicked: {
                        if (app.addSupply(matBox.currentValue, Number(qtyField.text), Number(priceField.text), noteField.text))
                            dlg.close()
                    }
                }
            }
        }
    }
}
