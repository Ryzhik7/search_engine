add_executable(search_engine main.cpp ConverterJSON.cpp InvertedIndex.cpp SearchServer.cpp)
target_include_directories(search_engine PRIVATE ${CMAKE_SOURCE_DIR}/include)