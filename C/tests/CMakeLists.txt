if(BUILD_TESTING)
    target_sources(exectests
            PRIVATE
            scanner_test.cpp)

    target_link_libraries(exectests
            PRIVATE
            C
    )
endif()