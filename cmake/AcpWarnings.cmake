# Avisos de REQ-BLD-6.
include_guard(GLOBAL)

function(acp_set_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE
            /W4 /permissive- /utf-8 /Zc:__cplusplus /Zc:preprocessor)
        if(ACP_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor
            # Inicializar só alguns campos de um agregado com designadores é o padrão P13.
            -Wno-missing-field-initializers)
        if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
            # Falsos positivos do GCC com std::expected e std::optional em -O3.
            target_compile_options(${target} PRIVATE -Wno-maybe-uninitialized)
        endif()
        if(ACP_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()
