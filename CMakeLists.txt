cmake_minimum_required(VERSION 3.10)
project(starscourge-db C)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(main main.c)

target_compile_options(main PRIVATE
    -fsanitize=address
    -fno-omit-frame-pointer
    -g
)

target_link_options(main PRIVATE
    -fsanitize=address
)

target_link_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib)
target_link_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib/build)
target_link_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib/external)

target_link_libraries(main PRIVATE auxlib)
target_link_libraries(main PRIVATE glintstone)
