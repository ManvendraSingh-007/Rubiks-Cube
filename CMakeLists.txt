cmake_minimum_required(VERSION 3.10)
project(RubiksCube)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add all .cpp files
add_executable(rubiks
    main.cpp
    cube.cpp
    cubeIO.cpp
    cubeCLI.cpp
)
