# Opções de build da seção 9 da RFC-0001.
include_guard(GLOBAL)
include(GNUInstallDirs)

option(ACP_BUILD_TESTS "Compila os testes e registra no ctest" OFF)
option(ACP_BUILD_EXAMPLES "Compila os exemplos" OFF)
option(ACP_BUILD_QT "Compila acp::qt" OFF)
option(ACP_BUILD_ASIO "Compila acp::asio" OFF)
option(ACP_ASIO_USE_BOOST "Usa Boost.Asio e habilita ProcessTransport" OFF)
option(ACP_QT_WITH_QCORO "Habilita co_await no adaptador Qt" OFF)
option(ACP_WARNINGS_AS_ERRORS "Trata avisos como erro; ligado no CI" OFF)

# Usadas pelos presets asan, tsan e fuzz; não fazem parte da tabela pública de opções.
set(ACP_SANITIZERS "" CACHE STRING "Lista de sanitizers: address, undefined, thread, fuzzer")
option(ACP_BUILD_FUZZ "Compila os alvos de fuzz (exige Clang com libFuzzer)" OFF)

foreach(_acp_adapter IN ITEMS QT ASIO)
    if(ACP_BUILD_${_acp_adapter})
        string(TOLOWER "${_acp_adapter}" _acp_dir)
        if(NOT EXISTS "${PROJECT_SOURCE_DIR}/adapters/${_acp_dir}/CMakeLists.txt")
            message(FATAL_ERROR "ACP_BUILD_${_acp_adapter}=ON, mas o adaptador ainda não existe")
        endif()
    endif()
endforeach()

if(ACP_ASIO_USE_BOOST AND NOT ACP_BUILD_ASIO)
    message(FATAL_ERROR "ACP_ASIO_USE_BOOST exige ACP_BUILD_ASIO=ON")
endif()
if(ACP_QT_WITH_QCORO AND NOT ACP_BUILD_QT)
    message(FATAL_ERROR "ACP_QT_WITH_QCORO exige ACP_BUILD_QT=ON")
endif()
