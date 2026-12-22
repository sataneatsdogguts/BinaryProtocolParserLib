cmake_minimum_required(VERSION 3.14)

project(BinaryProtocolParser LANGUAGES C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_library(${PROJECT_NAME} STATIC
    src/protocol.c
)
target_compile_features(${PROJECT_NAME} PUBLIC
    c_std_11
)
target_include_directories(${PROJECT_NAME} PUBLIC
    include
)


enable_testing()

add_executable(test_protocol
    tests/test_protocol.c
)

target_link_libraries(test_protocol PRIVATE
    BinaryProtocolParser
)

add_test(NAME ProtocolTests COMMAND test_protocol)
