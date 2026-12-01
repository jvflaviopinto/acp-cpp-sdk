#pragma once

#include "acp/core/raw_json.hpp"
#include "acp/rpc/codec.hpp"
#include "acp/rpc/method.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/transport/memory_transport.hpp"

#include "support/manual_executor.hpp"
#include "support/raw_end.hpp"
#include <nlohmann/json.hpp>

#include <memory>
#include <optional>
#include <string>
#include <utility>

namespace acp::test {

/// Tipo de teste com codec escrito como um usuário escreveria, pela ponte RawJson.
struct Text {
    std::string text;
    friend bool operator==(const Text&, const Text&) = default;
};

inline const rpc::Method<Text, Text> echo_method{"test/echo"};
inline const rpc::Method<core::RawJson, core::RawJson> raw_method{"test/raw"};
inline const rpc::Notification<Text> note_method{"test/note"};

/// Converte JSON de teste em RawJson.
inline core::RawJson raw(const nlohmann::json& value) {
    return core::RawJson::parse(value.dump()).value();
}

/// Peer sob teste no lado `first`; o lado `second` é um `RawEnd`.
struct PeerFixture {
    explicit PeerFixture(rpc::PeerOptions options = {}, bool start = true) {
        auto pair = transport::MemoryTransport::make_pair();
        link = pair.link;
        remote = std::make_unique<RawEnd>(std::move(pair.second));
        options.executor = executor.executor();
        peer.emplace(std::move(pair.first), std::move(options));
        if (start) {
            peer->start();
        }
    }

    /// Entrega bytes e roda tarefas até ficar quieto.
    void run() { drive(*link, executor); }

    ManualExecutor executor;
    std::shared_ptr<transport::MemoryLink> link;
    std::unique_ptr<RawEnd> remote;
    std::optional<rpc::Peer> peer;
};

} // namespace acp::test

template <>
struct acp::rpc::Codec<acp::test::Text> {
    static core::Result<acp::test::Text> decode(const JsonValue& json, DecodeContext& context) {
        const auto value = nlohmann::json::parse(to_raw(json).text());
        context.push("text");
        if (!value.is_object() || !value.contains("text") || !value["text"].is_string()) {
            auto error = context.error("esperado string");
            context.pop();
            return std::unexpected(std::move(error));
        }
        context.pop();
        return acp::test::Text{value["text"].get<std::string>()};
    }
    static void encode(const acp::test::Text& value, JsonValue& json) {
        assign_raw(json, acp::test::raw(nlohmann::json{{"text", value.text}}));
    }
};
