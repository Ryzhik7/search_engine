add_library(search_engine_lib ConverterJSON.cpp InvertedIndex.cpp SearchServer.cpp)

target_include_directories(search_engine_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(search_engine_lib
    PUBLIC
    nlohmann_json::nlohmann_json
)

add_executable(search_engine
    main.cpp
)

target_link_libraries(search_engine
    PRIVATE
    search_engine_lib
)

set_target_properties(search_engine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_BINARY_DIR}"
)