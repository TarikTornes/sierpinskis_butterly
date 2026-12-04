cmake_minimum_required(VERSION 3.20)
project(sierpinski CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(sierpinski src/main.cpp src/sierpinski.cpp src/chaos.cpp src/butterfly.cpp)
target_link_libraries(sierpinski PRIVATE raylib)
target_compile_options(sierpinski PRIVATE -Wall -Wextra)
