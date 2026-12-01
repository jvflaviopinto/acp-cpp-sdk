#include "acp/core/raw_json.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>

using acp::core::ErrorKind;
using acp::core::RawJson;

TEST_CASE("RawJson defaults to null", "[core][raw_json]") {
    const RawJson value;
    CHECK(value.is_null());
    CHECK(value.text() == "null");
}

TEST_CASE("RawJson stores compact UTF-8 and preserves the value", "[core][raw_json]") {
    auto value = RawJson::parse("  { \"b\" : [1, 2.5, true, null],\n \"a\": \"\xC3\xA1\" }  ");
    REQUIRE(value.has_value());
    CHECK(value->text() == "{\"a\":\"\xC3\xA1\",\"b\":[1,2.5,true,null]}");
    CHECK(value->text().find('\n') == std::string::npos);
}

TEST_CASE("RawJson equality compares values, not formatting", "[core][raw_json]") {
    auto lhs = RawJson::parse(R"({"x":1,"y":{"z":[]}})");
    auto rhs = RawJson::parse("{ \"y\": { \"z\": [ ] }, \"x\": 1 }");
    REQUIRE(lhs.has_value());
    REQUIRE(rhs.has_value());
    CHECK(*lhs == *rhs);
}

TEST_CASE("RawJson rejects invalid JSON", "[core][raw_json]") {
    for (const char* text : {"", "{", "[1,]", "{\"a\":}", "nul", "1 2", "\"\xFF\""}) {
        auto value = RawJson::parse(text);
        REQUIRE_FALSE(value.has_value());
        CHECK(value.error().kind == ErrorKind::invalid_message);
    }
}

TEST_CASE("RawJson enforces the nesting limit", "[core][raw_json]") {
    const std::string at_limit = std::string(4, '[') + std::string(4, ']');
    CHECK(RawJson::parse(at_limit, 4).has_value());

    const std::string too_deep = std::string(5, '[') + std::string(5, ']');
    auto rejected = RawJson::parse(too_deep, 4);
    REQUIRE_FALSE(rejected.has_value());
    CHECK(rejected.error().kind == ErrorKind::invalid_message);

    // Colchetes dentro de strings não contam.
    CHECK(RawJson::parse(R"(["[[[[[[[[", "\"]]]]"])", 1).has_value());
}

TEST_CASE("RawJson default depth limit is 128", "[core][raw_json]") {
    const std::string ok = std::string(128, '[') + std::string(128, ']');
    CHECK(RawJson::parse(ok).has_value());
    const std::string deep = std::string(129, '[') + std::string(129, ']');
    CHECK_FALSE(RawJson::parse(deep).has_value());
}
