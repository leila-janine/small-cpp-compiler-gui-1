cmake_minimum_required(VERSION 3.10)
project(SmallCppCompilerGui)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt configuration
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Find Qt packages
find_package(Qt5 COMPONENTS Core Widgets REQUIRED)

# Source files
set(SOURCES
    MainWindow.cpp
    main.cpp
    AboutDialog.cpp
)

set(HEADERS
    MainWindow.h
)

# UI files
set(UI_FILES
    ui/MainWindow.ui
)

# Resources
set(RESOURCE_FILES
    resources.qrc
)

# Create executable
add_executable(SmallCppCompilerGui
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
    ${RESOURCE_FILES}
)

# Include directories
target_include_directories(SmallCppCompilerGui PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
)

# Link Qt libraries
target_link_libraries(SmallCppCompilerGui PRIVATE
    Qt5::Core
    Qt5::Widgets
)