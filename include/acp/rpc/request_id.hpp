#pragma once

#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <variant>

namespace acp::rpc {

/// ID de uma requisição JSON-RPC: inteiro de 64 bits ou string (seção 5.3). `7` e `"7"` são IDs
/// distintos.
class RequestId {
public:
    explicit RequestId(std::int64_t value) noexcept : value_(value) {}
    explicit RequestId(std::string value) noexcept : value_(std::move(value)) {}

    [[nodiscard]] bool is_integer() const noexcept {
        return std::holds_alternative<std::int64_t>(value_);
    }

    /// O inteiro, ou vazio se o ID for string.
    [[nodiscard]] std::optional<std::int64_t> integer() const noexcept {
        if (const auto* value = std::get_if<std::int64_t>(&value_)) {
            return *value;
        }
        return std::nullopt;
    }

    /// A string, ou nulo se o ID for inteiro. Válido enquanto o objeto existir.
    [[nodiscard]] const std::string* string() const noexcept {
        return std::get_if<std::string>(&value_);
    }

    /// Representação JSON do ID, como `7` ou `"7"`, para diagnóstico.
    [[nodiscard]] std::string to_string() const {
        if (const auto* value = std::get_if<std::int64_t>(&value_)) {
            return std::to_string(*value);
        }
        return "\"" + *std::get_if<std::string>(&value_) + "\"";
    }

    friend bool operator==(const RequestId&, const RequestId&) = default;
    friend std::strong_ordering operator<=>(const RequestId& lhs, const RequestId& rhs) {
        if (lhs.value_.index() != rhs.value_.index()) {
            return lhs.value_.index() <=> rhs.value_.index();
        }
        if (const auto* left = std::get_if<std::int64_t>(&lhs.value_)) {
            return *left <=> *std::get_if<std::int64_t>(&rhs.value_);
        }
        return *std::get_if<std::string>(&lhs.value_) <=> *std::get_if<std::string>(&rhs.value_);
    }

private:
    std::variant<std::int64_t, std::string> value_;
};

} // namespace acp::rpc

template <>
struct std::hash<acp::rpc::RequestId> {
    std::size_t operator()(const acp::rpc::RequestId& id) const noexcept {
        if (auto value = id.integer()) {
            return std::hash<std::int64_t>{}(*value);
        }
        return std::hash<std::string>{}(*id.string()) ^ 0x9e3779b97f4a7c15ULL;
    }
};
