cmake_minimum_required(VERSION 3.16)

project(MessengerServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

qt_add_executable(MessengerServer
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    server.cpp
    server.h
    user.h
    message.h
)

target_link_libraries(MessengerServer PRIVATE
    Qt6::Widgets
    Qt6::Network
)