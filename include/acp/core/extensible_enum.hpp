#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>

namespace acp::core {

/// Ponte entre um `enum class` e seus nomes de fio. O código gerado especializa para cada enum:
///
///     template <> struct EnumTraits<E> {
///         static std::optional<E> from_wire(std::string_view text) noexcept;
///         static std::string_view to_wire(E value) noexcept;
///     };
template <class E>
struct EnumTraits;

/// Valor de um enum com alternativa aberta no schema (REQ-CORE-5): um valor conhecido ou a
/// string original, preservada para reemissão.
template <class E>
class ExtensibleEnum {
public:
    /// Primeiro enumerador; usado por agregados antes de serem preenchidos.
    ExtensibleEnum() = default;

    // Implícito de propósito: valores conhecidos são usados como o próprio enum.
    ExtensibleEnum(E value) noexcept : value_(value) {} // NOLINT(google-explicit-constructor)

    /// Valor conhecido se `text` for um nome de fio de `E`; caso contrário, desconhecido.
    [[nodiscard]] static ExtensibleEnum from_wire(std::string_view text) {
        if (auto known = EnumTraits<E>::from_wire(text)) {
            return ExtensibleEnum{*known};
        }
        ExtensibleEnum result;
        result.value_ = std::string{text};
        return result;
    }

    /// Nome de fio: o do enumerador ou a string desconhecida original.
    [[nodiscard]] std::string_view wire() const noexcept {
        if (const auto* known = std::get_if<E>(&value_)) {
            return EnumTraits<E>::to_wire(*known);
        }
        return *std::get_if<std::string>(&value_);
    }

    /// Verdadeiro se o valor é um enumerador de `E`.
    [[nodiscard]] bool is_known() const noexcept { return std::holds_alternative<E>(value_); }

    /// O enumerador, ou vazio se o valor é desconhecido.
    [[nodiscard]] std::optional<E> known() const noexcept {
        if (const auto* known = std::get_if<E>(&value_)) {
            return *known;
        }
        return std::nullopt;
    }

    /// A string desconhecida, ou vazio se o valor é conhecido.
    [[nodiscard]] std::optional<std::string_view> unknown() const noexcept {
        if (const auto* text = std::get_if<std::string>(&value_)) {
            return std::string_view{*text};
        }
        return std::nullopt;
    }

    friend bool operator==(const ExtensibleEnum&, const ExtensibleEnum&) = default;
    friend bool operator==(const ExtensibleEnum& lhs, E rhs) noexcept { return lhs.known() == rhs; }

private:
    std::variant<E, std::string> value_;
};

} // namespace acp::core
