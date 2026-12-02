#include "acp/qt/agent_client.hpp"

#include <QPointer>
#include <utility>

namespace acp::qt {

// --- PermissionRequest ----------------------------------------------------------------------

PermissionRequest::PermissionRequest(schema::RequestPermissionRequest request,
                                     client::PermissionResponder responder, QObject* parent)
    : QObject(parent), request_(std::move(request)), responder_(std::move(responder)) {
    // O agente ou o cancelamento do turno encerrou o pedido: avisa a interface, responde
    // `cancelled` se ainda faltava e se apaga, como depois de select() ou cancel().
    responder_.on_cancel([self = QPointer<PermissionRequest>(this)] {
        if (self.isNull()) {
            return;
        }
        emit self->cancelled();
        if (self.isNull()) {
            return;
        }
        self->responder_.cancel();
        self->deleteLater();
    });
}

QString PermissionRequest::title() const {
    return QString::fromStdString(request_.tool_call.title.value_or(std::string{}));
}

QStringList PermissionRequest::optionIds() const {
    QStringList out;
    for (const auto& option : request_.options) {
        out << QString::fromStdString(option.option_id.value());
    }
    return out;
}

QStringList PermissionRequest::optionNames() const {
    QStringList out;
    for (const auto& option : request_.options) {
        out << QString::fromStdString(option.name);
    }
    return out;
}

void PermissionRequest::select(const QString& option_id) {
    if (responder_.completed()) {
        return;
    }
    responder_.select(schema::PermissionOptionId{option_id.toStdString()});
    emit completed();
    deleteLater();
}

void PermissionRequest::cancel() {
    if (responder_.completed()) {
        return;
    }
    responder_.cancel();
    emit completed();
    deleteLater();
}

// --- AgentClient ----------------------------------------------------------------------------

AgentClient::AgentClient(QObject* parent) : QObject(parent), context_(new QObject(this)) {}

AgentClient::~AgentClient() {
    close();
}

void AgentClient::start(ProcessOptions process, ClientConfig config) {
    auto transport = std::make_unique<ProcessTransport>(std::move(process));
    connect(transport.get(), &ProcessTransport::stderrLine, this, &AgentClient::stderrLine);
    begin(std::move(transport), std::move(config));
}

void AgentClient::start(std::unique_ptr<transport::Transport> transport, ClientConfig config) {
    begin(std::move(transport), std::move(config));
}

void AgentClient::begin(std::unique_ptr<transport::Transport> transport, ClientConfig config) {
    close();
    connection_.reset();
    connector_.reset();
    // Callbacks da conexão anterior ainda na fila não falam pela nova.
    const std::uint64_t generation = ++generation_;

    client::Options options;
    options.executor = make_executor(context_);
    options.limits = config.limits;
    options.tracer = std::move(config.tracer);
    options.extra_capabilities = std::move(config.extra_capabilities);

    auto handlers = std::move(config.handlers);
    if (!handlers.request_permission) {
        handlers.request_permission =
            [self = QPointer<AgentClient>(this)](schema::RequestPermissionRequest request,
                                                 client::PermissionResponder responder) {
                if (self.isNull()) {
                    return; // o PermissionResponder responde cancelled ao ser destruído
                }
                auto* pending =
                    new PermissionRequest(std::move(request), std::move(responder), self.data());
                emit self->permissionRequested(pending);
            };
    }

    connector_.emplace(std::move(transport), std::move(handlers), std::move(options));
    connector_->initialize(
        std::move(config.client_info),
        guarded<core::Result<client::Connection>>(
            context_, [this, generation](core::Result<client::Connection> result) {
                if (generation != generation_) {
                    return;
                }
                if (!result) {
                    emit failed(QString::fromStdString(result.error().message));
                    return;
                }
                connection_.emplace(std::move(*result));
                connection_->on_closed(
                    guarded<core::Error>(context_, [this, generation](core::Error reason) {
                        if (generation != generation_) {
                            return;
                        }
                        emit closed(QString::fromStdString(reason.message));
                    }));
                emit initialized();
            }));
}

bool AgentClient::isInitialized() const noexcept {
    return connection_.has_value() && connection_->is_open();
}

client::Connection* AgentClient::connection() noexcept {
    return connection_ ? &*connection_ : nullptr;
}

void AgentClient::newSession(schema::NewSessionRequest request, QObject* context,
                             core::Callback<void(core::Result<client::Session>)> done) {
    auto guarded_done = guarded<core::Result<client::Session>>(context, std::move(done));
    if (!connection_) {
        executor()([done = std::move(guarded_done)]() mutable {
            done(core::make_error(core::ErrorKind::invalid_state, "cliente não inicializado"));
        });
        return;
    }
    connection_->new_session(std::move(request), std::move(guarded_done));
}

core::Executor AgentClient::executor() const {
    return make_executor(context_);
}

void AgentClient::close() {
    if (connection_) {
        connection_->close();
    } else if (connector_) {
        connector_->close();
    }
}

} // namespace acp::qt
