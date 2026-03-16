#include "mainwindow.h"
#include <QNetworkRequest>
#include <QDebug>
#include <QMessageBox>
#include <QToolBar>
#include <QApplication>
#include <QScreen>

const QString MainWindow::NODE_RED_URL = "http://localhost:1880/dashboard/login";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), retryCount(0), nodeRedProcess(nullptr)
{
    setupUI();
    startNodeRed();
}

MainWindow::~MainWindow()
{
    // Arrêter Node-RED proprement à la fermeture
    if (nodeRedProcess && nodeRedProcess->state() == QProcess::Running) {
        nodeRedProcess->terminate();
        nodeRedProcess->waitForFinished(3000);
    }
}

void MainWindow::setupUI()
{
    // Taille de la fenêtre (mobile-like)
    setWindowTitle("ColocApp");
    setMinimumSize(400, 700);
    resize(420, 780);

    // Centrer la fenêtre
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();
    int x = (screenGeometry.width() - width()) / 2;
    int y = (screenGeometry.height() - height()) / 2;
    move(x, y);

    // Barre d'outils
    QToolBar *toolbar = addToolBar("Navigation");
    toolbar->setMovable(false);
    toolbar->setStyleSheet(
        "QToolBar { background: #1a1a2e; border-bottom: 1px solid #2a2a4e; padding: 4px; }"
        "QToolButton { color: white; background: transparent; border: none; padding: 6px 10px; border-radius: 6px; font-size: 14px; }"
        "QToolButton:hover { background: rgba(255,255,255,0.1); }"
        "QToolButton:pressed { background: rgba(255,255,255,0.2); }"
    );

    QAction *backAction = toolbar->addAction("←");
    backAction->setToolTip("Retour");
    connect(backAction, &QAction::triggered, this, &MainWindow::goBack);

    QAction *fwdAction = toolbar->addAction("→");
    fwdAction->setToolTip("Suivant");
    connect(fwdAction, &QAction::triggered, this, &MainWindow::goForward);

    toolbar->addSeparator();

    QAction *reloadAction = toolbar->addAction("↻");
    reloadAction->setToolTip("Recharger");
    connect(reloadAction, &QAction::triggered, this, &MainWindow::reloadPage);

    toolbar->addSeparator();

    QAction *homeAction = toolbar->addAction("🏠 ColocApp");
    homeAction->setToolTip("Accueil");
    connect(homeAction, &QAction::triggered, this, [this]() {
        webView->load(QUrl(NODE_RED_URL));
    });

    // Widget central
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // WebView
    webView = new QWebEngineView(this);
    webView->setVisible(false);
    webView->settings()->setAttribute(QWebEngineSettings::JavascriptEnabled, true);
    webView->settings()->setAttribute(QWebEngineSettings::LocalStorageEnabled, true);

    // Page de chargement
    loadingWidget = new QWidget(this);
    loadingWidget->setStyleSheet("background: linear-gradient(135deg, #1a1a2e, #16213e);");
    QVBoxLayout *loadLayout = new QVBoxLayout(loadingWidget);
    loadLayout->setAlignment(Qt::AlignCenter);

    QLabel *logoLabel = new QLabel("🏠", loadingWidget);
    logoLabel->setAlignment(Qt::AlignCenter);
    logoLabel->setStyleSheet("font-size: 64px; margin-bottom: 16px;");

    QLabel *appNameLabel = new QLabel("ColocApp", loadingWidget);
    appNameLabel->setAlignment(Qt::AlignCenter);
    appNameLabel->setStyleSheet("color: white; font-size: 28px; font-weight: bold; font-family: Arial;");

    loadingLabel = new QLabel("Démarrage en cours...", loadingWidget);
    loadingLabel->setAlignment(Qt::AlignCenter);
    loadingLabel->setStyleSheet("color: rgba(255,255,255,0.5); font-size: 14px; margin-top: 20px; font-family: Arial;");

    QLabel *dotLabel = new QLabel("● ● ●", loadingWidget);
    dotLabel->setAlignment(Qt::AlignCenter);
    dotLabel->setStyleSheet("color: #e94560; font-size: 18px; margin-top: 10px; letter-spacing: 8px;");

    loadLayout->addWidget(logoLabel);
    loadLayout->addWidget(appNameLabel);
    loadLayout->addWidget(loadingLabel);
    loadLayout->addWidget(dotLabel);

    layout->addWidget(loadingWidget);
    layout->addWidget(webView);

    setCentralWidget(centralWidget);

    // Style global
    setStyleSheet("QMainWindow { background: #1a1a2e; } QStatusBar { background: #1a1a2e; color: rgba(255,255,255,0.4); font-size: 11px; }");
    statusBar()->showMessage("Connexion à Node-RED...");
}

