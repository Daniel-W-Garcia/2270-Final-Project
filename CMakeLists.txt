cmake_minimum_required(VERSION 4.3)
project(KnightsTour)

set(CMAKE_CXX_STANDARD 20)

add_executable(KnightsTour
        main.cpp
        KnightGraph.cpp
        KnightGraph.h
        AintItFunnyHowTheKnightMoves.cpp
        AintItFunnyHowTheKnightMoves.h)
