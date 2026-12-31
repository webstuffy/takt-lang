cmake_minimum_required(VERSION 4.4)
project(progrint)

set(CMAKE_CXX_STANDARD 20)

add_executable(progrint src/main.cpp
        src/takt/takt.cpp
        src/takt/takt.h
        src/takt/takt_parser.cpp
        src/takt/takt_parser.h)