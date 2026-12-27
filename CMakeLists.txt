cmake_minimum_required(VERSION 3.14)

project(ParkingControlSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(ParkingControlSystem
    src/main.cpp
    src/ParkingController.cpp
    src/Barrier.cpp
    src/Sensors.cpp
    src/Watchdog.cpp
)