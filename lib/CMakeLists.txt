cmake_minimum_required(VERSION 3.16)
project(glintstone C)

add_library(glintstone SHARED glintstone.c)

target_include_directories(glintstone PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

target_compile_options(glintstone PRIVATE -O2 -Wall -Wextra)
