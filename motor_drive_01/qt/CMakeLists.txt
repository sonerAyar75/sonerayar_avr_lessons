cmake_minimum_required(VERSION 3.16)
project(MotorControl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets SerialPort)
qt_standard_project_setup()

set(SOURCES
    main.cpp
    mainwindow.cpp
)

set(HEADERS
    mainwindow.h
    # No .ui file needed - programmatic UI
)

qt_add_executable(MotorControl
    ${SOURCES}
    ${HEADERS}
)

target_link_libraries(MotorControl PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::SerialPort
)

set_target_properties(MotorControl PROPERTIES
    WIN32_EXECUTABLE ON
    OUTPUT_NAME "MotorControl"
)
