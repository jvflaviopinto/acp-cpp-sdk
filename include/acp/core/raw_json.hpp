#pragma once

#include "acp/core/limits.hpp"

#include <cstddef>
#include <expected>
#include <string>
#include <string_view>
#include <utility>

namespace acp::core {

struct Error;

namespace detail {
struct RawJsonAccess;
} // namespace detail

/// Valor JSON validado, guardado como texto UTF-8 compacto e dono dos próprios dados
/// (REQ-CORE-3).
///
/// Preserva o valor, não a formatação: espaços são removidos e as chaves de objeto ficam em
/// ordem lexicográfica, de modo que dois valores iguais têm o mesmo `text()`. É o único tipo
/// público que carrega JSON livre, usado nos campos que o schema define como objeto livre, como
/// `_meta`.
class RawJson {
public:
    /// Constrói o valor `null`.
    RawJson();

    /// Valida `text` e o normaliza.
    ///
    /// Erros: `ErrorKind::invalid_message` se o texto não for um único valor JSON válido em
    /// UTF-8 ou se o aninhamento passar de `max_depth`.
    [[nodiscard]] static std::expected<RawJson, Error>
    parse(std::string_view text, std::size_t max_depth = default_max_json_depth);

    /// Texto JSON compacto, válido enquanto o objeto existir.
    [[nodiscard]] const std::string& text() const noexcept { return text_; }

    /// Verdadeiro se o valor for `null`.
    [[nodiscard]] bool is_null() const noexcept { return text_ == "null"; }

    friend bool operator==(const RawJson&, const RawJson&) = default;

private:
    friend struct detail::RawJsonAccess;
    explicit RawJson(std::string text) noexcept : text_(std::move(text)) {}

    std::string text_;
};

} // namespace acp::core

// Error é usado no retorno de parse; o include fica no fim para o header ser autocontido sem
// dependência circular com result.hpp.
#include "acp/core/result.hpp" // IWYU pragma: export
