#pragma once

#include <cstddef>

namespace acp::core {

/// Profundidade máxima de aninhamento JSON aceita por padrão (REQ-CORE-6).
inline constexpr std::size_t default_max_json_depth = 128;

/// Limites de uma conexão (REQ-CORE-6). Estourar qualquer um produz `ErrorKind::limit_exceeded`
/// ou a resposta automática da seção 6.3; nunca há descarte silencioso.
///
/// É um agregado copiável, configurado por conexão em `PeerOptions`.
struct Limits {
    /// Tamanho máximo de uma linha recebida, sem o `\n`. Ao estourar, a conexão fecha.
    std::size_t max_frame_bytes = std::size_t{32} * 1024 * 1024;
    /// Bytes ainda não escritos no transporte. Ao estourar, `call` e `notify` falham localmente.
    std::size_t max_outbound_queue_bytes = std::size_t{64} * 1024 * 1024;
    /// Chamadas sem resposta. Ao estourar, `call` falha localmente.
    std::size_t max_pending_calls = 4096;
    /// Requisições recebidas ainda sem resposta. Ao estourar, o peer responde `-32603`.
    std::size_t max_inflight_requests = 1024;
    /// Profundidade de aninhamento JSON. Ao estourar, a mensagem é inválida.
    std::size_t max_json_depth = default_max_json_depth;
    /// Linhas recebidas que não são JSON. Ao estourar, a conexão fecha.
    std::size_t max_stray_lines = 64;

    friend bool operator==(const Limits&, const Limits&) = default;
};

} // namespace acp::core
