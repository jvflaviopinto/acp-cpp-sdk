cmake_minimum_required(VERSION 3.25)

# A versão vive só aqui; o workflow de release confere a tag contra esta linha.
project(acp VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(AcpOptions)
include(AcpWarnings)
include(AcpSanitizers)
include(AcpInstall)

find_package(nlohmann_json 3.11 CONFIG REQUIRED)

# Alvo interno, não instalado: dá a acp::rpc e acp::protocol acesso a src/core/json_impl.hpp,
# o único header que inclui a biblioteca JSON (REQ-BLD-4, ADR-0002).
add_library(acp_json_impl INTERFACE)
target_include_directories(acp_json_impl INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(acp_json_impl INTERFACE nlohmann_json::nlohmann_json)

# acp::rpc: tipos utilitários, transporte, framing e Peer. Não conhece ACP (seção 4).
add_library(acp_rpc STATIC
    src/core/json_impl.cpp
    src/core/raw_json.cpp
    src/core/result.cpp
    src/core/version.cpp
    src/rpc/codec.cpp
    src/rpc/envelope.cpp
    src/rpc/peer.cpp
    src/transport/line_framer.cpp
    src/transport/memory_transport.cpp
    src/transport/stdio_transport.cpp
)
add_library(acp::rpc ALIAS acp_rpc)
target_include_directories(acp_rpc PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
target_compile_features(acp_rpc PUBLIC cxx_std_23)
target_compile_definitions(acp_rpc PRIVATE ACP_VERSION_STRING="${PROJECT_VERSION}")
target_link_libraries(acp_rpc PRIVATE $<BUILD_INTERFACE:acp_json_impl>)
set_target_properties(acp_rpc PROPERTIES EXPORT_NAME rpc OUTPUT_NAME acp_rpc)
acp_set_warnings(acp_rpc)
acp_set_sanitizers(acp_rpc)

# acp::protocol: tipos e codecs ACP, cliente e agente. Depende de acp::rpc (seção 4).
add_library(acp_protocol STATIC
    src/agent/agent.cpp
    src/client/client.cpp
    src/client/reducer.cpp
    src/schema/codecs_1.cpp
    src/schema/codecs_2.cpp
    src/schema/codecs_3.cpp
    src/schema/codecs_4.cpp
)
add_library(acp::protocol ALIAS acp_protocol)
target_link_libraries(acp_protocol PUBLIC acp::rpc PRIVATE $<BUILD_INTERFACE:acp_json_impl>)
set_target_properties(acp_protocol PROPERTIES EXPORT_NAME protocol OUTPUT_NAME acp_protocol)
acp_set_warnings(acp_protocol)
if(MSVC)
    # Os codecs gerados passam do limite padrão de seções de um objeto.
    target_compile_options(acp_protocol PRIVATE /bigobj)
endif()
acp_set_sanitizers(acp_protocol)

acp_install_component(rpc acp_rpc)
acp_install_component(protocol acp_protocol)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
acp_install_package()

if(ACP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(ACP_BUILD_FUZZ)
    add_subdirectory(tests/fuzz)
endif()

if(ACP_BUILD_EXAMPLES AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/CMakeLists.txt")
    add_subdirectory(examples)
endif()

if(ACP_BUILD_QT)
    add_subdirectory(adapters/qt)
endif()

if(ACP_BUILD_ASIO)
    add_subdirectory(adapters/asio)
endif()
