// Compilado duas vezes: com a implementação padrão de Callback e com ACP_FORCE_UNIQUE_FUNCTION,
// que força o fallback detail::UniqueFunction (T1.2).

#include "acp/core/callback.hpp"

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>
#include <type_traits>
#include <utility>

using acp::core::Callback;

namespace {

int add_one(int value) {
    return value + 1;
}

#if defined(ACP_FORCE_UNIQUE_FUNCTION)
[[maybe_unused]] constexpr bool expect_fallback = true;
#else
[[maybe_unused]] constexpr bool expect_fallback = false;
#endif

} // namespace

TEST_CASE("Callback uses the expected implementation", "[core][callback]") {
    constexpr bool is_fallback =
        std::is_same_v<Callback<void()>, acp::core::detail::UniqueFunction<void()>>;
#if defined(__cpp_lib_move_only_function)
    CHECK(is_fallback == expect_fallback);
#else
    CHECK(is_fallback);
#endif
}

TEST_CASE("Callback is move-only", "[core][callback]") {
    STATIC_REQUIRE_FALSE(std::is_copy_constructible_v<Callback<void()>>);
    STATIC_REQUIRE(std::is_nothrow_move_constructible_v<Callback<void()>>);
}

TEST_CASE("Callback holds move-only callables and is invocable many times", "[core][callback]") {
    auto counter = std::make_unique<int>(0);
    Callback<int()> fn = [counter = std::move(counter)]() { return ++*counter; };
    REQUIRE(static_cast<bool>(fn));
    CHECK(fn() == 1);
    CHECK(fn() == 2);

    Callback<int()> moved = std::move(fn);
    CHECK(moved() == 3);
}

TEST_CASE("Callback can be tested for emptiness", "[core][callback]") {
    Callback<void()> empty;
    CHECK_FALSE(static_cast<bool>(empty));
    Callback<void()> from_null = nullptr;
    CHECK_FALSE(static_cast<bool>(from_null));

    int (*null_fn)(int) = nullptr;
    Callback<int(int)> from_null_pointer = null_fn;
    CHECK_FALSE(static_cast<bool>(from_null_pointer));

    Callback<int(int)> from_pointer = &add_one;
    REQUIRE(static_cast<bool>(from_pointer));
    CHECK(from_pointer(1) == 2);

    from_pointer = nullptr;
    CHECK_FALSE(static_cast<bool>(from_pointer));
}

TEST_CASE("Callback forwards arguments and move-only parameters", "[core][callback]") {
    Callback<std::string(std::unique_ptr<std::string>, const std::string&)> join =
        [](std::unique_ptr<std::string> owned, const std::string& suffix) {
            return *owned + suffix;
        };
    CHECK(join(std::make_unique<std::string>("a"), "b") == "ab");
}

TEST_CASE("UniqueFunction fallback has the same semantics", "[core][callback]") {
    using Fallback = acp::core::detail::UniqueFunction<int(int)>;
    STATIC_REQUIRE_FALSE(std::is_copy_constructible_v<Fallback>);
    auto offset = std::make_unique<int>(10);
    Fallback fn = [offset = std::move(offset)](int value) { return value + *offset; };
    CHECK(fn(1) == 11);
    CHECK(fn(2) == 12);
    Fallback other;
    CHECK_FALSE(static_cast<bool>(other));
    other.swap(fn);
    CHECK(other(3) == 13);
    CHECK(fn == nullptr);
}

TEST_CASE("Executor accepts tasks", "[core][callback]") {
    Callback<void()> pending;
    acp::core::Executor executor = [&pending](Callback<void()> task) { pending = std::move(task); };
    int ran = 0;
    executor([&ran] { ++ran; });
    CHECK(ran == 0);
    pending();
    CHECK(ran == 1);
}
