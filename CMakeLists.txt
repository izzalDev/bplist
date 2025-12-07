cmake_minimum_required(VERSION 3.10)

project(bplist C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(LIBRARY_SOURCES
    src/parser.c
)

add_library(bplist_lib SHARED ${LIBRARY_SOURCES})

target_include_directories(bplist_lib
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set(EXAMPLE_SOURCES
    example/main.c
)

add_executable(bplist_example ${EXAMPLE_SOURCES})
target_link_libraries(bplist_example PRIVATE bplist_lib)
