cmake_minimum_required(VERSION 3.15)
project(ODEForge CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(odeforge
    src/main.cpp
    src/solvers.cpp
    src/odes.cpp
)

target_include_directories(odeforge PRIVATE include)
