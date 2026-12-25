if(BUILD_TESTING)
    target_sources(exectests
            PRIVATE
            cli_test.cpp)

    target_link_libraries(exectests
        PRIVATE
        utils
    )
endif()