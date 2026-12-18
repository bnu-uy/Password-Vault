QT += core gui widgets
CONFIG += c++17
TEMPLATE = app
TARGET = PasswordVault

SOURCES += main.cpp \
           crypto.cpp \
           storage.cpp \
           vault.cpp \
           analyzer.cpp \
           generator.cpp \
           sqlite3.c

HEADERS += types.h \
           crypto.h \
           storage.h \
           vault.h \
           analyzer.h \
           generator.h \
           sqlite3.h

# SQLite needs the dynamic-loading library on Linux (not needed on Windows)
unix: LIBS += -ldl
