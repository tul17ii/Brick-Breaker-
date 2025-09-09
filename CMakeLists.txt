cmake_minimum_required(VERSION 3.10)

# Force MinGW compiler
set(CMAKE_C_COMPILER "C:/mingw64/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "C:/mingw64/bin/g++.exe")

project(BrickBreaker)

# Specify C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include directories
include_directories(
    "C:/mingw64/include"
)

# Add executable
add_executable(BrickBreaker app_clean.cpp)

# Link libraries
target_link_libraries(BrickBreaker 
    opengl32
    glu32
    freeglut
)