#pragma once

#include <cstdint>
#include <string_view>

namespace acp::rpc {

/// Descritor tipado de uma requisição: parâmetros `P` e resultado `R` (REQ-RPC-2, padrão P3).
///
/// `name` precisa viver enquanto o descritor for usado; descritores do protocolo apontam para
/// literais em `methods.hpp`.
template <class P, class R>
struct Method {
    std::string_view name;
};

/// Descritor tipado de uma notificação com parâmetros `P`.
template <class P>
struct Notification {
    std::string_view name;
};

/// Nome do método de cancelamento de requisição do JSON-RPC usado pelo ACP v1 (REQ-RPC-8).
inline constexpr std::string_view cancel_request_method = "$/cancel_request";

/// Códigos de erro que o SDK emite (seção 6.3). Nenhum outro é criado (REQ-ERR-3).
namespace error_code {
inline constexpr std::int64_t parse_error = -32700;
inline constexpr std::int64_t invalid_request = -32600;
inline constexpr std::int64_t method_not_found = -32601;
inline constexpr std::int64_t invalid_params = -32602;
inline constexpr std::int64_t internal_error = -32603;
inline constexpr std::int64_t request_cancelled = -32800;
/// ACP: autenticação necessária.
inline constexpr std::int64_t auth_required = -32000;
/// ACP: recurso, como uma sessão, não encontrado.
inline constexpr std::int64_t resource_not_found = -32002;
} // namespace error_code

} // namespace acp::rpc
