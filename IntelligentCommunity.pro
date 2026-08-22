#-------------------------------------------------
#
# Project created by QtCreator 2017-04-25T17:26:25
#
#-------------------------------------------------

QT       += core gui
QT       += sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = IntelligentCommunity
TEMPLATE = app


SOURCES += main.cpp\
        logindialog.cpp \
    managermanage.cpp \
    workermanage.cpp \
    ownermanage.cpp \
    workerinfo.cpp \
    ownerinfo.cpp \
    houseinfo.cpp \
    carstationinfo.cpp \
    issueinfo.cpp \
    workerfree.cpp \
    setowner.cpp \
    pricemanage.cpp \
    paymanage.cpp \
    applycarstation.cpp \
    ownerpayself.cpp \
    issueassessment.cpp \
    initsystem.cpp

HEADERS  += logindialog.h \
    managermanage.h \
    workermanage.h \
    ownermanage.h \
    workerinfo.h \
    ownerinfo.h \
    houseinfo.h \
    carstationinfo.h \
    issueinfo.h \
    workerfree.h \
    setowner.h \
    pricemanage.h \
    paymanage.h \
    applycarstation.h \
    ownerpayself.h \
    issueassessment.h \
    initsystem.h

FORMS    += logindialog.ui \
    managermanage.ui \
    workermanage.ui \
    ownermanage.ui \
    workerinfo.ui \
    ownerinfo.ui \
    houseinfo.ui \
    carstationinfo.ui \
    issueinfo.ui \
    workerfree.ui \
    setowner.ui \
    pricemanage.ui \
    paymanage.ui \
    applycarstation.ui \
    ownerpayself.ui \
    issueassessment.ui \
    initsystem.ui

RESOURCES += \
    icrc.qrc
