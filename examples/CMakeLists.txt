# Exemplos (ACP_BUILD_EXAMPLES). echo_agent também é usado pelos testes do adaptador Qt e pelo TCK.

function(acp_add_example name)
    add_executable(${name} ${ARGN})
    target_link_libraries(${name} PRIVATE acp::protocol)
    acp_set_warnings(${name})
    acp_set_sanitizers(${name})
endfunction()

acp_add_example(echo_agent echo_agent/main.cpp)
acp_add_example(minimal_client minimal_client/main.cpp)
