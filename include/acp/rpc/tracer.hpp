#pragma once

#include "acp/core/callback.hpp"
#include "acp/rpc/request_id.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace acp::rpc {

/// Sentido de uma mensagem observada.
enum class TraceDirection { inbound, outbound };

/// O que o `Tracer` observou.
enum class TraceKind {
    request,
    notification,
    response,
    error_response,
    invalid_message,    ///< Envelope inválido recebido.
    stray_line,         ///< Linha que não é JSON (REQ-TRN-8).
    unknown_response,   ///< Resposta com ID desconhecido ou nulo (seção 5.3).
    ignored,            ///< Notificação sem handler ou cancelamento de ID desconhecido.
    decode_warning,     ///< Tolerância `x-deserialize-*` aplicada.
    decode_error,       ///< Notificação ou resultado que não decodifica.
    callback_exception, ///< Handler ou callback lançou exceção (REQ-RPC-7).
    protocol_note       ///< Observação da camada ACP, como update depois do fim do turno.
};

/// Um evento observado. Os `string_view` só valem durante a chamada ao `Tracer`.
struct TraceEvent {
    TraceDirection direction = TraceDirection::inbound;
    TraceKind kind = TraceKind::request;
    std::string_view method;
    std::optional<RequestId> id;
    std::size_t bytes = 0;
    std::uint64_t sequence = 0;
    /// Diagnóstico estrutural, sem conteúdo do usuário.
    std::string_view detail;
    /// A mensagem inteira, só com `PeerOptions::trace_content` ligado.
    std::string_view content;
};

/// Observador passivo (REQ-RPC-11, padrão P12). Não decide nada; exceções que lançar são
/// engolidas.
using Tracer = core::Callback<void(const TraceEvent&)>;

} // namespace acp::rpc
