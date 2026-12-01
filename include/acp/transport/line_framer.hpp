#pragma once

#include "acp/core/result.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace acp::transport {

/// Separa um fluxo de bytes em linhas terminadas por `\n` (REQ-TRN-3 a 6). Não faz I/O.
///
/// Aceita uma mensagem dividida em várias leituras e várias mensagens numa leitura, remove o
/// `\r` final e ignora linhas vazias. O custo total é linear nos bytes recebidos.
class LineFramer {
public:
    /// `max_frame_bytes` limita cada linha, sem contar `\n` nem o `\r` final.
    explicit LineFramer(std::size_t max_frame_bytes);

    /// Consome `chunk` e acrescenta as linhas completas a `frames_out`.
    ///
    /// Erros: `ErrorKind::limit_exceeded` se uma linha passar do limite. O limite é aplicado
    /// antes de acumular a linha inteira, e o framer fica inutilizável: toda chamada seguinte
    /// devolve o mesmo erro (não há ressincronização).
    [[nodiscard]] core::Result<void> feed(std::span<const std::byte> chunk,
                                          std::vector<std::string>& frames_out);

    /// Sinaliza o EOF.
    ///
    /// Erros: `ErrorKind::invalid_message` se houver fragmento sem `\n` pendente; o erro de
    /// limite anterior, se houver.
    [[nodiscard]] core::Result<void> finish();

    /// Total de bytes examinados na busca por delimitadores. Diagnóstico de linearidade (AT-3).
    [[nodiscard]] std::uint64_t bytes_scanned() const noexcept { return scanned_; }

    /// Bytes de uma linha incompleta à espera do `\n`.
    [[nodiscard]] std::size_t buffered_bytes() const noexcept { return partial_.size(); }

private:
    std::size_t max_frame_bytes_;
    std::string partial_;
    std::uint64_t scanned_ = 0;
    std::optional<core::Error> failure_;
};

} // namespace acp::transport
