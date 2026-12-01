# Alvos de fuzz (AT-15). Exigem Clang com libFuzzer; ligados pelo preset fuzz.
if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "ACP_BUILD_FUZZ exige Clang com libFuzzer")
endif()

function(acp_add_fuzz_target name)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "" "SOURCES;LIBRARIES")
    add_executable(${name} ${ARG_SOURCES})
    target_link_libraries(${name} PRIVATE ${ARG_LIBRARIES})
    acp_set_warnings(${name})
    acp_set_sanitizers(${name})
    target_link_options(${name} PRIVATE -fsanitize=fuzzer)
endfunction()

acp_add_fuzz_target(fuzz_line_framer SOURCES line_framer_fuzz.cpp LIBRARIES acp::rpc)
acp_add_fuzz_target(fuzz_envelope SOURCES envelope_fuzz.cpp LIBRARIES acp::rpc acp_json_impl)
acp_add_fuzz_target(fuzz_schema SOURCES schema_fuzz.cpp LIBRARIES acp::protocol acp_json_impl)
