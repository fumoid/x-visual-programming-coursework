import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../components"
import "../palette.js" as Palette

Item {
    Rectangle { anchors.fill: parent; color: Palette.bg }

    Card {
        width: 420
        anchors.centerIn: parent
        implicitHeight: column.implicitHeight + 72

        ColumnLayout {
            id: column
            anchors.fill: parent
            anchors.margins: 36
            spacing: 6

            Text {
                text: "ШВЕЙНОЕ АТЕЛЬЕ"
                color: Palette.terracotta
                font.pixelSize: 12
                font.letterSpacing: 2
            }
            Text {
                text: "Нить"
                color: Palette.ink
                font.pixelSize: 32
                font.bold: true
            }
            Text {
                text: "Вход для закройщика и администратора персонала"
                color: Palette.muted
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                Layout.bottomMargin: 8
            }

            MessageBanner { Layout.fillWidth: true }

            Text { text: "Логин"; color: Palette.muted; font.pixelSize: 13 }
            AppTextField {
                id: loginField
                text: Qt.application.arguments.indexOf("--admin") >= 0 ? "admin" : "cutter"
                Layout.fillWidth: true
            }
            Text { text: "Пароль"; color: Palette.muted; font.pixelSize: 13; Layout.topMargin: 6 }
            AppTextField {
                id: passwordField
                text: Qt.application.arguments.indexOf("--admin") >= 0 ? "admin" : "cutter"
                echoMode: TextInput.Password
                Layout.fillWidth: true
                onAccepted: loginBtn.clicked()
            }
            AppButton {
                id: loginBtn
                text: "Войти"
                Layout.fillWidth: true
                Layout.topMargin: 14
                onClicked: app.login(loginField.text, passwordField.text)
            }
            Text {
                text: "Демо: cutter / cutter или admin / admin"
                color: Palette.muted
                font.pixelSize: 12
                Layout.topMargin: 10
            }
        }
    }
}
