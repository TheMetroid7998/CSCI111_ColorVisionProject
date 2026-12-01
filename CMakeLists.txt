cmake_minimum_required(VERSION 4.3)
project(CSCI111_ColorVisionProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(.)

add_executable(CSCI111_ColorVisionProject main.cpp
        color.cpp
        color.h)
