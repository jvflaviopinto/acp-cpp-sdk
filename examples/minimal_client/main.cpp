// Cliente mínimo por stdio. O núcleo não cria processos (ADR-0010): ligue a entrada e a saída a
// um agente por pipe, por exemplo com `mkfifo`, `socat` ou um adaptador Qt/Asio.
//
//   minimal_client [texto do prompt]

#include "acp/transport/stdio_transport.hpp"

#include "minimal_client.hpp"

#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>

int main(int argc, char** argv) {
    const std::string prompt = argc > 1 ? argv[1] : "Hello from acp-cpp";
    auto transport = std::make_unique<acp::transport::StdioTransport>();
    auto& stdio = *transport;
    int exit_code = 1;
    std::shared_ptr<acp::examples::MinimalClient> client;
    client = acp::examples::run_minimal_client(
        std::move(transport), stdio.executor(), std::filesystem::current_path().string(), prompt,
        [&](const acp::examples::MinimalClientResult& result) {
            if (result.error) {
                std::fprintf(stderr, "erro: %s\n", result.error->message.c_str());
            } else {
                std::fprintf(stderr, "%s: %s\n", result.agent_name.c_str(), result.reply.c_str());
                exit_code = 0;
            }
            if (client->connection) {
                client->connection->close();
            }
        });
    (void)stdio.run_blocking();
    return exit_code;
}
