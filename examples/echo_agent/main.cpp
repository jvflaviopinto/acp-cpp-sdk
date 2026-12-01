// Agente de eco por stdio: rode-o como subprocesso de um cliente ACP.

#include "acp/transport/stdio_transport.hpp"

#include "echo_agent.hpp"

#include <memory>

int main() {
    auto transport = std::make_unique<acp::transport::StdioTransport>();
    auto& stdio = *transport;
    auto agent = acp::examples::make_echo_agent(std::move(transport), stdio.executor());
    agent.start();
    return stdio.run_blocking().has_value() ? 0 : 1;
}
