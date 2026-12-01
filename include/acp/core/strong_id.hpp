#pragma once

#include <compare>
#include <cstddef>
#include <functional>
#include <string>
#include <utility>

namespace acp::core {

/// Identificador textual com tipo próprio (REQ-CORE-4), como `SessionId` ou `ToolCallId`.
///
/// `Tag` só distingue os tipos: não há conversão implícita entre identificadores de tags
/// diferentes nem a partir de `std::string`.
template <class Tag>
class StrongId {
public:
    /// Identificador vazio; usado por agregados antes de serem preenchidos.
    StrongId() = default;

    /// Constrói a partir do valor de fio.
    explicit StrongId(std::string value) noexcept : value_(std::move(value)) {}

    /// Valor de fio.
    [[nodiscard]] const std::string& value() const noexcept { return value_; }

    friend bool operator==(const StrongId&, const StrongId&) = default;
    friend std::strong_ordering operator<=>(const StrongId&, const StrongId&) = default;

private:
    std::string value_;
};

} // namespace acp::core

template <class Tag>
struct std::hash<acp::core::StrongId<Tag>> {
    std::size_t operator()(const acp::core::StrongId<Tag>& id) const noexcept {
        return std::hash<std::string>{}(id.value());
    }
};
