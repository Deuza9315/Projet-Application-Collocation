QT += core gui webenginewidgets webchannel

CONFIG += c++17
TARGET   = ColocApp
TEMPLATE = app

SOURCES += src/main.cpp src/DataManager.cpp src/Backend.cpp
HEADERS += src/Models.h src/DataManager.h src/Backend.h

RESOURCES += html/html.qrc

android {
    QT += webview
    ANDROID_PACKAGE_SOURCE_DIR = $$PWD/android
}

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
