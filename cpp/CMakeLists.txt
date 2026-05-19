cmake_minimum_required(VERSION 3.10)

project(SignalInterpolar LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(main.elf
    src/main.cpp
    src/SineManipulation.cpp
    src/stat.cpp
)

target_include_directories(main.elf PRIVATE include)