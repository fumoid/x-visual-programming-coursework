cmake_minimum_required(VERSION 3.16)
project(Atelier VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2 Sql)

qt_standard_project_setup(REQUIRES 6.4)

qt_add_executable(atelier
    src/main.cpp
    src/pricing/PricingStrategies.cpp
    src/workflow/OrderStates.cpp
    src/persistence/SqliteStore.cpp
    src/models/ListModels.cpp
    src/app/AppController.cpp
)

qt_add_resources(atelier "qml"
    PREFIX "/"
    FILES
        qml/main.qml
        qml/palette.js
        qml/components/AppButton.qml
        qml/components/AppTextField.qml
        qml/components/AppComboBox.qml
        qml/components/AppTextArea.qml
        qml/components/NavItem.qml
        qml/components/SidePanel.qml
        qml/components/Card.qml
        qml/components/StatusBadge.qml
        qml/components/MessageBanner.qml
        qml/components/ConfirmDialog.qml
        qml/pages/LoginPage.qml
        qml/pages/AdminPage.qml
        qml/pages/CutterShell.qml
        qml/pages/OrdersPage.qml
        qml/pages/OrderEditPage.qml
        qml/pages/MaterialsPage.qml
        qml/pages/SuppliesPage.qml
        qml/pages/ReportsPage.qml
        qml/pages/ImportExportPage.qml
)

target_include_directories(atelier PRIVATE src)
target_link_libraries(atelier PRIVATE Qt6::Quick Qt6::QuickControls2 Qt6::Sql)

install(TARGETS atelier RUNTIME DESTINATION bin)
