# AT-1 (parcial em T0.5): projeto externo que só linka acp::rpc.
cmake_minimum_required(VERSION 3.25)
project(acp_package_rpc_only LANGUAGES CXX)

find_package(acp CONFIG REQUIRED COMPONENTS rpc)

if(TARGET acp::protocol)
    message(FATAL_ERROR "COMPONENTS rpc não deveria importar acp::protocol")
endif()

add_executable(rpc_only main.cpp)
target_link_libraries(rpc_only PRIVATE acp::rpc)

enable_testing()
add_test(NAME rpc_only COMMAND rpc_only)
