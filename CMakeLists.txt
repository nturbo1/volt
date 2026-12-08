cmake_minimum_required(VERSION 3.20)

project(volt)

include(cmake/configs.cmake)

add_executable(cc cc.cpp)

add_subdirectory(utils)
add_subdirectory(frontend)
target_link_libraries(cc utils frontend)