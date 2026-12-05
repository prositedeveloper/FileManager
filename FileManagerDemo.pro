QT += core gui widgets

CONFIG += c++17
CONFIG -= app_bundle

TARGET = FileManagerDemo
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    projectdata.cpp

HEADERS += \
    mainwindow.h \
    projectdata.h
