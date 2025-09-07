QT       += core gui multimedia multimediawidgets widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Uncomment to disable deprecated APIs
# DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

# Sources
SOURCES += \
    lib/utils/file_utils.cpp \
    src/main.cpp \
    src/mainwindow.cpp \
    lib/audio/audio_player.cpp \
    lib/utils/icon_utils.cpp

# Headers
HEADERS += \
    lib/utils/file_utils.h \
    src/mainwindow.h \
    lib/audio/audio_player.h \
    lib/utils/icon_utils.h

# Forms
FORMS += \
    ui/mainwindow.ui

# Translations
TRANSLATIONS += \
    Zukebox_en_US.ts
CONFIG += release
CONFIG += embed_translations

# Deployment paths
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
