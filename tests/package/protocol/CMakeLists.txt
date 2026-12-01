# AT-1/AT-2 (T8.1): projeto externo com acp::protocol; o header público não precisa da lib JSON.
cmake_minimum_required(VERSION 3.25)
project(acp_package_protocol LANGUAGES CXX)

find_package(acp CONFIG REQUIRED COMPONENTS protocol)

add_executable(protocol_user main.cpp)
target_link_libraries(protocol_user PRIVATE acp::protocol)

enable_testing()
add_test(NAME protocol_user COMMAND protocol_user)
