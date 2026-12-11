#include "app/AppController.h"

#include <QGuiApplication>
#include <QPalette>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("SibSUTIS"));
    app.setApplicationName(QStringLiteral("Atelier"));
    QQuickStyle::setStyle(QStringLiteral("Basic"));

    QPalette pal = app.palette();
    pal.setColor(QPalette::Window, QColor("#F4EEE4"));
    pal.setColor(QPalette::WindowText, QColor("#2C241C"));
    pal.setColor(QPalette::Base, QColor("#FFFFFF"));
    pal.setColor(QPalette::AlternateBase, QColor("#FBF6EE"));
    pal.setColor(QPalette::Text, QColor("#2C241C"));
    pal.setColor(QPalette::Button, QColor("#8B3A2F"));
    pal.setColor(QPalette::ButtonText, QColor("#FFFFFF"));
    pal.setColor(QPalette::Highlight, QColor("#2F4A3C"));
    pal.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    pal.setColor(QPalette::PlaceholderText, QColor("#6E6358"));
    pal.setColor(QPalette::Light, QColor("#FFFAF3"));
    pal.setColor(QPalette::Mid, QColor("#E4D8C8"));
    app.setPalette(pal);

    AppController controller;
    QString error;
    if (!controller.initialize(error)) {
        qWarning("Не удалось открыть базу: %s", qPrintable(error));
        return 1;
    }

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("app"), &controller);
    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreated, &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    engine.load(url);
    return app.exec();
}
