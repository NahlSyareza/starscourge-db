cmake_minimum_required(VERSION 3.16)
project(glintstone C)

set(UNIVERSAL_COLLAPSE "$ENV{USERPROFILE}/dev/bin")

foreach(CONFIG_TYPE Debug Release RelWithDebInfo MiniSizeRel)
    string(TOUPPER "${CONFIG_TYPE}" CONFIG_UPPER)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${UNIVERSAL_COLLAPSE}")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${UNIVERSAL_COLLAPSE}/lib")
endforeach()

add_library(glintstone SHARED glintstone.c)

target_include_directories(glintstone PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

if(MSVC)
    target_link_directories(glintstone PRIVATE "${UNIVERSAL_COLLAPSE}/lib")
    target_link_libraries(glintstone PRIVATE auxlib)

    target_compile_options(glintstone PRIVATE /W4)
else()
    target_compile_options(glintstone PRIVATE -O2 -Wall -Wextra)
endif()