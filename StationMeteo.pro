QT += core gui widgets sql
TARGET = StationMeteo
TEMPLATE = app
msvc: QMAKE_CXXFLAGS += /utf-8

INCLUDEPATH += hidapi

SOURCES += main.cpp mainwindow.cpp carte.cpp hidapi/hid.c
HEADERS += mainwindow.h carte.h hidapi/hidapi.h
FORMS   += mainwindow.ui
DISTFILES += base.sql config.exemple.ini
