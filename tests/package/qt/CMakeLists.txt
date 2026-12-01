# T8.1: projeto externo com o componente qt.
cmake_minimum_required(VERSION 3.25)
project(acp_package_qt LANGUAGES CXX)

find_package(acp CONFIG REQUIRED COMPONENTS qt)

add_executable(qt_user main.cpp)
target_link_libraries(qt_user PRIVATE acp::qt)

enable_testing()
add_test(NAME qt_user COMMAND qt_user)
