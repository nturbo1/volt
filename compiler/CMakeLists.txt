add_library(compiler
        compiler.cpp
)
target_link_libraries(compiler
        PUBLIC
        base
        compilerOptions
)