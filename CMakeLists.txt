cmake_minimum_required(VERSION 3.17)
project(jones3d_gdext LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_subdirectory(godot-cpp)

add_library(jones3d SHARED
    JonesCore.cpp
    JonesCore.h
)

target_include_directories(jones3d PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Libs
)

target_link_libraries(jones3d PRIVATE godot-cpp)
