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
target_link_libraries(acp_test_support PUBLIC acp::rpc PRIVATE nlohmann_json::nlohmann_json)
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
    LIBRARIES acp::rpc acp_test_support
)
