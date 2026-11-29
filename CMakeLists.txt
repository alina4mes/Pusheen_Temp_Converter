cmake_minimum_required(VERSION 3.15)
project(TemperatureConverter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt@6")

# Найти Qt6
find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)

# Создать ресурсы
qt6_add_resources(RESOURCES resources.qrc)

add_executable(TemperatureConverter
        main.cpp
        mainwindow.h
        mainwindow.cpp
        converter.h
        converter.cpp
        validator.h
        validator.cpp
        clothing.h
        clothing.cpp
        ${RESOURCES}
)

target_link_libraries(TemperatureConverter
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)