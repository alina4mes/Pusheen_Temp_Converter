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
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH FALSE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH "@executable_path/../Frameworks")
# Создать ресурсы
qt6_add_resources(RESOURCES resources.qrc)

set(MACOSX_BUNDLE_ICON_FILE AppIcon.icns)
set(APP_ICON "${CMAKE_CURRENT_SOURCE_DIR}/AppIcon.icns")
set_source_files_properties(${APP_ICON} PROPERTIES
        MACOSX_PACKAGE_LOCATION "Resources")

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
        ${APP_ICON}
)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(TemperatureConverter PRIVATE
            -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(TemperatureConverter PRIVATE -fsanitize=address)
endif()

set_target_properties(TemperatureConverter PROPERTIES
        MACOSX_BUNDLE TRUE
        CMAKE_OSX_DEPLOYMENT_TARGET "12.0"
        BUILD_WITH_INSTALL_RPATH TRUE
        INSTALL_RPATH "@executable_path/../Frameworks"
)

target_link_libraries(TemperatureConverter
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)