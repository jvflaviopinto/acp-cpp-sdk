#pragma once

#include "acp/core/raw_json.hpp"

#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace acp::core {

/// Categoria de um erro local ou remoto (seção 6.2 da RFC-0001).
enum class ErrorKind {
    transport,       ///< O transporte reportou falha de leitura ou escrita.
    invalid_message, ///< Envelope inválido, resultado que não decodifica ou EOF com fragmento.
    closed,          ///< Conexão fechada localmente ou EOF limpo.
    remote,          ///< O peer respondeu com erro; `code`, `message` e `data` são preservados.
    cancelled,       ///< `abandon()`, ou erro remoto `-32800`.
    limit_exceeded,  ///< Frame, fila de saída ou número de chamadas pendentes.
    invalid_state,   ///< Uso fora de ordem, como `prompt` com turno ativo.
    unsupported      ///< Capability ausente ou versão de protocolo não suportada.
};

/// Nome estável de `kind`, como `"limit_exceeded"`, para logs e mensagens.
[[nodiscard]] std::string_view to_string(ErrorKind kind) noexcept;

/// Erro devolvido por toda operação que pode falhar. O SDK não lança exceções (REQ-CORE-1).
struct Error {
    ErrorKind kind = ErrorKind::invalid_state;
    /// Descrição estrutural. Mensagens geradas pelo SDK não contêm conteúdo do usuário
    /// (REQ-ERR-1).
    std::string message;
    /// Código JSON-RPC, só em erro remoto.
    std::optional<std::int64_t> code;
    /// Campo `data` do erro JSON-RPC, só em erro remoto.
    std::optional<RawJson> data;

    friend bool operator==(const Error&, const Error&) = default;
};

/// Resultado de uma operação: o valor ou um `Error`.
template <class T>
using Result = std::expected<T, Error>;

/// Atalho para `std::unexpected(Error{kind, message})`, usado ao devolver falhas locais.
[[nodiscard]] inline std::unexpected<Error> make_error(ErrorKind kind, std::string message) {
    return std::unexpected<Error>(Error{
        .kind = kind, .message = std::move(message), .code = std::nullopt, .data = std::nullopt});
}

} // namespace acp::core
