cmake_minimum_required(VERSION 3.10)
project(CADEngine)

set(CMAKE_CXX_STANDARD 17)
find_package(Qt5 COMPONENTS Widgets Gui REQUIRED)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/Canvas.cpp
    src/FileIO.cpp
    src/Geometry.cpp
)

add_executable(cad_engine ${SOURCES})

target_include_directories(cad_engine PRIVATE include)

target_link_libraries(cad_engine Qt5::Widgets Qt5::Gui)
