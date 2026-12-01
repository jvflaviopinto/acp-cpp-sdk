#pragma once

// ProcessTransport do adaptador Asio (REQ-ASIO-5): só com Boost (ACP_ASIO_USE_BOOST), sobre
// Boost.Process v2, com a mesma sequência de encerramento sem bloqueio do adaptador Qt.

#if !defined(ACP_ASIO_USE_BOOST)
#error "acp/asio/process_transport.hpp exige ACP_ASIO_USE_BOOST"
#endif

#include "acp/asio/config.hpp"
#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/transport/transport.hpp"

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace acp::asio {

/// Como iniciar o agente.
struct ProcessOptions {
    std::filesystem::path program;
    std::vector<std::string> arguments;
    /// Vazio herda o ambiente do processo atual.
    std::optional<std::unordered_map<std::string, std::string>> environment;
    /// Vazio herda o diretório atual.
    std::filesystem::path working_directory;
    /// Prazo entre fechar o stdin e pedir o fim, e entre pedir o fim e matar.
    std::chrono::milliseconds grace{2000};
    /// Cada linha do stderr do agente, pelo `strand`.
    core::Callback<void(std::string)> on_stderr_line;
};

/// Transporte por subprocesso com Boost.Process v2. Os eventos chegam pelo `strand`. Fechar ou
/// destruir não bloqueia: o stdin é fechado e o fim é pedido por temporizador.
class ProcessTransport final : public transport::Transport {
public:
    ProcessTransport(Strand strand, ProcessOptions options);
    ProcessTransport(const ProcessTransport&) = delete;
    ProcessTransport(ProcessTransport&&) = delete;
    ProcessTransport& operator=(const ProcessTransport&) = delete;
    ProcessTransport& operator=(ProcessTransport&&) = delete;
    ~ProcessTransport() override;

    void start(transport::TransportEvents& events) override;
    [[nodiscard]] core::Result<void> write(std::string frame) override;
    [[nodiscard]] std::size_t queued_bytes() const noexcept override;
    void close() noexcept override;

private:
    struct Impl;
    std::shared_ptr<Impl> impl_;
};

} // namespace acp::asio
