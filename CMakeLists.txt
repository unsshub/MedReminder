cmake_minimum_required(VERSION 3.16)
project(MedReminder VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_executable(MedReminder
    main.cpp
    MedTracker.cpp
    MedTracker.h
    MainWindow.cpp
    MainWindow.h
    AddMedDialog.cpp
    AddMedDialog.h
    SettingsDialog.cpp   # NEW
    SettingsDialog.h     # NEW
)

target_link_libraries(MedReminder PRIVATE Qt6::Core Qt6::Widgets)
