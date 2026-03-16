#include "mainwindow.h"
#include <QApplication>
#include <QtWebEngineCore/QWebEngineProfile>

int main(int argc, char *argv[])
{
    // Requis pour QtWebEngine
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication a(argc, argv);
    a.setApplicationName("ColocApp");
    a.setApplicationVersion("1.0");
    a.setOrganizationName("ColocApp");

    MainWindow w;
    w.show();

    return a.exec();
}
