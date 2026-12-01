# T2.8: o processo de eco responde por pipe. Uso:
#   cmake -DECHO=<executável> -DWORK_DIR=<dir> -P stdio_echo.cmake
cmake_minimum_required(VERSION 3.25)

set(input "${WORK_DIR}/stdio_echo_input.jsonl")
file(WRITE "${input}"
    "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"echo\",\"params\":{\"x\":1}}\r\n"
    "not json\n"
    "{\"jsonrpc\":\"2.0\",\"method\":\"ignored\"}\n"
    "{\"jsonrpc\":\"2.0\",\"id\":\"b\",\"method\":\"echo\",\"params\":{\"y\":[true,null]}}\n")

execute_process(
    COMMAND "${ECHO}"
    INPUT_FILE "${input}"
    OUTPUT_VARIABLE output
    ERROR_VARIABLE errors
    RESULT_VARIABLE result
    TIMEOUT 30
)

set(expected
    "{\"id\":1,\"jsonrpc\":\"2.0\",\"result\":{\"x\":1}}\n"
    "{\"error\":{\"code\":-32700,\"message\":\"Parse error\"},\"id\":null,\"jsonrpc\":\"2.0\"}\n"
    "{\"id\":\"b\",\"jsonrpc\":\"2.0\",\"result\":{\"y\":[true,null]}}\n")
string(JOIN "" expected ${expected})

if(NOT result EQUAL 0)
    message(FATAL_ERROR "eco terminou com ${result}: ${errors}")
endif()
if(NOT output STREQUAL expected)
    message(FATAL_ERROR "saída inesperada:\n${output}\nesperada:\n${expected}")
endif()
message(STATUS "stdio_echo: ok")
