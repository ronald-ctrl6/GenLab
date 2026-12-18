cmake_minimum_required(VERSION 3.20)
project(GenLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(GenLab 
    src/main.cpp
    src/conversorTemp.cpp)

target_include_directories(GenLab PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/GENLAB)