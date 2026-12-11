import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../components"
import "../palette.js" as Palette

Item {
    property int pageIndex: 0

    RowLayout {
        anchors.fill: parent
        spacing: 0

        SidePanel {
            Layout.preferredWidth: 240
            Layout.fillHeight: true
            userName: app.currentUserName
            roleTitle: "Закройщик"
            items: ["Заказы", "Склад", "Поставки", "Отчёты", "Импорт / экспорт"]
            currentIndex: pageIndex
            onNavClicked: function(i) {
                app.clearMessages()
                pageIndex = i
            }
            onLogoutClicked: app.logout()
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: pageIndex
            OrdersPage {}
            MaterialsPage {}
            SuppliesPage {}
            ReportsPage {}
            ImportExportPage {}
        }
    }

    Component.onCompleted: app.clearMessages()
}
