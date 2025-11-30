cmake_minimum_required(VERSION 3.20)
project(compression_drogon)

set(CMAKE_CXX_STANDARD 20)

find_package(Drogon CONFIG REQUIRED)

add_executable(compression
    main.cc
    src/cpp/helpers.cpp
    src/cpp/huffman.cpp
    src/cpp/decode.cpp
    src/cpp/encode.cpp
    src/cpp/node.cpp
)
target_link_libraries(compression PRIVATE Drogon::Drogon)

# target_include_directories(compression PRIVATE ${CMAKE_SOURCE_DIR}/src/header)
