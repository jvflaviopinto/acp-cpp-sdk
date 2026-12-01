# Instalação e exportação por componentes (REQ-BLD-5).
include_guard(GLOBAL)
include(CMakePackageConfigHelpers)
include(GNUInstallDirs)

set(ACP_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/acp")

# Instala um alvo como componente: acp-<component>-targets.cmake, namespace acp::.
function(acp_install_component component target)
    install(TARGETS ${target}
        EXPORT acp-${component}-targets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )
    install(EXPORT acp-${component}-targets
        NAMESPACE acp::
        DESTINATION ${ACP_INSTALL_CMAKEDIR}
    )
endfunction()

function(acp_install_package)
    configure_package_config_file(
        "${PROJECT_SOURCE_DIR}/cmake/acpConfig.cmake.in"
        "${PROJECT_BINARY_DIR}/acpConfig.cmake"
        INSTALL_DESTINATION ${ACP_INSTALL_CMAKEDIR}
    )
    # Enquanto 0.x, versões menores podem quebrar a API (REQ-BLD-8).
    if(PROJECT_VERSION_MAJOR EQUAL 0)
        set(_compat SameMinorVersion)
    else()
        set(_compat SameMajorVersion)
    endif()
    write_basic_package_version_file(
        "${PROJECT_BINARY_DIR}/acpConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY ${_compat}
    )
    install(FILES
        "${PROJECT_BINARY_DIR}/acpConfig.cmake"
        "${PROJECT_BINARY_DIR}/acpConfigVersion.cmake"
        DESTINATION ${ACP_INSTALL_CMAKEDIR}
    )
    install(FILES "${PROJECT_SOURCE_DIR}/LICENSE"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/doc/acp")
endfunction()
