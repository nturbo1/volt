add_library(utils
        cli.cpp
        vlt_string.cpp
)
target_link_libraries(utils
    PUBLIC
    compilerOptions
)
target_include_directories(utils
    PUBLIC
    "${CMAKE_SOURCE_DIR}/utils/include"
)

add_subdirectory(tests)