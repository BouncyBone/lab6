TARGET = ru.pgu.lab6

CONFIG += auroraapp

PKGCONFIG += \

QT += sql
QT += dbus
QT += multimedia multimedia-private

SOURCES += \
    src/NotificationHelper.cpp \
    src/PasswordExpiryThread.cpp \
    src/PasswordManager.cpp \
    src/main.cpp \
    src/sessionThread.cpp

HEADERS += \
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
    rpm/ru.pgu.lab6.spec \

AURORAAPP_ICONS = 86x86 108x108 128x128 172x172
CONFIG += auroraapp_i18n
TRANSLATIONS += \
    translations/ru.pgu.lab6.ts \
    translations/ru.pgu.lab6-ru.ts
