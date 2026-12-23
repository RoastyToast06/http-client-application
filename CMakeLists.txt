# Set the minimum required version of CMake and define the project name, version, and programming language.
cmake_minimum_required(VERSION 3.20)
project(gttp VERSION 1.0.0 LANGUAGES CXX)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create an executable target named "gttp" from the source file "main.cpp".
add_executable(gttp 
    src/program.cpp
    src/dns-parsing.cpp
    src/http-handling.cpp
)

# ALso include header files from the includes directory
target_include_directories(gttp PRIVATE includes)
