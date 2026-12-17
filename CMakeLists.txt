cmake_minimum_required(VERSION 4.0)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
# No C++ modules here. GCC module scanning interferes with precompiled headers.
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# vcpkg reads manifest features during project().
option(BUILD_TESTING "Build the tests" ON)
if(BUILD_TESTING)
    list(APPEND VCPKG_MANIFEST_FEATURES tests)
endif()

project(musings-server LANGUAGES CXX VERSION 0.1.0)

add_subdirectory(src)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
