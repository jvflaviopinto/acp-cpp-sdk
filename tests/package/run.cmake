# Instala o pacote de um diretório de build e compila os projetos externos contra ele.
#   cmake -DBUILD_DIR=build/release -DWORK_DIR=build/package [-DPROJECTS=rpc_only;protocol]
#         [-DEXTRA_PREFIX=<prefixos>] [-DDEPS_DIR=<vcpkg_installed>] -P tests/package/run.cmake
# Os projetos padrão não precisam de dependências: rpc_only e protocol (AT-1, AT-2).
cmake_minimum_required(VERSION 3.25)
foreach(var BUILD_DIR WORK_DIR)
    if(NOT DEFINED ${var})
        message(FATAL_ERROR "Defina -D${var}=...")
    endif()
endforeach()
get_filename_component(BUILD_DIR "${BUILD_DIR}" ABSOLUTE)
get_filename_component(WORK_DIR "${WORK_DIR}" ABSOLUTE)
set(prefix "${WORK_DIR}/prefix")
file(REMOVE_RECURSE "${WORK_DIR}")

function(run)
    execute_process(COMMAND ${ARGN} COMMAND_ECHO STDOUT RESULT_VARIABLE rc)
    if(NOT rc EQUAL 0)
        message(FATAL_ERROR "Falhou (${rc})")
    endif()
endfunction()

run(${CMAKE_COMMAND} --install "${BUILD_DIR}" --prefix "${prefix}" --config Release)

if(NOT DEFINED PROJECTS)
    set(PROJECTS rpc_only protocol)
endif()
set(prefixes "${prefix}")
if(DEFINED EXTRA_PREFIX)
    list(APPEND prefixes ${EXTRA_PREFIX})
endif()
# DEPS_DIR: um vcpkg_installed; cada triplet dentro dele vira prefixo das dependências.
if(DEFINED DEPS_DIR)
    get_filename_component(DEPS_DIR "${DEPS_DIR}" ABSOLUTE)
    file(GLOB triplets LIST_DIRECTORIES true "${DEPS_DIR}/*")
    foreach(triplet IN LISTS triplets)
        get_filename_component(triplet_name "${triplet}" NAME)
        if(IS_DIRECTORY "${triplet}" AND NOT triplet_name STREQUAL "vcpkg")
            list(APPEND prefixes "${triplet}")
        endif()
    endforeach()
endif()
list(JOIN prefixes ";" prefix_arg)
foreach(name IN LISTS PROJECTS)
    set(project "${CMAKE_CURRENT_LIST_DIR}/${name}")
    set(build "${WORK_DIR}/${name}")
    # Direto, sem run(): ${ARGN} quebraria a lista de prefixos nos `;`.
    execute_process(COMMAND ${CMAKE_COMMAND} -S "${project}" -B "${build}" -G Ninja
                            -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=${prefix_arg}"
                    COMMAND_ECHO STDOUT RESULT_VARIABLE rc)
    if(NOT rc EQUAL 0)
        message(FATAL_ERROR "Falhou (${rc})")
    endif()
    run(${CMAKE_COMMAND} --build "${build}")
    run(${CMAKE_CTEST_COMMAND} --test-dir "${build}" --output-on-failure)
endforeach()
