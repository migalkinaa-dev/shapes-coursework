cmake_minimum_required(VERSION 3.16)
project(shapes_coursework CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Sql)

add_executable(shapes_coursework
    src/main.cpp
    src/mainwindow.cpp
    src/graphicsitems.cpp
    src/shapedatabase.cpp
    src/icondelegate.cpp
)
target_link_libraries(shapes_coursework PRIVATE Qt5::Widgets Qt5::Sql)
