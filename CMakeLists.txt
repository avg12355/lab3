cmake_minimum_required(VERSION 3.15)
project(lab3_containers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab3 src/main.cpp)
target_include_directories(lab3 PRIVATE include)

if (MSVC)
    target_compile_options(lab3 PRIVATE /W4 /permissive-)
else()
    target_compile_options(lab3 PRIVATE -Wall -Wextra -Wpedantic)
endif()