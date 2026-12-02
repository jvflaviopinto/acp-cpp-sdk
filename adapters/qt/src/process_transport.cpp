#include "acp/qt/process_transport.hpp"

#include <QPointer>
#include <QTimer>
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

// Windows 10+; o SDK pode não definir a constante sem _WIN32_WINNT alto o bastante.
#ifndef PROC_THREAD_ATTRIBUTE_JOB_LIST
#define PROC_THREAD_ATTRIBUTE_JOB_LIST 0x0002000D
#endif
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
    ~ProcessTree() override {
        reap();
#ifdef Q_OS_WIN
        release_attributes();
        if (pending_job_ != nullptr) {
            CloseHandle(pending_job_);
            pending_job_ = nullptr;
        }
#endif
    }

    /// Logo antes de `start()`. No Windows, o processo já nasce no Job Object
    /// (`PROC_THREAD_ATTRIBUTE_JOB_LIST`): nenhum neto escapa entre a criação e a atribuição.
    /// Envolve o modificador do usuário, que roda antes.
    void prepare() {
#ifdef Q_OS_WIN
        pending_job_ = make_job();
        if (pending_job_ == nullptr) {
            return;
        }
        process_->setCreateProcessArgumentsModifier(
            [this, user = process_->createProcessArgumentsModifier()](
                QProcess::CreateProcessArguments* args) {
                if (user) {
                    user(args);
                }
                create_in_job(args);
            });
#endif
    }

    /// Logo depois de `start()`: guarda o grupo ou, se o processo não nasceu no job, põe-no lá.
    void attach() noexcept {
#ifdef Q_OS_WIN
        release_attributes();
        HANDLE job = std::exchange(pending_job_, nullptr);
        const auto pid = process_->processId();
        if (pid <= 0) {
            if (job != nullptr) {
                CloseHandle(job);
            }
            return;
        }
        if (job != nullptr && created_in_job_) {
            job_ = job;
            return;
        }
        // Caminho de reserva: o processo acabou de ser criado e quase nunca teve tempo de
        // iniciar filhos; os que vierem herdam o job.
        if (job == nullptr) {
            job = make_job();
        }
        if (job == nullptr) {
            return;
        }
        HANDLE handle =
            OpenProcess(PROCESS_SET_QUOTA | PROCESS_TERMINATE, FALSE, static_cast<DWORD>(pid));
        const bool assigned = handle != nullptr && AssignProcessToJobObject(job, handle) != 0;
        if (handle != nullptr) {
            CloseHandle(handle);
        }
        if (!assigned) {
            CloseHandle(job);
            return;
        }
        job_ = job;
#else
        const auto pid = process_->processId();
        if (pid > 0) {
            group_ = static_cast<pid_t>(pid);
        }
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

#ifdef Q_OS_WIN
    /// Job com `KILL_ON_JOB_CLOSE`, ou nulo.
    static HANDLE make_job() noexcept {
        HANDLE job = CreateJobObjectW(nullptr, nullptr);
        if (job == nullptr) {
            return nullptr;
        }
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
        limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limits, sizeof(limits))
            == 0) {
            CloseHandle(job);
            return nullptr;
        }
        return job;
    }

    /// Dentro do CreateProcess do Qt: troca o STARTUPINFO por um STARTUPINFOEX com o job. Se o
    /// usuário já usa a forma estendida, fica o caminho de reserva de `attach()`.
    void create_in_job(QProcess::CreateProcessArguments* args) noexcept {
        created_in_job_ = false;
        if (pending_job_ == nullptr || args->startupInfo == nullptr
            || (args->flags & EXTENDED_STARTUPINFO_PRESENT) != 0) {
            return;
        }
        SIZE_T size = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
        try {
            attributes_.assign(size, std::byte{0});
        } catch (...) {
            return;
        }
        auto* list = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attributes_.data());
        if (InitializeProcThreadAttributeList(list, 1, 0, &size) == 0) {
            attributes_.clear();
            return;
        }
        if (UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_JOB_LIST, &pending_job_,
                                      sizeof(pending_job_), nullptr, nullptr)
            == 0) {
            release_attributes();
            return;
        }
        startup_ = STARTUPINFOEXW{};
        startup_.StartupInfo = *args->startupInfo;
        startup_.StartupInfo.cb = sizeof(STARTUPINFOEXW);
        startup_.lpAttributeList = list;
        args->startupInfo = &startup_.StartupInfo;
        args->flags |= EXTENDED_STARTUPINFO_PRESENT;
        created_in_job_ = true;
    }

    void release_attributes() noexcept {
        if (!attributes_.empty()) {
            DeleteProcThreadAttributeList(
                reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attributes_.data()));
            attributes_.clear();
        }
    }
#endif

    QProcess* process_;
#ifdef Q_OS_WIN
    HANDLE job_ = nullptr;
    HANDLE pending_job_ = nullptr; // criado em prepare(), passa a job_ em attach()
    bool created_in_job_ = false;
    std::vector<std::byte> attributes_;
    STARTUPINFOEXW startup_{};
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
    if (tree_ != nullptr) {
        tree_->prepare();
    }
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
    // O QProcess segue sozinho e se apaga quando termina; sinais já enfileirados para este
    // objeto não podem mais tocar nele.
    process_ = nullptr;
    tree_ = nullptr;
}

qint64 ProcessTransport::processId() const noexcept {
    return closed_ ? 0 : process_->processId();
}

void ProcessTransport::readStdout() {
    if (closed_) {
        return;
    }
    const QByteArray data = process_->readAllStandardOutput();
    if (events_ != nullptr && !data.isEmpty()) {
        events_->on_bytes(
            std::as_bytes(std::span{data.constData(), static_cast<std::size_t>(data.size())}));
    }
}

void ProcessTransport::readStderr(bool flush) {
    if (closed_) {
        return;
    }
    stderr_buffer_.append(process_->readAllStandardError());
    // Um slot de stderrLine pode fechar ou destruir o transporte (e o Peer que o possui).
    const QPointer<ProcessTransport> self{this};
    qsizetype newline = 0;
    while ((newline = stderr_buffer_.indexOf('\n')) >= 0) {
        QByteArray line = stderr_buffer_.left(newline);
        stderr_buffer_.remove(0, newline + 1);
        if (line.endsWith('\r')) {
            line.chop(1);
        }
        emit stderrLine(QString::fromUtf8(line));
        if (self.isNull() || closed_) {
            return;
        }
    }
    if (flush && !stderr_buffer_.isEmpty()) {
        const QByteArray rest = std::exchange(stderr_buffer_, QByteArray{});
        emit stderrLine(QString::fromUtf8(rest));
    }
}

void ProcessTransport::handleFinished(int exit_code, QProcess::ExitStatus status) {
    if (closed_) {
        return;
    }
    const QPointer<ProcessTransport> self{this};
    readStdout();
    if (self.isNull() || closed_) {
        return;
    }
    readStderr(true);
    if (self.isNull() || closed_) {
        return;
    }
    emit processFinished(exit_code, status);
    if (!self.isNull() && events_ != nullptr && !eof_delivered_) {
        eof_delivered_ = true;
        events_->on_eof();
    }
}

void ProcessTransport::handleError(QProcess::ProcessError error) {
    if (closed_ || events_ == nullptr) {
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
