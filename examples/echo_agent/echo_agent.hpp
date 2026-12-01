#pragma once

// Agente de eco (T5.3). Devolve o texto do prompt como agent_message_chunk e demonstra os
// caminhos do protocolo por comandos no texto:
//   /permission  pede permissão ao cliente e relata a escolha
//   /wait        só termina quando o cliente cancelar (stopReason cancelled)
//   /tool        relata uma tool call que termina com sucesso

#include "acp/acp.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <variant>

namespace acp::examples {

namespace detail {

inline std::string prompt_text(const schema::PromptRequest& request) {
    std::string out;
    for (const auto& block : request.prompt) {
        if (const auto* text = std::get_if<schema::TextContent>(&block)) {
            out += text->text;
        }
    }
    return out;
}

inline schema::SessionUpdate say(std::string text, std::string message_id) {
    schema::AgentMessageChunk chunk{};
    chunk.content = acp::text(std::move(text));
    chunk.message_id = schema::MessageId{std::move(message_id)};
    return chunk;
}

} // namespace detail

/// Cria o agente de eco sobre `transport`. Chame `start()` no resultado.
inline agent::Connector make_echo_agent(std::unique_ptr<transport::Transport> transport,
                                        core::Executor executor) {
    auto counter = std::make_shared<std::size_t>(0);
    agent::Handlers handlers;
    handlers.new_session = [counter](schema::NewSessionRequest /*request*/,
                                     agent::Reply<schema::NewSessionResponse> reply) {
        ++*counter;
        schema::NewSessionResponse response{};
        response.session_id = schema::SessionId{"session-" + std::to_string(*counter)};
        reply.resolve(response);
    };
    handlers.prompt = [counter](schema::PromptRequest request, agent::PromptContext context) {
        const std::string text = detail::prompt_text(request);
        const std::string message_id = "m" + std::to_string(++*counter);
        auto shared = std::make_shared<agent::PromptContext>(std::move(context));

        if (text.starts_with("/wait")) {
            (void)shared->update(detail::say("waiting for cancel", message_id));
            shared->on_cancel([shared] { shared->finish(schema::StopReason::cancelled); });
            return;
        }
        if (text.starts_with("/permission")) {
            schema::RequestPermissionRequest ask{};
            ask.tool_call.tool_call_id = schema::ToolCallId{"call-" + message_id};
            ask.tool_call.title = "Echo something";
            ask.options = {
                acp::permission_option("allow", "Allow", schema::PermissionOptionKind::allow_once),
                acp::permission_option("reject", "Reject",
                                       schema::PermissionOptionKind::reject_once)};
            shared->request_permission(
                std::move(ask),
                [shared, message_id](core::Result<schema::RequestPermissionResponse> response) {
                    std::string outcome = "error";
                    if (response) {
                        if (const auto* selected = std::get_if<schema::SelectedPermissionOutcome>(
                                &response->outcome)) {
                            outcome = "selected " + selected->option_id.value();
                        } else {
                            outcome = "cancelled";
                        }
                    }
                    (void)shared->update(detail::say(outcome, message_id));
                    shared->finish(shared->cancelled() ? schema::StopReason::cancelled
                                                       : schema::StopReason::end_turn);
                });
            return;
        }
        if (text.starts_with("/tool")) {
            schema::ToolCall call{};
            call.tool_call_id = schema::ToolCallId{"tool-" + message_id};
            call.title = "Echo tool";
            call.kind = schema::ToolKind::other;
            call.status = schema::ToolCallStatus::in_progress;
            (void)shared->update(call);
            schema::ToolCallUpdate done{};
            done.tool_call_id = call.tool_call_id;
            done.status = schema::ToolCallStatus::completed;
            (void)shared->update(done);
        }
        (void)shared->update(detail::say(text, message_id));
        shared->finish(schema::StopReason::end_turn);
    };

    agent::Options options;
    options.executor = std::move(executor);
    options.agent_info = schema::Implementation{.name = "acp-cpp-echo-agent",
                                                .title = "Echo agent",
                                                .version = std::string{core::library_version()},
                                                .meta = std::nullopt};
    return agent::Connector{std::move(transport), std::move(handlers), std::move(options)};
}

} // namespace acp::examples
