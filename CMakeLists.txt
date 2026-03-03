cmake_minimum_required(VERSION 3.20)

project(MyProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(LowLatencyCpp
    src/main.cpp
)

target_include_directories(LowLatencyCpp PRIVATE include)

# Enable warnings (important for clean code)
if (CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(LowLatencyCpp PRIVATE -Wall -Wextra -Wpedantic -O2)
endif()
