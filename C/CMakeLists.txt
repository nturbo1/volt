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

add_subdirectory(tests)