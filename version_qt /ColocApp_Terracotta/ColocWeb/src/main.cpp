#include <QApplication>
#include <QWebEngineView>
#include <QWebChannel>
#include <QWebEngineSettings>
#include <QScreen>
#include "Backend.h"
#include "DataManager.h"

int main(int argc, char *argv[]) {
    // Requis pour WebEngine
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication app(argc, argv);
    app.setApplicationName("ColocApp");
    app.setOrganizationName("ColocApp");

    // Init données
    DataManager::instance();

    // Backend C++ exposé au JS
    Backend backend;

    // WebChannel — pont JS <-> C++
    QWebChannel channel;
    channel.registerObject("backend", &backend);

    // Vue web
    QWebEngineView view;
    view.page()->setWebChannel(&channel);

    // Activer les features utiles
    auto *settings = view.settings();
    settings->setAttribute(QWebEngineSettings::LocalStorageEnabled, true);
    settings->setAttribute(QWebEngineSettings::JavascriptEnabled, true);
    settings->setAttribute(QWebEngineSettings::ScrollAnimatorEnabled, true);

    // Charger l'app
    view.load(QUrl("qrc:/html/index.html"));

    // Taille fenêtre : style mobile
    view.setMinimumSize(390, 700);
    view.resize(420, 820);
    view.setWindowTitle("ColocApp");

    // Centrer
    QScreen *screen = QGuiApplication::primaryScreen();
    if (screen) {
        auto geo = screen->availableGeometry();
        view.move(geo.center() - view.rect().center());
    }

    view.show();
    return app.exec();
}
