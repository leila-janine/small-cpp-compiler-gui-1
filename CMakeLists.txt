cmake_minimum_required(VERSION 3.10)
project(small-cpp-compiler-gui)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build the compiler first
add_executable(compiler
    src/compiler/AST.cpp
    src/compiler/CodeGen.cpp
    src/compiler/IR.cpp
    src/compiler/Lexer.cpp
    src/compiler/Optimizer.cpp
    src/compiler/Parser.cpp
    src/compiler/SemanticAnalyzer.cpp
    src/compiler/main.cpp
    backend/x86_64/AsmEmitter.cpp
)

target_include_directories(compiler PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/compiler
    ${CMAKE_CURRENT_SOURCE_DIR}/backend/x86_64
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
)

# Find Qt5 for the GUI
find_package(Qt5 COMPONENTS Core Widgets REQUIRED)

# Set Qt specific CMake settings
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Add all source files
set(SOURCES
    gui/MainWindow.cpp
    gui/main.cpp
    gui/AboutDialog.cpp
)

# Add header files
set(HEADERS
    gui/MainWindow.h
)

# Add UI files
set(UI_FILES
    gui/ui/MainWindow.ui
)

# Add resources
set(RESOURCE_FILES
    gui/resources.qrc
)

# Create the executable
add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
    ${RESOURCE_FILES}
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
    ${CMAKE_CURRENT_BINARY_DIR}
)

# Link Qt libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt5::Core
    Qt5::Widgets
)

# Copy compiler executable to GUI directory after build
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:compiler>
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/compiler.exe
)