cmake_minimum_required(VERSION 3.25)
project(untitled4)

set(CMAKE_CXX_STANDARD 17)

add_executable(untitled4 lex.h lex.cpp val.cpp prog3.cpp parserInterp.cpp)
