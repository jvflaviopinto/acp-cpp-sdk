#include "acp/qt/process_transport.hpp"

#include <QPointer>
#include <QTimer>
#include <span>
#include <utility>

namespace acp::qt {

namespace {

// Encerramento sem bloquear (REQ-QT-4): fecha o stdin, espera o prazo, terminate(), espera de
// novo, kill(). O QProcess não tem pai e se apaga quando termina; waitForFinished é proibido.
void retire(QProcess* process, std::chrono::milliseconds grace) {
    if (process->state() == QProcess::NotRunning) {
        process->deleteLater();
        return;
    }
    QObject::connect(process, &QProcess::finished, process, &QObject::deleteLater);
    process->closeWriteChannel();
    const auto ms = static_cast<int>(grace.count());
    QTimer::singleShot(ms, process, [process, ms] {
        if (process->state() == QProcess::NotRunning) {
            return;
        }
        process->terminate();
        QTimer::singleShot(ms, process, [process] {
            if (process->state() != QProcess::NotRunning) {
                process->kill();
            }
        });
    });
}

} // namespace

ProcessTransport::ProcessTransport(ProcessOptions options, QObject* parent)
    : QObject(parent), options_(std::move(options)), process_(new QProcess) {
    process_->setProgram(options_.program);
    process_->setArguments(options_.arguments);
    if (options_.environment) {
        process_->setProcessEnvironment(*options_.environment);
    }
    if (!options_.working_directory.isEmpty()) {
        process_->setWorkingDirectory(options_.working_directory);
    }
    // Conexões enfileiradas: nenhum evento sai de dentro de start, write ou close (REQ-TRN-2).
    connect(process_, &QProcess::readyReadStandardOutput, this, &ProcessTransport::readStdout,
            Qt::QueuedConnection);
    connect(
        process_, &QProcess::readyReadStandardError, this, [this] { readStderr(false); },
        Qt::QueuedConnection);
    connect(process_, &QProcess::finished, this, &ProcessTransport::handleFinished,
            Qt::QueuedConnection);
    connect(process_, &QProcess::errorOccurred, this, &ProcessTransport::handleError,
            Qt::QueuedConnection);
    connect(process_, &QProcess::started, this, &ProcessTransport::processStarted,
            Qt::QueuedConnection);
}

ProcessTransport::~ProcessTransport() {
    close();
}

void ProcessTransport::start(transport::TransportEvents& events) {
    if (closed_ || events_ != nullptr) {
        return;
    }
    events_ = &events;
    process_->start(QIODevice::ReadWrite);
}

core::Result<void> ProcessTransport::write(std::string frame) {
    if (closed_) {
        return core::make_error(core::ErrorKind::closed, "transporte fechado");
    }
    if (process_->state() == QProcess::NotRunning) {
        return core::make_error(core::ErrorKind::transport, "processo não está em execução");
    }
    const auto size = static_cast<qint64>(frame.size());
    if (process_->write(frame.data(), size) != size) {
        return core::make_error(core::ErrorKind::transport,
                                "falha ao escrever no stdin do processo");
    }
    return {};
}

std::size_t ProcessTransport::queued_bytes() const noexcept {
    return closed_ ? 0 : static_cast<std::size_t>(process_->bytesToWrite());
}

void ProcessTransport::close() noexcept {
    if (closed_) {
        return;
    }
    closed_ = true;
    events_ = nullptr;
    try {
        process_->disconnect(this);
        retire(process_, options_.grace);
    } catch (...) { // NOLINT(bugprone-empty-catch): close() é noexcept
    }
}

qint64 ProcessTransport::processId() const noexcept {
    return closed_ ? 0 : process_->processId();
}

void ProcessTransport::readStdout() {
    const QByteArray data = process_->readAllStandardOutput();
    if (events_ != nullptr && !data.isEmpty()) {
        events_->on_bytes(
            std::as_bytes(std::span{data.constData(), static_cast<std::size_t>(data.size())}));
    }
}

void ProcessTransport::readStderr(bool flush) {
    stderr_buffer_.append(process_->readAllStandardError());
    qsizetype newline = 0;
    while ((newline = stderr_buffer_.indexOf('\n')) >= 0) {
        QByteArray line = stderr_buffer_.left(newline);
        stderr_buffer_.remove(0, newline + 1);
        if (line.endsWith('\r')) {
            line.chop(1);
        }
        emit stderrLine(QString::fromUtf8(line));
    }
    if (flush && !stderr_buffer_.isEmpty()) {
        emit stderrLine(QString::fromUtf8(stderr_buffer_));
        stderr_buffer_.clear();
    }
}

void ProcessTransport::handleFinished(int exit_code, QProcess::ExitStatus status) {
    const QPointer<ProcessTransport> self{this};
    readStdout();
    if (self.isNull() || closed_) {
        return;
    }
    readStderr(true);
    emit processFinished(exit_code, status);
    if (!self.isNull() && events_ != nullptr && !eof_delivered_) {
        eof_delivered_ = true;
        events_->on_eof();
    }
}

void ProcessTransport::handleError(QProcess::ProcessError error) {
    if (events_ == nullptr) {
        return;
    }
    if (error == QProcess::FailedToStart) {
        events_->on_error(core::Error{.kind = core::ErrorKind::transport,
                                      .message = "falha ao iniciar o processo do agente",
                                      .code = std::nullopt,
                                      .data = std::nullopt});
        if (events_ != nullptr && !eof_delivered_) {
            eof_delivered_ = true;
            events_->on_eof();
        }
    } else if (error == QProcess::ReadError || error == QProcess::WriteError) {
        events_->on_error(core::Error{.kind = core::ErrorKind::transport,
                                      .message = "falha de E/S com o processo do agente",
                                      .code = std::nullopt,
                                      .data = std::nullopt});
    }
    // Crashed e Timedout chegam também por finished().
}

} // namespace acp::qt
