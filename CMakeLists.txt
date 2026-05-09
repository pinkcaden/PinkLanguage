cmake_minimum_required(VERSION 4.0)
project(BestLanguageEver)

set(CMAKE_CXX_STANDARD 20)

add_executable(BestLanguageEver main.cpp
        LexAnalyzer.cpp
        LexAnalyzer.h
        SyntaxAnalyzer.cpp
        SyntaxAnalyzer.h)
