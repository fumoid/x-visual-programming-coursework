import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../components"
import "../palette.js" as Palette

Item {
    id: page
    property bool editing: false
    property var statusModel: [{id: "", title: "Все статусы"}].concat(app.statusOptions())
    property var typeModel: [{id: "", title: "Все изделия"}].concat(app.productTypeOptions())

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 28
        spacing: 12
        visible: !page.editing

        RowLayout {
            Text { text: "Заказы"; font.pixelSize: 26; font.bold: true; color: Palette.ink; Layout.fillWidth: true }
            AppButton {
                text: "Новый заказ"
                onClicked: {
                    app.clearMessages()
                    app.newOrder()
                    page.editing = true
                }
            }
        }
        Text { text: "Поиск по клиенту, сроку и статусу, фильтр по типу изделия"; color: Palette.muted }
        MessageBanner { Layout.fillWidth: true }

        RowLayout {
            spacing: 8
            AppTextField { id: clientFilter; placeholderText: "Клиент"; Layout.fillWidth: true }
            AppComboBox {
                id: statusFilter
                Layout.preferredWidth: 170
                textRole: "title"
                valueRole: "id"
                model: page.statusModel
            }
            AppComboBox {
                id: typeFilter
                Layout.preferredWidth: 170
                textRole: "title"
                valueRole: "id"
                model: page.typeModel
            }
            AppTextField { id: deadlineFilter; placeholderText: "ГГГГ-ММ-ДД"; Layout.preferredWidth: 140 }
            AppButton {
                kind: "ghost"
                text: "Найти"
                onClicked: app.reloadOrders(clientFilter.text, statusFilter.currentValue || "", typeFilter.currentValue || "", deadlineFilter.text)
            }
        }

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
                        Text { width: 56; text: "№"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 220; text: "КЛИЕНТ"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 130; text: "ИЗДЕЛИЕ"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 120; text: "СРОК"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 130; text: "СТАТУС"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        Text { width: 110; text: "СТОИМОСТЬ"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                    }
                }
                ListView {
                    id: list
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: app.orders
                    delegate: Rectangle {
                        width: list.width
                        height: 52
                        color: hover.hovered ? "#F7EFE4" : "transparent"
                        HoverHandler { id: hover }
                        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Palette.line }
                        Row {
                            anchors.verticalCenter: parent.verticalCenter
                            leftPadding: 16
                            Text { width: 56; text: orderId; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 220; text: clientName; color: Palette.ink; elide: Text.ElideRight; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 130; text: productTitle; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 120; text: deadline; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                            StatusBadge { status: model.status; label: statusTitle }
                            Text { width: 110; text: totalCost + " ₽"; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                app.clearMessages()
                                app.openOrder(orderId)
                                page.editing = true
                            }
                        }
                    }
                }
            }
        }
    }

    OrderEditPage {
        anchors.fill: parent
        visible: page.editing
        onClosed: page.editing = false
    }

    Component.onCompleted: app.reloadOrders("", "", "", "")
}
