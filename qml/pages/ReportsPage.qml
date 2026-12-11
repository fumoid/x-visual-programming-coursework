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
        Text { text: "Отчёты"; font.pixelSize: 26; font.bold: true; color: Palette.ink }
        Text { text: "Ленивый расчёт: данные считаются только по кнопке, без фоновых подписок"; color: Palette.muted }
        MessageBanner { Layout.fillWidth: true }
        RowLayout {
            spacing: 10
            AppButton { text: "Расход материалов"; onClicked: app.generateMaterialReport() }
            AppButton { kind: "secondary"; text: "Прибыль по заказам"; onClicked: app.generateProfitReport() }
        }
        Text {
            visible: app.reportReady
            text: app.reportTitle
            font.pixelSize: 18
            color: Palette.ink
        }
        Card {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                Rectangle {
                    visible: app.reportReady
                    Layout.fillWidth: true
                    height: 40
                    color: "#FBF6EE"
                    Row {
                        anchors.fill: parent
                        leftPadding: 16
                        Repeater {
                            model: app.report.headers
                            Text {
                                width: 200
                                text: modelData
                                color: Palette.muted
                                font.pixelSize: 12
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }
                    }
                }
                ListView {
                    id: list
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: app.report
                    delegate: Rectangle {
                        visible: app.reportReady
                        width: list.width
                        height: 44
                        color: "transparent"
                        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Palette.line }
                        Row {
                            id: rowRoot
                            anchors.verticalCenter: parent.verticalCenter
                            leftPadding: 16
                            property int rowIndex: index
                            Repeater {
                                model: app.report.headers
                                Text {
                                    width: 200
                                    text: app.report.cell(rowRoot.rowIndex, index)
                                    color: Palette.ink
                                    elide: Text.ElideRight
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                            }
                        }
                    }
                    Text {
                        visible: !app.reportReady
                        anchors.centerIn: parent
                        text: "Отчёт ещё не сформирован."
                        color: Palette.muted
                    }
                }
            }
        }
    }
}
