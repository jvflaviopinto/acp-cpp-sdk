#include "acp/rpc/codec.hpp"

#include "core/json_impl.hpp"

#include <string>

namespace acp::rpc {

namespace {

// JSON Pointer (RFC 6901): `~` vira `~0` e `/` vira `~1`.
std::string escape_pointer(std::string_view segment) {
    std::string out;
    out.reserve(segment.size());
    for (const char ch : segment) {
        if (ch == '~') {
            out += "~0";
        } else if (ch == '/') {
            out += "~1";
        } else {
            out += ch;
        }
    }
    return out;
}

} // namespace

void DecodeContext::push(std::string_view key) {
    segments_.push_back(escape_pointer(key));
}

void DecodeContext::push(std::size_t index) {
    segments_.push_back(std::to_string(index));
}

void DecodeContext::pop() noexcept {
    if (!segments_.empty()) {
        segments_.pop_back();
    }
}

std::string DecodeContext::path() const {
    std::string out;
    for (const auto& segment : segments_) {
        out += '/';
        out += segment;
    }
    return out;
}

core::Error DecodeContext::error(std::string_view reason) const {
    const auto where = path();
    core::detail::Json data = core::detail::Json::object();
    data["path"] = where;
    return core::Error{.kind = core::ErrorKind::invalid_message,
                       .message = "campo inválido em '" + where + "': " + std::string{reason},
                       .code = std::nullopt,
                       .data = core::detail::RawJsonAccess::from_json(data)};
}

void DecodeContext::warn(std::string_view reason) {
    warnings_.push_back(path() + ": " + std::string{reason});
}

core::RawJson to_raw(const JsonValue& value) {
    return core::detail::RawJsonAccess::from_json(value.json);
}

void assign_raw(JsonValue& out, const core::RawJson& raw) {
    out.json = core::detail::RawJsonAccess::to_json(raw);
}

core::Result<core::RawJson> Codec<core::RawJson>::decode(const JsonValue& json,
                                                         DecodeContext& /*context*/) {
    return to_raw(json);
}

void Codec<core::RawJson>::encode(const core::RawJson& value, JsonValue& json) {
    assign_raw(json, value);
}

} // namespace acp::rpc
