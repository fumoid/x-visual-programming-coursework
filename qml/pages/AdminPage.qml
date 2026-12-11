import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../components"
import "../palette.js" as Palette

Item {
    property int editingId: 0

    RowLayout {
        anchors.fill: parent
        spacing: 0

        SidePanel {
            Layout.preferredWidth: 240
            Layout.fillHeight: true
            userName: app.currentUserName
            roleTitle: "Администратор"
            items: ["Персонал"]
            currentIndex: 0
            onLogoutClicked: app.logout()
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 12

            RowLayout {
                Layout.leftMargin: 28
                Layout.rightMargin: 28
                Layout.topMargin: 24
                Column {
                    Layout.fillWidth: true
                    spacing: 4
                    Text { text: "Сотрудники ателье"; font.pixelSize: 26; font.bold: true; color: Palette.ink }
                    Text { text: "Администратор управляет только персоналом"; color: Palette.muted }
                }
                AppButton {
                    text: "Новый закройщик"
                    onClicked: {
                        editingId = 0
                        nameField.text = ""
                        loginField.text = ""
                        passwordField.text = ""
                        staffDialog.open()
                    }
                }
            }

            MessageBanner { Layout.leftMargin: 28; Layout.rightMargin: 28 }

            Card {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.leftMargin: 28
                Layout.rightMargin: 28
                Layout.bottomMargin: 28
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
                            anchors.leftMargin: 16
                            spacing: 0
                            Text { width: 220; text: "ФИО"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 140; text: "ЛОГИН"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 160; text: "РОЛЬ"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                            Text { width: 110; text: "СТАТУС"; color: Palette.muted; font.pixelSize: 12; anchors.verticalCenter: parent.verticalCenter }
                        }
                    }
                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: app.staff
                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 56
                            color: hover.hovered ? "#F7EFE4" : "transparent"
                            HoverHandler { id: hover }
                            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Palette.line }
                            Row {
                                anchors.verticalCenter: parent.verticalCenter
                                leftPadding: 16
                                spacing: 0
                                Text { width: 220; text: fullName; color: Palette.ink; elide: Text.ElideRight; anchors.verticalCenter: parent.verticalCenter }
                                Text { width: 140; text: login; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                                Text { width: 160; text: roleTitle; color: Palette.ink; anchors.verticalCenter: parent.verticalCenter }
                                Text { width: 110; text: active ? "Активен" : "Отключён"; color: Palette.muted; anchors.verticalCenter: parent.verticalCenter }
                                AppButton {
                                    visible: role === "cutter"
                                    kind: "ghost"
                                    text: "Изменить"
                                    implicitHeight: 32
                                    onClicked: {
                                        editingId = userId
                                        nameField.text = fullName
                                        loginField.text = login
                                        passwordField.text = ""
                                        staffDialog.open()
                                    }
                                }
                                Item { width: 8; height: 1 }
                                AppButton {
                                    visible: role === "cutter"
                                    kind: "ghost"
                                    text: active ? "Отключить" : "Включить"
                                    implicitHeight: 32
                                    onClicked: {
                                        confirm.message = (active ? "Отключить" : "Включить") + " сотрудника " + fullName + "?"
                                        confirm.onConfirm = function() { app.setStaffActive(userId, !active) }
                                        confirm.open()
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Popup {
        id: staffDialog
        modal: true
        anchors.centerIn: Overlay.overlay
        width: 420
        padding: 20
        background: Rectangle { color: Palette.surface; radius: 16; border.color: Palette.line }
        ColumnLayout {
            width: parent.width
            spacing: 8
            Text { text: editingId === 0 ? "Новый закройщик" : "Изменить сотрудника"; font.bold: true; font.pixelSize: 18; color: Palette.ink }
            Text { text: "ФИО"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: nameField; Layout.fillWidth: true }
            Text { text: "Логин"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: loginField; Layout.fillWidth: true }
            Text { text: editingId === 0 ? "Пароль" : "Пароль (пусто — не менять)"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField { id: passwordField; echoMode: TextInput.Password; Layout.fillWidth: true }
            Row {
                spacing: 10
                Layout.alignment: Qt.AlignRight
                Layout.topMargin: 8
                AppButton { kind: "ghost"; text: "Отмена"; onClicked: staffDialog.close() }
                AppButton {
                    text: "Сохранить"
                    onClicked: {
                        const ok = editingId === 0
                            ? app.createStaff(nameField.text, loginField.text, passwordField.text)
                            : app.updateStaff(editingId, nameField.text, loginField.text, passwordField.text)
                        if (ok)
                            staffDialog.close()
                    }
                }
            }
        }
    }

    ConfirmDialog { id: confirm }
    Component.onCompleted: app.clearMessages()
}
