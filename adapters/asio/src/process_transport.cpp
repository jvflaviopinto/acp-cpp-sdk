#include "acp/asio/process_transport.hpp"

#include <boost/process/v2/environment.hpp>
#include <boost/process/v2/process.hpp>
#include <boost/process/v2/start_dir.hpp>
#include <boost/process/v2/stdio.hpp>

#include <array>
#include <deque>
#include <exception>
#include <memory>
#include <span>
#include <string>
#include <utility>

namespace acp::asio {

namespace bp = boost::process::v2;

struct ProcessTransport::Impl : std::enable_shared_from_this<Impl> {
    Impl(Strand s, ProcessOptions o)
        : strand(std::move(s)), options(std::move(o)), in(strand), out(strand), err(strand),
          timer(strand) {}

    void launch() {
        if (closed) {
            return;
        }
        try {
            // Boost.Process usa boost::filesystem::path; a conversão passa por string.
            std::string exe = options.program.string();
            if (!options.program.has_parent_path()) {
                if (auto found = bp::environment::find_executable(exe); !found.empty()) {
                    exe = found.string();
                }
            }
            const auto dir = options.working_directory.empty() ? std::filesystem::current_path()
                                                               : options.working_directory;
            if (options.environment) {
                std::vector<bp::environment::key_value_pair> env;
                for (const auto& [key, value] : *options.environment) {
                    env.emplace_back(key, value);
                }
                process.emplace(strand, exe, options.arguments, bp::process_stdio{in, out, err},
                                bp::process_start_dir{dir.string()}, bp::process_environment{env});
            } else {
                process.emplace(strand, exe, options.arguments, bp::process_stdio{in, out, err},
                                bp::process_start_dir{dir.string()});
            }
        } catch (const std::exception&) {
            if (events != nullptr) {
                events->on_error(core::Error{.kind = core::ErrorKind::transport,
                                             .message = "falha ao iniciar o processo do agente",
                                             .code = std::nullopt,
                                             .data = std::nullopt});
            }
            if (events != nullptr) {
                events->on_eof();
            }
            return;
        }
        started = true;
        read_out();
        read_err();
        process->async_wait(
            net::bind_executor(strand, [self = shared_from_this()](error_code, int) {
                self->exited = true;
                self->timer.cancel();
            }));
        flush();
    }

    void read_out() {
        out.async_read_some(
            net::buffer(out_buffer),
            net::bind_executor(strand, [self = shared_from_this()](const error_code& ec,
                                                                   std::size_t n) {
                if (self->closed || self->events == nullptr) {
                    return;
                }
                if (!ec) {
                    self->events->on_bytes(std::as_bytes(std::span{self->out_buffer.data(), n}));
                    self->read_out();
                    return;
                }
                self->events->on_eof();
            }));
    }

    void read_err() {
        err.async_read_some(
            net::buffer(err_buffer),
            net::bind_executor(
                strand, [self = shared_from_this()](const error_code& ec, std::size_t n) {
                    if (!ec) {
                        self->err_line.append(self->err_buffer.data(), n);
                        std::size_t pos = 0;
                        while ((pos = self->err_line.find('\n')) != std::string::npos) {
                            auto line = self->err_line.substr(0, pos);
                            self->err_line.erase(0, pos + 1);
                            if (!line.empty() && line.back() == '\r') {
                                line.pop_back();
                            }
                            if (self->options.on_stderr_line && !self->closed) {
                                self->options.on_stderr_line(std::move(line));
                            }
                        }
                        self->read_err();
                        return;
                    }
                    if (!self->err_line.empty() && self->options.on_stderr_line && !self->closed) {
                        self->options.on_stderr_line(std::exchange(self->err_line, {}));
                    }
                }));
    }

    void flush() {
        if (!started || writing || queue.empty() || closed) {
            return;
        }
        writing = true;
        // O frame em voo sai da fila e fica com o handler: close() limpa a fila enquanto a
        // escrita ainda lê o buffer.
        auto frame = std::make_shared<std::string>(std::move(queue.front()));
        queue.pop_front();
        net::async_write(in, net::buffer(*frame),
                         net::bind_executor(strand, [self = shared_from_this(),
                                                     frame](const error_code& ec, std::size_t n) {
                             self->writing = false;
                             if (self->closed) {
                                 return;
                             }
                             if (ec) {
                                 if (self->events != nullptr) {
                                     self->events->on_error(
                                         core::Error{.kind = core::ErrorKind::transport,
                                                     .message = "falha de escrita no agente",
                                                     .code = std::nullopt,
                                                     .data = std::nullopt});
                                 }
                                 return;
                             }
                             self->queued -= n;
                             self->flush();
                         }));
    }

    // Mesma sequência do adaptador Qt (REQ-QT-4): fecha o stdin, espera, pede o fim, espera,
    // mata. Nada bloqueia; os handlers seguram o estado até o processo sair.
    void retire() {
        error_code ignored;
        in.close(ignored);
        if (!process || exited) {
            return;
        }
        timer.expires_after(options.grace);
        timer.async_wait([self = shared_from_this()](const error_code& ec) {
            if (ec || self->exited || !self->process) {
                return;
            }
            error_code request_ignored;
            self->process->request_exit(request_ignored);
            self->timer.expires_after(self->options.grace);
            self->timer.async_wait([self](const error_code& again) {
                if (again || self->exited || !self->process) {
                    return;
                }
                error_code terminate_ignored;
                self->process->terminate(terminate_ignored);
            });
        });
    }

    Strand strand;
    ProcessOptions options;
    net::writable_pipe in;
    net::readable_pipe out;
    net::readable_pipe err;
    net::steady_timer timer;
    std::optional<bp::process> process;
    transport::TransportEvents* events = nullptr;
    bool closed = false;
    bool started = false;
    bool exited = false;
    bool writing = false;
    std::deque<std::string> queue;
    std::size_t queued = 0;
    std::array<char, 65536> out_buffer{};
    std::array<char, 4096> err_buffer{};
    std::string err_line;
};

ProcessTransport::ProcessTransport(Strand strand, ProcessOptions options)
    : impl_(std::make_shared<Impl>(std::move(strand), std::move(options))) {}

ProcessTransport::~ProcessTransport() {
    close();
}

void ProcessTransport::start(transport::TransportEvents& events) {
    if (impl_->closed || impl_->events != nullptr) {
        return;
    }
    impl_->events = &events;
    net::post(impl_->strand, [impl = impl_] { impl->launch(); });
}

core::Result<void> ProcessTransport::write(std::string frame) {
    if (impl_->closed) {
        return core::make_error(core::ErrorKind::closed, "transporte fechado");
    }
    impl_->queued += frame.size();
    impl_->queue.push_back(std::move(frame));
    impl_->flush();
    return {};
}

std::size_t ProcessTransport::queued_bytes() const noexcept {
    return impl_->queued;
}

void ProcessTransport::close() noexcept {
    if (impl_->closed) {
        return;
    }
    impl_->closed = true;
    impl_->events = nullptr;
    impl_->queue.clear();
    impl_->queued = 0;
    try {
        net::post(impl_->strand, [impl = impl_] { impl->retire(); });
    } catch (...) { // NOLINT(bugprone-empty-catch): close() é noexcept
    }
}

} // namespace acp::asio
