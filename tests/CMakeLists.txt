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

acp_add_unit_test(core
    SOURCES
        unit/core/toolchain_test.cpp
        unit/core/version_test.cpp
    LIBRARIES acp::rpc
)
