# Instala o pacote de um diretório de build e compila os projetos externos contra ele.
#   cmake -DBUILD_DIR=build/release -DWORK_DIR=build/package -P tests/package/run.cmake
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

file(GLOB projects LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")
foreach(project IN LISTS projects)
    if(NOT IS_DIRECTORY "${project}" OR NOT EXISTS "${project}/CMakeLists.txt")
        continue()
    endif()
    get_filename_component(name "${project}" NAME)
    set(build "${WORK_DIR}/${name}")
    run(${CMAKE_COMMAND} -S "${project}" -B "${build}" -G Ninja
        -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=${prefix}")
    run(${CMAKE_COMMAND} --build "${build}")
    run(${CMAKE_CTEST_COMMAND} --test-dir "${build}" --output-on-failure)
endforeach()
