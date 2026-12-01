#include "acp/core/limits.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Limits defaults match the RFC table", "[core][limits]") {
    const acp::core::Limits limits;
    CHECK(limits.max_frame_bytes == 32U * 1024U * 1024U);
    CHECK(limits.max_outbound_queue_bytes == 64U * 1024U * 1024U);
    CHECK(limits.max_pending_calls == 4096U);
    CHECK(limits.max_inflight_requests == 1024U);
    CHECK(limits.max_json_depth == 128U);
    CHECK(limits.max_stray_lines == 64U);
}

TEST_CASE("Limits are configurable per connection", "[core][limits]") {
    acp::core::Limits limits{.max_frame_bytes = 10};
    limits.max_pending_calls = 1;
    CHECK(limits.max_frame_bytes == 10U);
    CHECK(limits.max_pending_calls == 1U);
    CHECK(limits.max_stray_lines == 64U);
    CHECK(limits != acp::core::Limits{});
}
