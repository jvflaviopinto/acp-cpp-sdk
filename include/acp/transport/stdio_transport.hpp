#pragma once

#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/transport/transport.hpp"

#include <cstddef>
#include <cstdio>
#include <deque>
#include <memory>
#include <string>

namespace acp::transport {

/// Transporte por stdin e stdout, em modo binário, para agentes simples (REQ-TRN-9).
///
/// Não cria threads: `run_blocking()` lê a entrada na thread chamadora e roda as tarefas do
/// `executor()` entre as leituras. Handlers longos atrasam a leitura. A escrita vai direto para a
/// saída e pode bloquear se o outro lado não ler; nada além de mensagens é escrito nela.
class StdioTransport final : public Transport {
public:
    /// Usa stdin e stdout do processo.
    StdioTransport();
    /// Usa os descritores de `in` e `out`; para testes.
    StdioTransport(std::FILE* in, std::FILE* out);
    StdioTransport(const StdioTransport&) = delete;
    StdioTransport(StdioTransport&&) = delete;
    StdioTransport& operator=(const StdioTransport&) = delete;
    StdioTransport& operator=(StdioTransport&&) = delete;
    ~StdioTransport() override;

    void start(TransportEvents& events) override;
    [[nodiscard]] core::Result<void> write(std::string frame) override;
    /// Sempre 0: a escrita é síncrona.
    [[nodiscard]] std::size_t queued_bytes() const noexcept override { return 0; }
    void close() noexcept override;

    /// Executor FIFO servido por `run_blocking()`. Use-o em `PeerOptions::executor`.
    [[nodiscard]] core::Executor executor();

    /// Lê a entrada até o EOF entregando eventos e roda as tarefas do executor. Retorna quando o
    /// transporte é fechado, normalmente pelo `Peer` depois do EOF.
    ///
    /// Erros: `invalid_state` se chamado antes de `start`; `transport` em falha de leitura.
    [[nodiscard]] core::Result<void> run_blocking();

private:
    struct Queue {
        std::deque<core::Callback<void()>> tasks;
        // Marcado pelo destrutor: uma tarefa pode destruir o Peer e, com ele, este transporte
        // enquanto run_blocking ainda está na pilha (REQ-LIFE-6).
        bool destroyed = false;
    };

    void drain();

    std::FILE* in_;
    std::FILE* out_;
    TransportEvents* events_ = nullptr;
    bool closed_ = false;
    std::shared_ptr<Queue> queue_ = std::make_shared<Queue>();
};

} // namespace acp::transport
