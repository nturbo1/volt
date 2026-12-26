add_library(C
        scanner.cpp
        parser.cpp
        preprocessor.cpp
        tokenStream.cpp
)
target_link_libraries(C
        PUBLIC
        base
        utils
        compilerOptions
)
target_include_directories(C
        PUBLIC
        include
)

add_subdirectory(tests)