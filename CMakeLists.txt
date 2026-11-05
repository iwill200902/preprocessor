cmake_minimum_required(VERSION 3.20)
project(preprocessor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(pp src/main.cpp)
target_compile_options(pp PRIVATE -Wall -Wextra -Wpedantic)
