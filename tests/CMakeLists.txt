add_executable(search_engine_tests
    test_sample.cpp
)

target_link_libraries(search_engine_tests
    PRIVATE
    search_engine_lib
    gtest_main
)
target_include_directories(search_engine_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)

include(GoogleTest)
gtest_discover_tests(search_engine_tests)