cmake_minimum_required(VERSION 4.1)
project(ArrayReverser)

set(CMAKE_CXX_STANDARD 17)

add_executable(ArrayReverser main.cpp
        ArrayReverser.cpp
        ArrayReverser.h
        Plotter.cpp
        Plotter.h)
