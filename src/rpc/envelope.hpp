#pragma once

// Codec de envelope JSON-RPC 2.0 com o perfil da seção 5.3. Privado de acp::rpc.

#include "acp/rpc/request_id.hpp"

#include "core/json_impl.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace acp::rpc::detail {

using core::detail::Json;

struct ErrorObject {
    std::int64_t code = 0;
    std::string message;
    std::optional<Json> data;
};

/// Mensagem classificada.
struct Envelope {
    enum class Kind { request, notification, response, invalid };

    Kind kind = Kind::invalid;
    /// Requisição e resposta: o ID. Inválido: o ID, se legível.
    std::optional<RequestId> id;
    /// Resposta de erro com `"id": null`.
    bool null_id = false;
    std::string method;
    /// Sempre objeto em requisição e notificação válidas.
    Json params;
    /// `params` presente mas não objeto: a requisição recebe `-32602`.
    bool params_invalid = false;
    Json result;
    std::optional<ErrorObject> error;

    // Só em `invalid`:
    /// A linha não é JSON (REQ-TRN-8).
    bool parse_error = false;
    /// Parece uma resposta (tem `result` ou `error` sem `method`); não recebe resposta.
    bool response_like = false;
    std::int64_t code = 0;
    std::string reason;
};

/// Classifica `frame`. Nunca lança.
[[nodiscard]] Envelope parse_envelope(std::string_view frame, std::size_t max_depth);

[[nodiscard]] Json id_to_json(const RequestId& id);

/// Cada encoder devolve uma linha JSON compacta terminada por `\n` (REQ-TRN-7).
[[nodiscard]] std::string encode_request(std::int64_t id, std::string_view method,
                                         const Json& params);
[[nodiscard]] std::string encode_notification(std::string_view method, const Json& params);
[[nodiscard]] std::string encode_result(const RequestId& id, const Json& result);
/// `id` nulo emite `"id": null`.
[[nodiscard]] std::string encode_error(const RequestId* id, std::int64_t code,
                                       std::string_view message, const std::optional<Json>& data);

/// Mensagem padrão de cada código emitido pelo SDK.
[[nodiscard]] std::string_view standard_message(std::int64_t code) noexcept;

} // namespace acp::rpc::detail
