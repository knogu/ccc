cmake_minimum_required(VERSION 3.29)
project(ccc C)

set(CMAKE_C_STANDARD 11)

add_executable(ccc main.c
        parse.c
        gen.c
        tokenize.c
        tokenize.h
        parse.h
        gen.h)
