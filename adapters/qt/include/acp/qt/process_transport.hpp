#pragma once

#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/transport/transport.hpp"

#include <QByteArray>
#include <QObject>
#include <QProcess>
#include <QProcessEnvironment>
#include <QString>
#include <QStringList>
#include <chrono>
#include <cstddef>
#include <optional>
#include <string>

namespace acp::qt {

namespace detail {
class ProcessTree;
} // namespace detail

/// Como iniciar o agente.
struct ProcessOptions {
    QString program;
    QStringList arguments;
    /// Vazio herda o ambiente do processo atual.
    std::optional<QProcessEnvironment> environment;
    /// Vazio herda o diretório atual.
    QString working_directory;
    /// Prazo entre fechar o stdin e `terminate()`, e entre `terminate()` e `kill()` (REQ-QT-4).
    std::chrono::milliseconds grace{2000};
    /// Encerra a árvore inteira do agente, não só o processo iniciado. Lançadores como `npx` e
    /// `cmd /c` iniciam o agente como filho; sem isto, ele sobrevive ao `kill()`.
    ///
    /// No Unix o agente roda numa sessão própria (`setsid`), e `terminate()`/`kill()` sinalizam o
    /// grupo. No Windows ele entra num Job Object com `KILL_ON_JOB_CLOSE`. Quando o processo
    /// iniciado termina, o que sobrou da árvore é encerrado.
    bool kill_process_tree = true;
    /// Chamado com o `QProcess` configurado, logo antes de `start()`, para ajustes que o SDK não
    /// cobre, como `setChildProcessModifier`, `setUnixProcessParameters` ou
    /// `setCreateProcessArgumentsModifier`. No Unix, trocar o modificador de processo filho
    /// substitui o `setsid` de `kill_process_tree`.
    core::Callback<void(QProcess&)> configure;
};

/// Transporte por subprocesso com `QProcess` (REQ-QT-3): stdout alimenta `on_bytes`, stderr sai
/// linha a linha por `stderrLine`, e `queued_bytes()` é `bytesToWrite()`.
///
/// Vive na thread em que foi criado; os eventos chegam pelo laço de eventos dela, sempre fora de
/// `start`, `write` e `close`. O encerramento nunca bloqueia (REQ-QT-4): o processo continua
/// existindo depois do transporte e se apaga sozinho quando termina.
class ProcessTransport final : public QObject, public transport::Transport {
    Q_OBJECT

public:
    explicit ProcessTransport(ProcessOptions options, QObject* parent = nullptr);
    ProcessTransport(const ProcessTransport&) = delete;
    ProcessTransport(ProcessTransport&&) = delete;
    ProcessTransport& operator=(const ProcessTransport&) = delete;
    ProcessTransport& operator=(ProcessTransport&&) = delete;
    /// Equivale a `close()`; não espera o processo.
    ~ProcessTransport() override;

    /// Inicia o processo.
    void start(transport::TransportEvents& events) override;
    [[nodiscard]] core::Result<void> write(std::string frame) override;
    [[nodiscard]] std::size_t queued_bytes() const noexcept override;
    /// Fecha o stdin e inicia a sequência terminate/kill por temporizador.
    void close() noexcept override;

    /// PID, ou 0 antes de iniciar.
    [[nodiscard]] qint64 processId() const noexcept;

signals:
    void stderrLine(const QString& line);
    void processStarted();
    void processFinished(int exitCode, QProcess::ExitStatus status);

private:
    void readStdout();
    void readStderr(bool flush);
    void handleFinished(int exit_code, QProcess::ExitStatus status);
    void handleError(QProcess::ProcessError error);

    ProcessOptions options_;
    QProcess* process_;
    detail::ProcessTree* tree_ = nullptr; // filho de process_
    transport::TransportEvents* events_ = nullptr;
    QByteArray stderr_buffer_;
    bool closed_ = false;
    bool eof_delivered_ = false;
};

} // namespace acp::qt
