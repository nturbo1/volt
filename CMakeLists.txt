cmake_minimum_required(VERSION 3.20)

project(volt)

include(cmake/configs.cmake)

add_executable(cc cc.cpp)

add_subdirectory(utils)
add_subdirectory(base)
add_subdirectory(C)
add_subdirectory(compiler)
target_link_libraries(cc compiler C base utils)