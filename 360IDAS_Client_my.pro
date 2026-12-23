#-------------------------------------------------
#
# Project created by QtCreator 2026-05-16T20:53:58
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = 360IDAS_Client_my
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

unix:LIBS += -pthread

SOURCES += \
        main.cpp \
    Window/widget.cpp \
    Thread/videoplaythread.cpp \
    Control/ipaddress.cpp \
    Connect/socketconnect.cpp \
    Thread/readthread.cpp \
    Thread/writethread.cpp \
    Window/csettinginit.cpp \
    Window/loginwin.cpp \
    Tools/CRC.cpp \
    Control/verificationcode.cpp \
    Window/systemmainwin.cpp \
    Window/registwin.cpp \
    Tools/md5tools.cpp \
    Thread/camerathread.cpp \
    Tools/lightcheck.cpp \
    sendimgtask.cpp \
    Thread/filesplitthread.cpp \
    simserver.cpp \
    Window/videoplayerwidget.cpp \
    Thread/birdviewsidethread.cpp \
    Window/bigpicwidget.cpp \
    Window/videorecorditemwidget.cpp \
    Thread/heartbeatthread.cpp

HEADERS += \
        widget.h \
    Window/widget.h \
    Thread/videoplaythread.h \
    Control/ipaddress.h \
    Connect/protocol.h \
    Connect/socketconnect.h \
    Thread/readthread.h \
    Thread/writethread.h \
    Window/csettinginit.h \
    Window/loginwin.h \
    Tools/CRC.h \
    Control/verificationcode.h \
    Window/systemmainwin.h \
    Window/registwin.h \
    Tools/md5tools.h \
    Thread/camerathread.h \
    Tools/lightcheck.h \
    sendimgtask.h \
    Thread/filesplitthread.h \
    simserver.h \
    Window/videoplayerwidget.h \
    Thread/birdviewsidethread.h \
    Window/bigpicwidget.h \
    Window/videorecorditemwidget.h \
    Thread/heartbeatthread.h

FORMS += \
        widget.ui \
    Window/csettinginit.ui \
    Window/loginwin.ui \
    Window/systemmainwin.ui \
    Window/registwin.ui \
    Window/videoplayerwidget.ui \
    Window/bigpicwidget.ui \
    Window/videorecorditemwidget.ui

INCLUDEPATH += /usr/local/include
LIBS += /usr/local/lib/libopencv_world.so

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
