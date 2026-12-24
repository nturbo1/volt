add_library(base
        symbolTable.cpp
        diagnostics.cpp
        source.cpp
)

target_link_libraries(base
    PUBLIC
    compilerOptions
    utils
)
target_include_directories(base
    PUBLIC
    "${CMAKE_SOURCE_DIR}/base/include"
)
