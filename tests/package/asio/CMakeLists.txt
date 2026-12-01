# T8.1: projeto externo com o componente asio.
cmake_minimum_required(VERSION 3.25)
project(acp_package_asio LANGUAGES CXX)

find_package(acp CONFIG REQUIRED COMPONENTS asio)

add_executable(asio_user main.cpp)
target_link_libraries(asio_user PRIVATE acp::asio)
if(WIN32)
    target_compile_definitions(asio_user PRIVATE _WIN32_WINNT=0x0A00)
endif()

enable_testing()
add_test(NAME asio_user COMMAND asio_user)
