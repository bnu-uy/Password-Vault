cmake_minimum_required(VERSION 3.16)
project(PasswordVault LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(PasswordVault
    main.cpp
    crypto.cpp crypto.h
    storage.cpp storage.h
    vault.cpp vault.h
    analyzer.cpp analyzer.h
    generator.cpp generator.h
    types.h
    sqlite3.c sqlite3.h
)
target_link_libraries(PasswordVault PRIVATE Qt${QT_VERSION_MAJOR}::Widgets ${CMAKE_DL_LIBS})
