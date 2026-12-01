// T2.8: processo de eco sobre StdioTransport. Toda requisição é respondida com os próprios
// params; `exit` fecha a conexão.

#include "acp/core/raw_json.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/transport/stdio_transport.hpp"

#include <memory>
#include <string>
#include <utility>

int main() {
    auto transport = std::make_unique<acp::transport::StdioTransport>();
    auto& stdio = *transport;
    acp::rpc::Peer peer{std::move(transport), acp::rpc::PeerOptions{.executor = stdio.executor()}};
    peer.on_request_fallback([&peer](std::string method, acp::core::RawJson params,
                                     acp::rpc::Responder<acp::core::RawJson> responder) {
        responder.resolve(params);
        if (method == "exit") {
            peer.close();
        }
    });
    peer.start();
    return stdio.run_blocking().has_value() ? 0 : 1;
}
