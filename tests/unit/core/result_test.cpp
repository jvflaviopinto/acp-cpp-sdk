#include "acp/core/result.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <type_traits>

using acp::core::Error;
using acp::core::ErrorKind;
using acp::core::Result;

namespace {

Result<int> half(int value) {
    if (value % 2 != 0) {
        return acp::core::make_error(ErrorKind::invalid_state, "odd");
    }
    return value / 2;
}

} // namespace

TEST_CASE("Result carries a value or an Error", "[core][result]") {
    const auto ok = half(4);
    REQUIRE(ok.has_value());
    CHECK(*ok == 2);

    const auto err = half(3);
    REQUIRE_FALSE(err.has_value());
    CHECK(err.error().kind == ErrorKind::invalid_state);
    CHECK(err.error().message == "odd");
    CHECK_FALSE(err.error().code.has_value());
    CHECK_FALSE(err.error().data.has_value());
}

TEST_CASE("Result<void> works", "[core][result]") {
    const Result<void> ok{};
    CHECK(ok.has_value());
    const Result<void> err = acp::core::make_error(ErrorKind::closed, "x");
    CHECK(err.error().kind == ErrorKind::closed);
}

TEST_CASE("remote Error preserves code and data", "[core][result]") {
    auto data = acp::core::RawJson::parse(R"({"path":"/x"})");
    REQUIRE(data.has_value());
    const Error error{.kind = ErrorKind::remote, .message = "bad", .code = -32602, .data = *data};
    CHECK(error.code == -32602);
    CHECK(error.data->text() == R"({"path":"/x"})");
    CHECK(error
          == Error{.kind = ErrorKind::remote, .message = "bad", .code = -32602, .data = *data});
}

TEST_CASE("every ErrorKind has a stable name", "[core][result]") {
    CHECK(acp::core::to_string(ErrorKind::transport) == "transport");
    CHECK(acp::core::to_string(ErrorKind::invalid_message) == "invalid_message");
    CHECK(acp::core::to_string(ErrorKind::closed) == "closed");
    CHECK(acp::core::to_string(ErrorKind::remote) == "remote");
    CHECK(acp::core::to_string(ErrorKind::cancelled) == "cancelled");
    CHECK(acp::core::to_string(ErrorKind::limit_exceeded) == "limit_exceeded");
    CHECK(acp::core::to_string(ErrorKind::invalid_state) == "invalid_state");
    CHECK(acp::core::to_string(ErrorKind::unsupported) == "unsupported");
}

TEST_CASE("Result is expected<T, Error>", "[core][result]") {
    STATIC_REQUIRE(std::is_same_v<Result<int>, std::expected<int, Error>>);
}
