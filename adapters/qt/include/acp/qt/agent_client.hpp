#pragma once

#include "acp/client/connection.hpp"
#include "acp/client/connector.hpp"
#include "acp/client/handlers.hpp"
#include "acp/core/callback.hpp"
#include "acp/core/limits.hpp"
#include "acp/qt/executor.hpp"
#include "acp/qt/process_transport.hpp"
#include "acp/rpc/tracer.hpp"
#include "acp/schema/schema.hpp"
#include "acp/transport/transport.hpp"

#include <QObject>
#include <QString>
#include <QStringList>
#include <cstdint>
#include <memory>
#include <optional>

namespace acp::qt {

/// Pedido de permissão exposto à interface como `QObject` (REQ-QT-5). Pertence ao `AgentClient` e
/// se apaga depois de respondido ou de `cancelled()`. Abandonar sem responder equivale a
/// `cancel()`.
class PermissionRequest final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString title READ title CONSTANT)
    Q_PROPERTY(QStringList optionIds READ optionIds CONSTANT)
    Q_PROPERTY(QStringList optionNames READ optionNames CONSTANT)

public:
    PermissionRequest(schema::RequestPermissionRequest request,
                      client::PermissionResponder responder, QObject* parent);

    [[nodiscard]] const schema::RequestPermissionRequest& request() const noexcept {
        return request_;
    }
    [[nodiscard]] QString title() const;
    [[nodiscard]] QStringList optionIds() const;
    [[nodiscard]] QStringList optionNames() const;
    [[nodiscard]] bool isCompleted() const noexcept { return responder_.completed(); }

    /// Responde com a opção `option_id`.
    Q_INVOKABLE void select(const QString& option_id);
    /// Responde `cancelled`.
    Q_INVOKABLE void cancel();

signals:
    /// O agente ou o cancelamento do turno encerrou o pedido: feche o diálogo. O pedido responde
    /// `cancelled`, se ainda faltava, e se apaga com `deleteLater()`.
    void cancelled();
    /// O pedido foi respondido.
    void completed();

private:
    schema::RequestPermissionRequest request_;
    client::PermissionResponder responder_;
};

/// Configuração do cliente da fachada Qt.
struct ClientConfig {
    /// `request_permission` vazio faz a fachada emitir `permissionRequested`.
    client::Handlers handlers;
    schema::Implementation client_info{.name = "acp-cpp-qt", .version = "0"};
    core::Limits limits;
    rpc::Tracer tracer;
    schema::ClientCapabilities extra_capabilities;
};

/// Fachada Qt de um cliente ACP (REQ-QT-5): um `QObject` com sinais para inicialização,
/// permissão pedida, stderr do agente e fechamento.
///
/// Tudo ocorre na thread do objeto; outras threads usam conexões enfileiradas ou `executor()`.
/// Destruir o objeto fecha a conexão e encerra o processo sem bloquear.
class AgentClient final : public QObject {
    Q_OBJECT

public:
    explicit AgentClient(QObject* parent = nullptr);
    AgentClient(const AgentClient&) = delete;
    AgentClient(AgentClient&&) = delete;
    AgentClient& operator=(const AgentClient&) = delete;
    AgentClient& operator=(AgentClient&&) = delete;
    ~AgentClient() override;

    /// Inicia o agente como subprocesso e envia `initialize`. O desfecho chega por
    /// `initialized()` ou `failed()`.
    void start(ProcessOptions process, ClientConfig config = {});

    /// Igual, sobre um transporte já pronto.
    void start(std::unique_ptr<transport::Transport> transport, ClientConfig config = {});

    [[nodiscard]] bool isInitialized() const noexcept;

    /// A conexão, depois de `initialized()`; nula antes.
    [[nodiscard]] client::Connection* connection() noexcept;

    /// `session/new`; `done` não roda se `context` for destruído antes (REQ-QT-6).
    void newSession(schema::NewSessionRequest request, QObject* context,
                    core::Callback<void(core::Result<client::Session>)> done);

    /// Executor da thread deste objeto.
    [[nodiscard]] core::Executor executor() const;

    /// Fecha a conexão e encerra o processo sem bloquear.
    void close();

signals:
    void initialized();
    void failed(const QString& message);
    void permissionRequested(acp::qt::PermissionRequest* request);
    void stderrLine(const QString& line);
    void closed(const QString& reason);

private:
    void begin(std::unique_ptr<transport::Transport> transport, ClientConfig config);

    QObject* context_; // dono do estado da conexão; recebe as tarefas do executor (REQ-QT-2)
    std::optional<client::Connector> connector_;
    std::optional<client::Connection> connection_;
    std::uint64_t generation_ = 0; // muda a cada start(); callbacks antigos se calam
};

} // namespace acp::qt
