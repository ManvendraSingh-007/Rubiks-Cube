cmake_minimum_required(VERSION 3.15)
project(RubiksCube VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

add_executable(rubiks
  src/main.cpp
  src/cube.cpp
  src/cubeIO.cpp
  src/cubeCLI.cpp
)
