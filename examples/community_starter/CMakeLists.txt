cmake_minimum_required(VERSION 3.16)
project(MantleStarterPlugin VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Point MANTLE_SDK_DIR to MantleBDS's sdk/include directory
set(MANTLE_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../sdk/include" CACHE PATH "Path to MantleBDS sdk/include")

add_library(MantleStarterPlugin SHARED
    src/Main.cpp
)

set_target_properties(MantleStarterPlugin PROPERTIES
    PREFIX ""
    OUTPUT_NAME "MantleStarterPlugin"
)

target_include_directories(MantleStarterPlugin PRIVATE "${MANTLE_SDK_DIR}")
target_compile_options(MantleStarterPlugin PRIVATE -Wall -Wextra -O2 -fPIC)
