#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWebEngineView>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTimer>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrl>
#include <QProcess>
#include <QStatusBar>
#include <QMenuBar>
#include <QAction>
#include <QIcon>
#include <QSplashScreen>
#include <QPixmap>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void checkNodeRedRunning();
    void onNodeRedReady();
    void reloadPage();
    void goBack();
    void goForward();
    void openDevTools();

private:
    void setupUI();
    void startNodeRed();
    void showSplash();

    QWebEngineView *webView;
    QWidget *loadingWidget;
    QLabel *loadingLabel;
    QTimer *checkTimer;
    QProcess *nodeRedProcess;
    int retryCount;

    static const QString NODE_RED_URL;
};

#endif // MAINWINDOW_H
