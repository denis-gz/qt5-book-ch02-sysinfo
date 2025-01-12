QT     += core gui widgets charts

CONFIG += c++17
CONFIG += silent
CONFIG -= debug_and_release

TARGET   = ch02-sysinfo
TEMPLATE = app

SOURCES += \
    CpuWidget.cpp \
    MemoryWidget.cpp \
    SysInfo.cpp \
    SysInfoWidget.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    CpuWidget.h \
    MemoryWidget.h \
    SysInfo.h \
    SysInfoWidget.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

win32 {
    SOURCES += SysInfoWindowsImpl.cpp
    HEADERS += SysInfoWindowsImpl.h
}

linux {
    SOURCES += SysInfoLinuxImpl.cpp
    HEADERS += SysInfoLinuxImpl.h
}
