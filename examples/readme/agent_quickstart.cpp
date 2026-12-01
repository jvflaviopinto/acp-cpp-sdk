// Agente: responde cada prompt com um chunk de texto.
#include <acp/acp.hpp>

#include <memory>
#include <utility>

int main() {
    auto transport = std::make_unique<acp::transport::StdioTransport>();
    auto& stdio = *transport;

    acp::agent::Handlers handlers;
    handlers.new_session = [](acp::schema::NewSessionRequest,
                              acp::agent::Reply<acp::schema::NewSessionResponse> reply) {
        reply.resolve({.session_id = acp::schema::SessionId{"s-1"}});
    };
    handlers.prompt = [](acp::schema::PromptRequest, acp::agent::PromptContext context) {
        acp::schema::AgentMessageChunk chunk{};
        chunk.content = acp::text("Recebido.");
        (void)context.update(chunk);
        context.finish(acp::schema::StopReason::end_turn);
    };

    acp::agent::Options options;
    options.executor = stdio.executor();
    options.agent_info = {.name = "my-agent", .version = "1.0"};
    acp::agent::Connector agent{std::move(transport), std::move(handlers), std::move(options)};
    agent.start();
    return stdio.run_blocking().has_value() ? 0 : 1;
}
