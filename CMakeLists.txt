cmake_minimum_required(VERSION 3.16)
project(takt)

set(CMAKE_CXX_STANDARD 20)

add_executable(tk src/main.cpp
        "src/takt/lexer.cpp"
        "src/takt/lexer.h"
        
         "src/takt/parser.h" "src/takt/parser.cpp" "src/takt/takt.h" "src/takt/vm.h" "src/takt/vm.cpp")