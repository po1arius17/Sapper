cmake_minimum_required(VERSION 3.10)
project(SAPPER LANGUAGES C)

add_executable(main main.c src/field.c src/mines.c)
target_include_directories(main PUBLIC headers)