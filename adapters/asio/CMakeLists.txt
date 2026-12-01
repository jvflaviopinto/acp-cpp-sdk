# acp::asio (seção 8.2): executor por strand, StreamTransport e operações com completion tokens.
# Asio standalone por padrão; Boost.Asio (e ProcessTransport) com ACP_ASIO_USE_BOOST.

if(ACP_ASIO_USE_BOOST)
    find_package(Boost CONFIG REQUIRED COMPONENTS process)
    add_library(acp_asio STATIC src/process_transport.cpp)
    target_link_libraries(acp_asio PUBLIC acp::protocol Boost::process)
    target_compile_definitions(acp_asio PUBLIC ACP_ASIO_USE_BOOST)
else()
    find_package(asio CONFIG REQUIRED) # versão verificada em config.hpp
    add_library(acp_asio INTERFACE)
    target_link_libraries(acp_asio INTERFACE acp::protocol asio::asio)
endif()
add_library(acp::asio ALIAS acp_asio)
set_target_properties(acp_asio PROPERTIES EXPORT_NAME asio)
if(ACP_ASIO_USE_BOOST)
    target_include_directories(acp_asio PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
    acp_set_warnings(acp_asio)
    acp_set_sanitizers(acp_asio)
else()
    target_include_directories(acp_asio INTERFACE
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
endif()

acp_install_component(asio acp_asio)
install(DIRECTORY include/acp/asio DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/acp)

if(ACP_BUILD_TESTS)
    find_package(Catch2 3 CONFIG REQUIRED)
    include(Catch)
    add_executable(acp_asio_tests tests/asio_test.cpp)
    target_link_libraries(acp_asio_tests PRIVATE acp::asio Catch2::Catch2WithMain)
    target_include_directories(acp_asio_tests PRIVATE "${PROJECT_SOURCE_DIR}/examples")
    if(TARGET echo_agent)
        target_compile_definitions(acp_asio_tests PRIVATE ACP_ECHO_AGENT="$<TARGET_FILE:echo_agent>")
        add_dependencies(acp_asio_tests echo_agent)
    endif()
    if(WIN32)
        target_compile_definitions(acp_asio_tests PRIVATE _WIN32_WINNT=0x0A00)
    endif()
    acp_set_warnings(acp_asio_tests)
    acp_set_sanitizers(acp_asio_tests)
    catch_discover_tests(acp_asio_tests TEST_PREFIX "asio/" DISCOVERY_MODE PRE_TEST)
endif()
