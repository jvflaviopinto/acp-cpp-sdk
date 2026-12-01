#pragma once

// Cliente mínimo (T4.7): initialize, session/new e um prompt, imprimindo a resposta do agente.
// O fluxo fica nesta função para que o exemplo e o teste usem o mesmo código.

#include "acp/acp.hpp"

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <variant>

namespace acp::examples {

/// Resultado do cliente mínimo.
struct MinimalClientResult {
    std::string agent_name;
    std::string reply;
    std::optional<schema::StopReason> stop_reason;
    std::optional<core::Error> error;
};

/// Estado vivo do cliente mínimo: mantenha-o até `done` rodar.
struct MinimalClient {
    std::optional<client::Connection> connection;
    std::optional<client::Session> session;
    MinimalClientResult result;
};

/// Conecta, abre uma sessão em `cwd` e envia `prompt`. `done` roda uma vez no fim.
inline std::shared_ptr<MinimalClient>
run_minimal_client(std::unique_ptr<transport::Transport> transport, core::Executor executor,
                   std::string cwd, std::string prompt,
                   std::function<void(const MinimalClientResult&)> done) {
    auto self = std::make_shared<MinimalClient>();
    client::Options options;
    options.executor = std::move(executor);
    client::Handlers handlers;
    // Sem handlers de arquivo nem terminal: o cliente não anuncia essas capabilities.
    handlers.request_permission = [](schema::RequestPermissionRequest request,
                                     client::PermissionResponder responder) {
        // Política do exemplo: escolhe a primeira opção de permitir, ou cancela.
        for (const auto& option : request.options) {
            if (option.kind == schema::PermissionOptionKind::allow_once) {
                responder.select(option.option_id);
                return;
            }
        }
        responder.cancel();
    };

    auto connector = std::make_shared<client::Connector>(std::move(transport), std::move(handlers),
                                                         std::move(options));
    auto finish = [self, done](std::optional<core::Error> error) {
        self->result.error = std::move(error);
        done(self->result);
    };
    connector->initialize(
        schema::Implementation{.name = "acp-cpp-minimal-client",
                               .title = std::nullopt,
                               .version = std::string{core::library_version()},
                               .meta = std::nullopt},
        [self, connector, finish, cwd = std::move(cwd),
         prompt = std::move(prompt)](core::Result<client::Connection> connection) mutable {
            if (!connection) {
                finish(connection.error());
                return;
            }
            self->connection.emplace(std::move(*connection));
            if (const auto& info = self->connection->agent_info()) {
                self->result.agent_name = info->name;
            }
            schema::NewSessionRequest request{};
            request.cwd = std::move(cwd);
            self->connection->new_session(
                std::move(request), [self, finish, prompt = std::move(prompt)](
                                        core::Result<client::Session> session) mutable {
                    if (!session) {
                        finish(session.error());
                        return;
                    }
                    self->session.emplace(std::move(*session));
                    // Captura fraca: a sessão guarda este callback, e a sessão pertence a self.
                    self->session->on_update([weak = std::weak_ptr<MinimalClient>(self)](
                                                 const schema::SessionUpdate& update,
                                                 const client::SessionState& /*state*/) {
                        auto client = weak.lock();
                        if (!client) {
                            return;
                        }
                        if (const auto* chunk = std::get_if<schema::AgentMessageChunk>(&update)) {
                            if (const auto* text =
                                    std::get_if<schema::TextContent>(&chunk->content)) {
                                client->result.reply += text->text;
                            }
                        }
                    });
                    self->session->prompt(
                        {acp::text(std::move(prompt))},
                        [self, finish](core::Result<schema::PromptResponse> response) {
                            if (!response) {
                                finish(response.error());
                                return;
                            }
                            self->result.stop_reason = response->stop_reason;
                            finish(std::nullopt);
                        });
                });
        });
    return self;
}

} // namespace acp::examples
