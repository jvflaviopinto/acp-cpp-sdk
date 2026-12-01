#include "acp/core/raw_json.hpp"

#include "core/json_impl.hpp"

namespace acp::core {

RawJson::RawJson() : text_("null") {}

std::expected<RawJson, Error> RawJson::parse(std::string_view text, std::size_t max_depth) {
    auto value = detail::parse_json(text, max_depth);
    if (!value) {
        return std::unexpected(std::move(value.error()));
    }
    return detail::RawJsonAccess::from_json(*value);
}

} // namespace acp::core
