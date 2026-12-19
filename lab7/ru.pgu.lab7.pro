TARGET = ru.pgu.lab7

CONFIG += auroraapp

PKGCONFIG += \

QT += sql
QT += dbus
QT += multimedia multimedia-private
QT += sql sensors positioning

SOURCES += \
    src/LocationThread.cpp \
    src/NotificationHelper.cpp \
    src/PasswordExpiryThread.cpp \
    src/PasswordManager.cpp \
    src/main.cpp \
    src/sessionThread.cpp

HEADERS += \
    src/LocationThread.h \
    src/NotificationHelper.h \
    src/PasswordExpiryThread.h \
    src/PasswordManager.h \
    src/sessionThread.h

DISTFILES += \
    qml/pages/CameraPage.qml \
    qml/pages/FileViewerPage.qml \
    qml/pages/JournalDB.js \
    qml/pages/LogPage.qml \
    qml/pages/PhotoViewerPage.qml \
    qml/pages/Registration.qml \
    rpm/ru.pgu.lab7.spec \

AURORAAPP_ICONS = 86x86 108x108 128x128 172x172
CONFIG += auroraapp_i18n
TRANSLATIONS += \
    translations/ru.pgu.lab7.ts \
    translations/ru.pgu.lab7-ru.ts
