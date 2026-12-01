#include "acp/qt/process_transport.hpp"

#include <QPointer>
#include <QTimer>
#include <span>
#include <utility>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <sys/types.h>
#include <unistd.h>

#include <csignal>
#endif

namespace acp::qt {

namespace detail {

/// A árvore de processos do agente: o processo iniciado e tudo que ele iniciar. Filho do
/// `QProcess`, morre com ele.
class ProcessTree final : public QObject {
public:
    explicit ProcessTree(QProcess* process) : QObject(process), process_(process) {
#ifndef Q_OS_WIN
        // Sessão e grupo próprios: o PID do agente vira o ID do grupo. setsid é
        // async-signal-safe, como o modificador exige.
        process->setChildProcessModifier([] { ::setsid(); });
#endif
        connect(process, &QProcess::finished, this, [this] { reap(); });
    }
    ProcessTree(const ProcessTree&) = delete;
    ProcessTree(ProcessTree&&) = delete;
    ProcessTree& operator=(const ProcessTree&) = delete;
    ProcessTree& operator=(ProcessTree&&) = delete;
    ~ProcessTree() override { reap(); }

    /// Logo depois de `start()`: guarda o grupo ou põe o processo no Job Object.
    void attach() noexcept {
        const auto pid = process_->processId();
        if (pid <= 0) {
            return;
        }
#ifdef Q_OS_WIN
        // O processo acabou de ser criado e ainda não teve tempo de iniciar filhos; os que vierem
        // herdam o job.
        HANDLE job = CreateJobObjectW(nullptr, nullptr);
        if (job == nullptr) {
            return;
        }
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
        limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        HANDLE handle =
            OpenProcess(PROCESS_SET_QUOTA | PROCESS_TERMINATE, FALSE, static_cast<DWORD>(pid));
        const bool assigned = handle != nullptr
                              && SetInformationJobObject(job, JobObjectExtendedLimitInformation,
                                                         &limits, sizeof(limits))
                                     != 0
                              && AssignProcessToJobObject(job, handle) != 0;
        if (handle != nullptr) {
            CloseHandle(handle);
        }
        if (!assigned) {
            CloseHandle(job);
            return;
        }
        job_ = job;
#else
        group_ = static_cast<pid_t>(pid);
#endif
    }

    /// Pede o encerramento: SIGTERM ao grupo no Unix; no Windows, `QProcess::terminate()`.
    void terminate() {
#ifndef Q_OS_WIN
        if (group_ > 0 && ::kill(-group_, SIGTERM) == 0) {
            return;
        }
#endif
        process_->terminate();
    }

    /// Encerra a árvore à força.
    void kill() {
#ifdef Q_OS_WIN
        if (job_ != nullptr) {
            TerminateJobObject(job_, 1);
        }
#else
        if (group_ > 0) {
            ::kill(-group_, SIGKILL);
        }
#endif
        process_->kill();
    }

private:
    /// Encerra o que sobrou da árvore depois que o processo iniciado terminou.
    void reap() noexcept {
#ifdef Q_OS_WIN
        if (job_ != nullptr) {
            CloseHandle(job_); // KILL_ON_JOB_CLOSE encerra os processos restantes
            job_ = nullptr;
        }
#else
        if (group_ > 0) {
            ::kill(-group_, SIGKILL);
            group_ = 0;
        }
#endif
    }

    QProcess* process_;
#ifdef Q_OS_WIN
    HANDLE job_ = nullptr;
#else
    pid_t group_ = 0;
#endif
};

} // namespace detail

namespace {

// Encerramento sem bloquear (REQ-QT-4): fecha o stdin, espera o prazo, terminate(), espera de
// novo, kill(). O QProcess não tem pai e se apaga quando termina; waitForFinished é proibido.
void retire(QProcess* process, detail::ProcessTree* tree, std::chrono::milliseconds grace) {
    if (process->state() == QProcess::NotRunning) {
        process->deleteLater();
        return;
    }
    QObject::connect(process, &QProcess::finished, process, &QObject::deleteLater);
    process->closeWriteChannel();
    const auto ms = static_cast<int>(grace.count());
    const QPointer<detail::ProcessTree> guard{tree};
    QTimer::singleShot(ms, process, [process, guard, ms] {
        if (process->state() == QProcess::NotRunning) {
            return;
        }
        if (guard) {
            guard->terminate();
        } else {
            process->terminate();
        }
        QTimer::singleShot(ms, process, [process, guard] {
            if (process->state() == QProcess::NotRunning) {
                return;
            }
            if (guard) {
                guard->kill();
            } else {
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
    if (options_.kill_process_tree) {
        tree_ = new detail::ProcessTree(process_);
    }
    if (options_.configure) {
        options_.configure(*process_);
    }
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
    if (tree_ != nullptr) {
        tree_->attach();
    }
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
        retire(process_, tree_, options_.grace);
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
