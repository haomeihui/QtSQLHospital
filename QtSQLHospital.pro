QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    dbhelper.cpp \
    loginwidget.cpp \
    main.cpp \
    mainwidget.cpp \
    patienteditdialog.cpp \
    patientmanage.cpp

HEADERS += \
    dbhelper.h \
    loginwidget.h \
    mainwidget.h \
    patienteditdialog.h \
    patientmanage.h
