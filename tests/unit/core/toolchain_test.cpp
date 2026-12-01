// Confirma os recursos de C++23 de que o SDK depende em cada compilador da matriz de CI
// (REQ-BLD-1, questão Q2 da RFC). Falhar aqui significa compilador abaixo do mínimo.

#include <catch2/catch_test_macros.hpp>

#include <expected>
#include <functional>
#include <string>
#include <version>

#if !defined(__cpp_lib_expected) || __cpp_lib_expected < 202202L
#error "std::expected (C++23) é obrigatório; o compilador ou a biblioteca padrão está abaixo do mínimo"
#endif

TEST_CASE("std::expected is available", "[core][toolchain]") {
    const std::expected<int, std::string> ok{42};
    const std::expected<int, std::string> err{std::unexpected{std::string{"x"}}};
    CHECK(ok.value() == 42);
    CHECK_FALSE(err.has_value());
}

TEST_CASE("move_only_function availability is reported", "[core][toolchain]") {
#if defined(__cpp_lib_move_only_function)
    SUCCEED("std::move_only_function disponível");
#else
    SUCCEED("std::move_only_function ausente; core::Callback usará o fallback (REQ-CORE-2)");
#endif
}
