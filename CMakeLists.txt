cmake_minimum_required(VERSION 4.1)
project(Chip_8)

set(CMAKE_CXX_STANDARD 20)

add_executable(Chip_8 main.cpp
        src/Chip8.cpp
        src/Chip8.h
)
