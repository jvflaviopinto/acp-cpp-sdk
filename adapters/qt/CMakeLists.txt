# acp::qt (seção 8.1): executor, ProcessTransport, AgentClient e SessionModel. Só Qt6::Core.
find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

add_library(acp_qt STATIC
    include/acp/qt/agent_client.hpp
    include/acp/qt/executor.hpp
    include/acp/qt/process_transport.hpp
    include/acp/qt/session_model.hpp
    src/agent_client.cpp
    src/executor.cpp
    src/process_transport.cpp
    src/session_model.cpp
)
add_library(acp::qt ALIAS acp_qt)
set_target_properties(acp_qt PROPERTIES AUTOMOC ON EXPORT_NAME qt OUTPUT_NAME acp_qt)
target_include_directories(acp_qt PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
target_link_libraries(acp_qt PUBLIC acp::protocol Qt6::Core)
acp_set_warnings(acp_qt)
acp_set_sanitizers(acp_qt)

acp_install_component(qt acp_qt)
install(DIRECTORY include/acp/qt DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/acp
    PATTERN "coro.hpp" EXCLUDE)
if(ACP_QT_WITH_QCORO)
    install(FILES include/acp/qt/coro.hpp DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/acp/qt)
endif()

if(ACP_BUILD_TESTS)
    find_package(Catch2 3 CONFIG REQUIRED)
    include(Catch)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    add_executable(acp_qt_tests
        tests/main.cpp
        tests/agent_client_test.cpp
        tests/executor_test.cpp
        tests/session_model_test.cpp
        tests/process_tree_test.cpp
        tests/coro_lifetime_test.cpp
    )
    if(ACP_QT_WITH_QCORO)
        target_sources(acp_qt_tests PRIVATE tests/coro_test.cpp)
    endif()
    set_target_properties(acp_qt_tests PROPERTIES AUTOMOC ON)
    target_link_libraries(acp_qt_tests PRIVATE acp::qt Qt6::Test Catch2::Catch2 acp_test_support)
    # Lançador de teste que imita o npx: inicia um filho e ignora o stdin.
    add_executable(acp_qt_tree_helper tests/tree_helper.cpp)
    target_link_libraries(acp_qt_tree_helper PRIVATE Qt6::Core)
    target_compile_definitions(acp_qt_tests PRIVATE
        ACP_TREE_HELPER="$<TARGET_FILE:acp_qt_tree_helper>")
    add_dependencies(acp_qt_tests acp_qt_tree_helper)
    if(TARGET echo_agent)
        target_compile_definitions(acp_qt_tests PRIVATE ACP_ECHO_AGENT="$<TARGET_FILE:echo_agent>")
        add_dependencies(acp_qt_tests echo_agent)
    endif()
    acp_set_warnings(acp_qt_tests)
    acp_set_sanitizers(acp_qt_tests)
    # No Windows, as DLLs do Qt precisam estar no PATH para listar e rodar os testes.
    set(acp_qt_bin "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_BINS}")
    catch_discover_tests(acp_qt_tests TEST_PREFIX "qt/" DISCOVERY_MODE PRE_TEST
        DL_PATHS "${acp_qt_bin}"
        PROPERTIES ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:${acp_qt_bin}")
endif()
