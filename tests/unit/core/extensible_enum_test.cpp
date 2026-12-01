#include "acp/core/extensible_enum.hpp"

#include <catch2/catch_test_macros.hpp>

#include <optional>
#include <string_view>

namespace {

enum class Kind { read, edit };

} // namespace

template <>
struct acp::core::EnumTraits<Kind> {
    static std::optional<Kind> from_wire(std::string_view text) noexcept {
        if (text == "read") {
            return Kind::read;
        }
        if (text == "edit") {
            return Kind::edit;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(Kind value) noexcept {
        return value == Kind::read ? "read" : "edit";
    }
};

using OpenKind = acp::core::ExtensibleEnum<Kind>;

TEST_CASE("ExtensibleEnum holds a known value", "[core][extensible_enum]") {
    const OpenKind value = Kind::edit;
    CHECK(value.is_known());
    CHECK(value.known() == Kind::edit);
    CHECK_FALSE(value.unknown().has_value());
    CHECK(value.wire() == "edit");
    CHECK(value == Kind::edit);
    CHECK(OpenKind{}.known() == Kind::read);
}

TEST_CASE("ExtensibleEnum maps known wire names to the enum", "[core][extensible_enum]") {
    const auto value = OpenKind::from_wire("read");
    CHECK(value.is_known());
    CHECK(value == OpenKind{Kind::read});
}

TEST_CASE("ExtensibleEnum preserves unknown strings", "[core][extensible_enum]") {
    const auto value = OpenKind::from_wire("x_future");
    CHECK_FALSE(value.is_known());
    CHECK_FALSE(value.known().has_value());
    CHECK(value.unknown() == "x_future");
    CHECK(value.wire() == "x_future");
    CHECK(value == OpenKind::from_wire("x_future"));
    CHECK(value != OpenKind::from_wire("y"));
    CHECK_FALSE(value == Kind::read);
}
