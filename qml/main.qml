import QtQuick
import QtQuick.Controls
import "pages"
import "palette.js" as Palette

ApplicationWindow {
    id: root
    width: 1280
    height: 800
    minimumWidth: 1100
    minimumHeight: 700
    visible: true
    title: "Ателье «Нить»"
    color: Palette.bg
    font.family: "Liberation Sans"
    font.pixelSize: 14

    palette.window: Palette.bg
    palette.windowText: Palette.ink
    palette.base: "#ffffff"
    palette.alternateBase: "#fbf6ee"
    palette.text: Palette.ink
    palette.button: Palette.terracotta
    palette.buttonText: "#ffffff"
    palette.highlight: Palette.forest
    palette.highlightedText: "#ffffff"
    palette.placeholderText: Palette.muted
    palette.mid: Palette.line
    palette.light: Palette.surface
    palette.shadow: "#00000000"

    StackView {
        id: stack
        anchors.fill: parent
        initialItem: LoginPage {}
        pushEnter: Transition {
            NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 180 }
        }
        popEnter: Transition {
            NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 180 }
        }
        pushExit: Transition {
            NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 140 }
        }
        popExit: Transition {
            NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 140 }
        }
    }

    Connections {
        target: app
        function onSessionChanged() {
            if (!app.loggedIn) {
                stack.replace(null, Qt.createComponent("pages/LoginPage.qml"))
                return
            }
            if (app.currentUserRole === "admin")
                stack.replace(null, Qt.createComponent("pages/AdminPage.qml"))
            else
                stack.replace(null, Qt.createComponent("pages/CutterShell.qml"))
        }
    }
}
