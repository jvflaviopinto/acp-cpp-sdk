#include "acp/core/strong_id.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <type_traits>
#include <unordered_set>

namespace {

struct SessionTag {};
struct ToolTag {};
using SessionId = acp::core::StrongId<SessionTag>;
using ToolId = acp::core::StrongId<ToolTag>;

} // namespace

TEST_CASE("StrongId has no implicit conversions", "[core][strong_id]") {
    STATIC_REQUIRE_FALSE(std::is_convertible_v<std::string, SessionId>);
    STATIC_REQUIRE_FALSE(std::is_convertible_v<const char*, SessionId>);
    STATIC_REQUIRE_FALSE(std::is_convertible_v<SessionId, ToolId>);
    STATIC_REQUIRE_FALSE(std::is_constructible_v<ToolId, SessionId>);
    STATIC_REQUIRE(std::is_constructible_v<SessionId, std::string>);
}

TEST_CASE("StrongId compares and hashes by value", "[core][strong_id]") {
    const SessionId a{"a"};
    const SessionId b{"b"};
    CHECK(a == SessionId{"a"});
    CHECK(a != b);
    CHECK(a < b);
    CHECK(a.value() == "a");
    CHECK(SessionId{}.value().empty());

    std::unordered_set<SessionId> set{a, b, SessionId{"a"}};
    CHECK(set.size() == 2);
    CHECK(set.contains(SessionId{"b"}));
}
