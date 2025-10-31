cmake_minimum_required(VERSION 3.15)
project(StackTextEditor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(StackTextEditor
    src/main.cpp
    src/Editor.cpp
    src/TextBuffer.cpp
)

target_include_directories(StackTextEditor PRIVATE include)

if (MSVC)
    target_compile_options(StackTextEditor PRIVATE /W4 /permissive-)
else()
    target_compile_options(StackTextEditor PRIVATE -Wall -Wextra -Wpedantic)
endif()
