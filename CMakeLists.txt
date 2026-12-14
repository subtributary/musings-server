cmake_minimum_required(VERSION 4.0)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

project(musings-server LANGUAGES CXX VERSION 0.1.0)

add_subdirectory(src)
add_subdirectory(tests)
