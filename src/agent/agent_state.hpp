#pragma once

// Estado compartilhado do agente (padrão P4).

#include "acp/agent/handlers.hpp"
#include "acp/core/callback.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/rpc/responder.hpp"
#include "acp/schema/schema.hpp"
#include "acp/transport/transport.hpp"

#include <map>
#include <memory>
#include <set>
#include <string>

namespace acp::agent::detail {

class AgentState;

using SharedExecutor = std::shared_ptr<core::Executor>;

struct PromptCore {
    std::weak_ptr<AgentState> agent;
    SharedExecutor executor;
    schema::SessionId session_id;
    rpc::Responder<schema::PromptResponse> responder;
    bool cancelled = false;
    core::Callback<void()> on_cancel;

    /// Marca o turno como cancelado e dispara on_cancel uma vez (no despacho, sem executor).
    void signal_cancel();
};

class AgentState : public std::enable_shared_from_this<AgentState> {
public:
    AgentState(std::unique_ptr<transport::Transport> transport, Handlers handlers, Options options);

    void register_handlers();
    void forget_session(const std::string& id);

    SharedExecutor executor;
    std::shared_ptr<rpc::Tracer> tracer;
    std::unique_ptr<rpc::Peer> peer;
    Handlers handlers;
    schema::AgentCapabilities capabilities;
    schema::Implementation agent_info;
    std::vector<schema::AuthMethod> auth_methods;
    bool initialized = false;
    schema::InitializeRequest init;
    std::set<std::string> sessions;
    std::map<std::string, std::weak_ptr<PromptCore>> prompts;
};

} // namespace acp::agent::detail
