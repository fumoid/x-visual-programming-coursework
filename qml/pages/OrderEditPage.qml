import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../components"
import "../palette.js" as Palette

Item {
    id: root
    signal closed

    ConfirmDialog { id: confirm }

    Connections {
        target: app
        function onCurrentOrderChanged() {
            productBox.currentIndex = Math.max(0, productBox.indexOfValue(app.currentOrder.productType))
            strategyBox.currentIndex = Math.max(0, strategyBox.indexOfValue(app.currentOrder.pricingStrategy))
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 28
        spacing: 12

        RowLayout {
            Text {
                text: app.currentOrder.id > 0 ? "Заказ №" + app.currentOrder.id : "Новый заказ"
                font.pixelSize: 26
                font.bold: true
                color: Palette.ink
                Layout.fillWidth: true
            }
            AppButton { kind: "ghost"; text: "К списку"; onClicked: root.closed() }
        }
        Text { text: "Нормы материалов и расчёт стоимости по выбранной стратегии"; color: Palette.muted }
        MessageBanner { Layout.fillWidth: true }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 16

            Card {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumWidth: 380
                Layout.preferredWidth: 1
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 18
                    spacing: 8

                    GridLayout {
                        columns: 2
                        columnSpacing: 12
                        rowSpacing: 6
                        Layout.fillWidth: true
                        Text { text: "Клиент"; color: Palette.muted; font.pixelSize: 13 }
                        Text { text: "Срок"; color: Palette.muted; font.pixelSize: 13 }
                        AppTextField {
                            enabled: app.currentOrderEditable
                            text: app.currentOrder.clientName
                            Layout.fillWidth: true
                            onEditingFinished: app.setCurrentOrderField("clientName", text)
                        }
                        AppTextField {
                            enabled: app.currentOrderEditable
                            text: app.currentOrder.deadline
                            placeholderText: "ГГГГ-ММ-ДД"
                            Layout.fillWidth: true
                            onEditingFinished: app.setCurrentOrderField("deadline", text)
                        }
                        Text { text: "Изделие"; color: Palette.muted; font.pixelSize: 13 }
                        Text { text: "Стратегия цены"; color: Palette.muted; font.pixelSize: 13 }
                        AppComboBox {
                            id: productBox
                            enabled: app.currentOrderEditable
                            Layout.fillWidth: true
                            textRole: "title"
                            valueRole: "id"
                            model: app.productTypeOptions()
                            Component.onCompleted: currentIndex = Math.max(0, indexOfValue(app.currentOrder.productType))
                            onActivated: app.setCurrentOrderField("productType", currentValue)
                        }
                        AppComboBox {
                            id: strategyBox
                            enabled: app.currentOrderEditable
                            Layout.fillWidth: true
                            textRole: "title"
                            valueRole: "id"
                            model: app.strategyOptions()
                            Component.onCompleted: currentIndex = Math.max(0, indexOfValue(app.currentOrder.pricingStrategy))
                            onActivated: app.setCurrentOrderField("pricingStrategy", currentValue)
                        }
                    }

                    Text { text: "Описание"; color: Palette.muted; font.pixelSize: 13 }
                    AppTextArea {
                        enabled: app.currentOrderEditable
                        text: app.currentOrder.description
                        Layout.fillWidth: true
                        Layout.preferredHeight: 88
                        onEditingFinished: app.setCurrentOrderField("description", text)
                    }

                    CheckBox {
                        id: regularBox
                        enabled: app.currentOrderEditable
                        text: "Постоянный клиент"
                        checked: app.currentOrder.regularClient
                        onToggled: app.setCurrentOrderField("regularClient", checked)
                        contentItem: Text {
                            text: regularBox.text
                            color: Palette.ink
                            leftPadding: regularBox.indicator.width + 8
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    Text {
                        text: "Предпросмотр стоимости: " + Math.round(app.previewPrice) + " ₽"
                        font.pixelSize: 16
                        font.bold: true
                        color: Palette.ink
                    }

                    Row {
                        spacing: 8
                        AppButton {
                            visible: app.currentOrderEditable
                            text: "Сохранить заказ"
                            onClicked: app.saveCurrentOrder()
                        }
                        AppButton {
                            visible: app.currentOrder.id > 0 && app.currentOrder.status === "new"
                            kind: "danger"
                            text: "Удалить"
                            onClicked: {
                                confirm.message = "Удалить новый заказ?"
                                confirm.onConfirm = function() {
                                    if (app.deleteCurrentOrder())
                                        root.closed()
                                }
                                confirm.open()
                            }
                        }
                    }
                    Item { Layout.fillHeight: true }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumWidth: 380
                Layout.preferredWidth: 1
                spacing: 10

                Flow {
                    Layout.fillWidth: true
                    spacing: 10
                    Repeater {
                        model: app.allowedTransitions
                        AppButton {
                            implicitWidth: 150
                            implicitHeight: 44
                            text: modelData.title
                            kind: modelData.id === "cancelled" ? "danger" : (modelData.id === "ready" ? "secondary" : "primary")
                            onClicked: {
                                confirm.message = "Перевести заказ в статус «" + modelData.title + "»?"
                                confirm.onConfirm = function() { app.transitionCurrentOrder(modelData.id) }
                                confirm.open()
                            }
                        }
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
                            height: 36
                            color: "#FBF6EE"
                            Row {
                                anchors.fill: parent
                                leftPadding: 12
                                Text { width: 200; text: "МАТЕРИАЛ"; color: Palette.muted; font.pixelSize: 11; anchors.verticalCenter: parent.verticalCenter }
                                Text { width: 90; text: "НОРМА"; color: Palette.muted; font.pixelSize: 11; anchors.verticalCenter: parent.verticalCenter }
                                Text { width: 90; text: "СПИСАНО"; color: Palette.muted; font.pixelSize: 11; anchors.verticalCenter: parent.verticalCenter }
                            }
                        }
                        ListView {
                            id: lines
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true
                            model: app.orderLines
                            delegate: Rectangle {
                                width: lines.width
                                height: 44
                                color: "transparent"
                                Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Palette.line }
                                Row {
                                    anchors.verticalCenter: parent.verticalCenter
                                    leftPadding: 12
                                    Text { width: 200; text: materialName; color: Palette.ink; elide: Text.ElideRight; anchors.verticalCenter: parent.verticalCenter }
                                    Text { width: 90; text: need + " " + unit; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                                    Text { width: 90; text: writtenOff; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                                    AppButton {
                                        visible: app.currentOrderEditable
                                        kind: "ghost"
                                        text: "Убрать"
                                        implicitHeight: 32
                                        onClicked: app.removeOrderLine(index)
                                    }
                                }
                            }
                        }
                        RowLayout {
                            visible: app.currentOrderEditable
                            Layout.fillWidth: true
                            Layout.margins: 10
                            AppComboBox {
                                id: matBox
                                Layout.fillWidth: true
                                Layout.maximumWidth: 999
                                implicitWidth: 160
                                textRole: "name"
                                valueRole: "materialId"
                                model: app.materials
                            }
                            AppTextField { id: qtyField; text: "1"; Layout.preferredWidth: 72 }
                            AppButton {
                                kind: "secondary"
                                text: "Добавить"
                                onClicked: app.addOrderLine(matBox.currentValue, Number(qtyField.text))
                            }
                        }
                    }
                }
            }
        }
    }
}
