cmake_minimum_required(VERSION 3.10)
project(DependencyResolver)

set(CMAKE_CXX_STANDARD 17)

include_directories(src)
add_executable(resolver src/main.cpp src/graph.cpp)
