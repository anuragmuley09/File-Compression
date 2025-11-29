cmake_minimum_required(VERSION 3.20)
project(compression_drogon)

set(CMAKE_CXX_STANDARD 20)

find_package(Drogon CONFIG REQUIRED)

add_executable(compression
    main.cc
    helpers.cpp
    huffman.cpp
    decode.cpp
    encode.cpp
    node.cpp
)
target_link_libraries(compression PRIVATE Drogon::Drogon)
