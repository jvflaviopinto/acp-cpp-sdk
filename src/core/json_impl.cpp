#include "core/json_impl.hpp"

#include <exception>

namespace acp::core::detail {

std::size_t json_nesting_depth(std::string_view text, std::size_t limit) noexcept {
    std::size_t depth = 0;
    std::size_t deepest = 0;
    bool in_string = false;
    bool escaped = false;
    for (const char ch : text) {
        if (in_string) {
            if (escaped) {
                escaped = false;
            } else if (ch == '\\') {
                escaped = true;
            } else if (ch == '"') {
                in_string = false;
            }
            continue;
        }
        switch (ch) {
        case '"':
            in_string = true;
            break;
        case '[':
        case '{':
            ++depth;
            if (depth > deepest) {
                deepest = depth;
                if (deepest > limit) {
                    return deepest;
                }
            }
            break;
        case ']':
        case '}':
            if (depth > 0) {
                --depth;
            }
            break;
        default:
            break;
        }
    }
    return deepest;
}

Result<Json> parse_json(std::string_view text, std::size_t max_depth) {
    if (json_nesting_depth(text, max_depth) > max_depth) {
        return make_error(ErrorKind::invalid_message, "aninhamento JSON excede o limite");
    }
    Json value = Json::parse(text.begin(), text.end(), nullptr, /*allow_exceptions=*/false);
    if (value.is_discarded()) {
        return make_error(ErrorKind::invalid_message, "texto não é JSON válido");
    }
    return value;
}

std::string dump_json(const Json& value) {
    try {
        // O parser já rejeita UTF-8 malformado; `replace` só protege valores montados em código.
        return value.dump(-1, ' ', /*ensure_ascii=*/false, Json::error_handler_t::replace);
    } catch (const std::exception&) {
        return "null";
    }
}

} // namespace acp::core::detail
