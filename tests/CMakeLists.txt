find_package(Catch2 3 CONFIG REQUIRED)
include(Catch)

# Um executável por área (tests/unit/<área>/), com um arquivo de teste por unidade.
# Nomes de TEST_CASE em ASCII: o ctest os repassa como filtro, e o console do Windows
# corrompe caracteres acentuados.
function(acp_add_unit_test area)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "" "SOURCES;LIBRARIES")
    set(target acp_unit_${area})
    add_executable(${target} ${ARG_SOURCES})
    target_link_libraries(${target} PRIVATE ${ARG_LIBRARIES} Catch2::Catch2WithMain)
    target_compile_definitions(${target} PRIVATE ACP_TEST_PROJECT_VERSION="${PROJECT_VERSION}")
    acp_set_warnings(${target})
    acp_set_sanitizers(${target})
    # PRE_TEST: a descoberta roda no ctest, não no build, o que evita depender do ambiente de
    # execução (DLLs do ASan no Windows, por exemplo) durante a compilação.
    catch_discover_tests(${target} TEST_PREFIX "${area}/" DISCOVERY_MODE PRE_TEST)
endfunction()

find_package(nlohmann_json 3.11 CONFIG REQUIRED)

# Utilitários de teste: executor manual e scripted_peer (seção 10).
add_library(acp_test_support STATIC support/scripted_peer.cpp)
target_include_directories(acp_test_support PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(acp_test_support PUBLIC acp::rpc nlohmann_json::nlohmann_json)
acp_set_warnings(acp_test_support)
acp_set_sanitizers(acp_test_support)

acp_add_unit_test(core
    SOURCES
        unit/core/callback_test.cpp
        unit/core/extensible_enum_test.cpp
        unit/core/limits_test.cpp
        unit/core/raw_json_test.cpp
        unit/core/result_test.cpp
        unit/core/strong_id_test.cpp
        unit/core/toolchain_test.cpp
        unit/core/version_test.cpp
    LIBRARIES acp::rpc
)

# Os mesmos testes de Callback com o fallback forçado (T1.2, REQ-CORE-2).
acp_add_unit_test(core_fallback
    SOURCES unit/core/callback_test.cpp
    LIBRARIES acp::rpc
)
target_compile_definitions(acp_unit_core_fallback PRIVATE ACP_FORCE_UNIQUE_FUNCTION)

acp_add_unit_test(transport
    SOURCES
        unit/transport/line_framer_test.cpp
        unit/transport/memory_transport_test.cpp
        unit/transport/scripted_peer_test.cpp
        unit/transport/stdio_transport_test.cpp
    LIBRARIES acp::rpc acp_test_support
)

acp_add_unit_test(rpc
    SOURCES
        unit/rpc/envelope_test.cpp
        unit/rpc/peer_call_test.cpp
        unit/rpc/peer_cancel_test.cpp
        unit/rpc/peer_dispatch_test.cpp
        unit/rpc/peer_lifecycle_test.cpp
        unit/rpc/peer_limits_test.cpp
        unit/rpc/peer_trace_test.cpp
    LIBRARIES acp::rpc acp_test_support acp_json_impl
)

# T2.8: processo de eco por pipe.
add_executable(acp_stdio_echo integration/stdio_echo_main.cpp)
target_link_libraries(acp_stdio_echo PRIVATE acp::rpc)
acp_set_warnings(acp_stdio_echo)
acp_set_sanitizers(acp_stdio_echo)
add_test(NAME integration/stdio_echo
    COMMAND ${CMAKE_COMMAND} -DECHO=$<TARGET_FILE:acp_stdio_echo>
            -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}
            -P ${CMAKE_CURRENT_SOURCE_DIR}/integration/stdio_echo.cmake)

acp_add_unit_test(schema
    SOURCES
        unit/schema/roundtrip_test.cpp
        unit/schema/tolerance_test.cpp
    LIBRARIES acp::protocol acp_json_impl
)
if(MSVC)
    target_compile_options(acp_unit_schema PRIVATE /bigobj)
endif()

acp_add_unit_test(client
    SOURCES
        unit/client/client_test.cpp
        unit/client/reducer_test.cpp
    LIBRARIES acp::protocol acp_test_support
)

acp_add_unit_test(agent
    SOURCES unit/agent/agent_test.cpp
    LIBRARIES acp::protocol acp_test_support
)

# AT-11, AT-12 e AT-17: loopback e sessão gravada.
acp_add_unit_test(integration
    SOURCES
        conformance/scripted_session_test.cpp
        integration/loopback_test.cpp
    LIBRARIES acp::protocol acp_test_support
)
target_compile_definitions(acp_unit_integration
    PRIVATE ACP_FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/conformance/fixtures")
