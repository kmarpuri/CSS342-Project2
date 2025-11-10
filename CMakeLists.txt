cmake_minimum_required(VERSION 4.0)
project(CSS342_Project2)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Greedy_Robot
        greedy_robot.cpp
        greedy_robot.h
        main.cpp)

add_executable(Catalan
        catalan.cpp)
