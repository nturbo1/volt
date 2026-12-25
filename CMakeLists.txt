cmake_minimum_required(VERSION 3.20)

project(volt)

include(cmake/configs.cmake)

###################################################################################
###################################### TESTS ######################################
###################################################################################
# Uncomment this if you want to use ctest
# enable_testing()

if(BUILD_TESTING)
    add_executable(exectests
            tests_main.cpp)

    target_include_directories(exectests
            PUBLIC
            "${DEPENDENCIES_DIR}/googletest-1.18.0/googletest/include"
            "${DEPENDENCIES_DIR}/googletest-1.18.0/googlemock/include"
    )

    target_link_libraries(exectests
            PRIVATE
            GTest::gtest_main
    )
endif()

###################################################################################

add_executable(cc cc.cpp)

add_subdirectory(utils)
add_subdirectory(base)
add_subdirectory(C)
add_subdirectory(compiler)
target_link_libraries(cc compiler C base utils)