import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import "../components"
import "../palette.js" as Palette

Item {
    ConfirmDialog { id: confirm }

    FileDialog {
        id: exportDialog
        fileMode: FileDialog.SaveFile
        nameFilters: ["JSON (*.json)"]
        defaultSuffix: "json"
        onAccepted: app.exportData(selectedFile)
    }
    FileDialog {
        id: importDialog
        fileMode: FileDialog.OpenFile
        nameFilters: ["JSON (*.json)"]
        onAccepted: {
            confirm.message = "Импорт заменит заказы, материалы и поставки. Персонал не затрагивается. Продолжить?"
            confirm.onConfirm = function() { app.importData(importDialog.selectedFile) }
            confirm.open()
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 28
        spacing: 12
        Text { text: "Импорт и экспорт"; font.pixelSize: 26; font.bold: true; color: Palette.ink }
        Text { text: "JSON-файл заказов и остатков. Персонал не выгружается."; color: Palette.muted }
        MessageBanner { Layout.fillWidth: true }
        RowLayout {
            spacing: 10
            AppButton { text: "Экспортировать JSON"; onClicked: exportDialog.open() }
            AppButton { kind: "secondary"; text: "Импортировать JSON"; onClicked: importDialog.open() }
        }
        Card {
            Layout.fillWidth: true
            Layout.preferredHeight: 120
            Text {
                anchors.fill: parent
                anchors.margins: 18
                text: "Рабочее хранилище — SQLite. JSON используется только для обмена данными между копиями приложения."
                color: Palette.muted
                wrapMode: Text.WordWrap
            }
        }
        Item { Layout.fillHeight: true }
    }
}