void MainWindow::startNodeRed()
{
    // Essayer de lancer Node-RED automatiquement
    nodeRedProcess = new QProcess(this);
    nodeRedProcess->setProgram("node-red");

    connect(nodeRedProcess, &QProcess::started, this, [this]() {
        loadingLabel->setText("Node-RED démarré, chargement de l'app...");
        qDebug() << "Node-RED démarré";
    });

    nodeRedProcess->start();

    // Que Node-RED soit déjà lancé ou qu'on vienne de le lancer,
    // on attend qu'il soit prêt
    checkTimer = new QTimer(this);
    connect(checkTimer, &QTimer::timeout, this, &MainWindow::checkNodeRedRunning);
    checkTimer->start(1000); // Vérifie toutes les secondes
}

void MainWindow::checkNodeRedRunning()
{
    retryCount++;

    if (retryCount > 30) {
        checkTimer->stop();
        loadingLabel->setText("❌ Impossible de démarrer Node-RED.\nVérifiez qu'il est installé.");
        statusBar()->showMessage("Erreur : Node-RED introuvable");
        QMessageBox::critical(this, "Erreur",
            "Impossible de démarrer Node-RED.\n\n"
            "Assurez-vous que Node-RED est installé :\n"
            "npm install -g node-red\n\n"
            "Puis relancez ColocApp.");
        return;
    }

    loadingLabel->setText(QString("Connexion à Node-RED... (%1/30)").arg(retryCount));

    // Tenter une connexion HTTP vers Node-RED
    QNetworkAccessManager *nam = new QNetworkAccessManager(this);
    QNetworkRequest request(QUrl("http://localhost:1880"));
    request.setTransferTimeout(2000);

    QNetworkReply *reply = nam->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, nam]() {
        if (reply->error() == QNetworkReply::NoError ||
            reply->error() == QNetworkReply::ContentNotFoundError) {
            // Node-RED répond !
            checkTimer->stop();
            onNodeRedReady();
        }
        reply->deleteLater();
        nam->deleteLater();
    });
}

void MainWindow::onNodeRedReady()
{
    loadingLabel->setText("✅ Chargement de ColocApp...");
    statusBar()->showMessage("Connecté à Node-RED");

    // Charger l'app
    webView->load(QUrl(NODE_RED_URL));

    connect(webView, &QWebEngineView::loadFinished, this, [this](bool ok) {
        if (ok) {
            loadingWidget->setVisible(false);
            webView->setVisible(true);
            statusBar()->showMessage("ColocApp prête ✓");
        } else {
            loadingLabel->setText("Erreur de chargement, nouvelle tentative...");
            QTimer::singleShot(2000, this, [this]() {
                webView->reload();
            });
        }
    });

    connect(webView, &QWebEngineView::urlChanged, this, [this](const QUrl &url) {
        statusBar()->showMessage(url.toString());
    });
}

void MainWindow::reloadPage()
{
    webView->reload();
}

void MainWindow::goBack()
{
    if (webView->history()->canGoBack())
        webView->back();
}

void MainWindow::goForward()
{
    if (webView->history()->canGoForward())
        webView->forward();
}

void MainWindow::openDevTools()
{
    QWebEngineView *devTools = new QWebEngineView();
    webView->page()->setDevToolsPage(devTools->page());
    devTools->resize(800, 600);
    devTools->show();
}
