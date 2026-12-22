cmake_minimum_required(VERSION 3.14)

project(BinaryProtocolParser LANGUAGES C)

add_library(${PROJECT_NAME} STATIC
    src/protocol.c
)
target_compile_features(${PROJECT_NAME} PUBLIC
    c_std_11
)
target_include_directories(${PROJECT_NAME} PUBLIC
    include
)

