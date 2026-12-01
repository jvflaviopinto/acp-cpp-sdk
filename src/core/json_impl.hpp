#pragma once

// Único arquivo do SDK que inclui a biblioteca JSON (REQ-BLD-4, ADR-0002). Não é instalado.

#include "acp/core/raw_json.hpp"
#include "acp/core/result.hpp"

#include <nlohmann/json.hpp>

#include <cstddef>
#include <string>
#include <string_view>

namespace acp::core::detail {

using Json = nlohmann::json;

/// Maior profundidade de aninhamento de `text`, parando assim que passar de `limit`. Não valida
/// o JSON; só conta `[` e `{` fora de strings.
[[nodiscard]] std::size_t json_nesting_depth(std::string_view text, std::size_t limit) noexcept;

/// Faz o parse de `text` sem lançar exceções.
///
/// Erros: `ErrorKind::invalid_message` se o texto não for um único valor JSON válido ou se o
/// aninhamento passar de `max_depth`.
[[nodiscard]] Result<Json> parse_json(std::string_view text, std::size_t max_depth);

/// JSON compacto em UTF-8, sem `\n` embutido (REQ-TRN-7).
[[nodiscard]] std::string dump_json(const Json& value);

/// Acesso interno a `RawJson` para codecs, sem revalidar texto que já veio de um `Json`.
struct RawJsonAccess {
    [[nodiscard]] static RawJson from_json(const Json& value) { return RawJson{dump_json(value)}; }

    /// Converte de volta para DOM. O texto de um `RawJson` é sempre válido.
    [[nodiscard]] static Json to_json(const RawJson& raw) {
        return Json::parse(raw.text(), nullptr, /*allow_exceptions=*/false);
    }
};

} // namespace acp::core::detail

namespace acp::rpc {

/// Definição privada do valor opaco dos codecs (`acp/rpc/codec.hpp`).
class JsonValue {
public:
    core::detail::Json json;
};

} // namespace acp::rpc
