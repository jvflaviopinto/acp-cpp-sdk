#include "acp/core/version.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string_view>

TEST_CASE("library_version returns the CMake project version", "[core][version]") {
    CHECK(acp::core::library_version() == std::string_view{ACP_TEST_PROJECT_VERSION});
}
