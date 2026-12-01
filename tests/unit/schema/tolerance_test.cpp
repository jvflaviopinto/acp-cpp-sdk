// T3.7 / AT-10: fixtures escritas à mão, independentes do gerador, para cada anotação
// x-deserialize-*, variantes desconhecidas e erros de decodificação (REQ-SCH-4 a 6).

#include "acp/schema/schema.hpp"

#include "core/json_impl.hpp"
#include <catch2/catch_test_macros.hpp>

#include <string>
#include <variant>

namespace schema = acp::schema;
using acp::rpc::Codec;
using acp::rpc::DecodeContext;
using acp::rpc::JsonValue;

namespace {

template <class T>
acp::core::Result<T> decode(const std::string& text, DecodeContext& context) {
    JsonValue json{acp::core::detail::Json::parse(text)};
    return Codec<T>::decode(json, context);
}

template <class T>
acp::core::detail::Json encode(const T& value) {
    JsonValue json;
    Codec<T>::encode(value, json);
    return json.json;
}

} // namespace

TEST_CASE("default-on-error turns an invalid optional field into absent", "[schema][tolerance]") {
    DecodeContext context;
    auto update = decode<schema::ToolCallUpdate>(
        R"({"toolCallId":"t1","title":5,"status":"bogus","kind":"edit"})", context);
    REQUIRE(update.has_value());
    CHECK(update->tool_call_id.value() == "t1");
    CHECK_FALSE(update->title.has_value());
    CHECK_FALSE(update->status.has_value());
    CHECK(update->kind == schema::ToolKind::edit);
    REQUIRE(context.warnings().size() == 2);
    CHECK(context.warnings()[0].starts_with("/status"));
    CHECK(context.warnings()[1].starts_with("/title"));
}

TEST_CASE("skip-invalid-items drops bad entries with a warning", "[schema][tolerance]") {
    DecodeContext context;
    auto plan = decode<schema::Plan>(
        R"({"entries":[{"content":"a","priority":"high","status":"pending"},
                       {"content":"b","priority":"urgent","status":"pending"},
                       {"content":"c","priority":"low","status":"completed"}]})",
        context);
    REQUIRE(plan.has_value());
    REQUIRE(plan->entries.size() == 2);
    CHECK(plan->entries[0].content == "a");
    CHECK(plan->entries[1].content == "c");
    REQUIRE(context.warnings().size() == 1);
    CHECK(context.warnings()[0].starts_with("/entries/1"));
}

TEST_CASE("default-on-error on a required array yields an empty array", "[schema][tolerance]") {
    DecodeContext context;
    auto plan = decode<schema::Plan>(R"({"entries":"not an array"})", context);
    REQUIRE(plan.has_value());
    CHECK(plan->entries.empty());
    CHECK(context.warnings().size() == 1);
}

TEST_CASE("default-on-null treats null as absent", "[schema][tolerance]") {
    DecodeContext context;
    auto request = decode<schema::NewSessionRequest>(R"({"cwd":"/w","mcpServers":null})", context);
    REQUIRE(request.has_value());
    CHECK(request->mcp_servers.empty());
    CHECK(context.warnings().empty());

    DecodeContext strict;
    auto missing = decode<schema::NewSessionRequest>(R"({"mcpServers":[]})", strict);
    REQUIRE_FALSE(missing.has_value());
    CHECK(missing.error().data->text() == R"({"path":"/cwd"})");
}

TEST_CASE("unknown session updates are preserved and re-emitted", "[schema][tolerance]") {
    DecodeContext context;
    auto note = decode<schema::SessionNotification>(
        R"({"sessionId":"s1","update":{"sessionUpdate":"x_future","payload":[1,2]}})", context);
    REQUIRE(note.has_value());
    const auto* unknown = std::get_if<schema::SessionUpdateUnknown>(&note->update);
    REQUIRE(unknown != nullptr);
    CHECK(unknown->tag == "x_future");
    const auto out = encode(*note);
    CHECK(out["update"]["sessionUpdate"] == "x_future");
    CHECK(out["update"]["payload"][1] == 2);
}

TEST_CASE("unknown content blocks and tool call content are preserved", "[schema][tolerance]") {
    DecodeContext context;
    auto block = decode<schema::ContentBlock>(R"({"type":"video","url":"x"})", context);
    REQUIRE(block.has_value());
    CHECK(std::get<schema::ContentBlockUnknown>(*block).tag == "video");

    auto content = decode<schema::ToolCallContent>(R"({"type":"chart","series":[]})", context);
    REQUIRE(content.has_value());
    CHECK(std::holds_alternative<schema::ToolCallContentUnknown>(*content));
}

TEST_CASE("known variants decode to their alternative", "[schema][tolerance]") {
    DecodeContext context;
    auto note = decode<schema::SessionNotification>(
        R"({"sessionId":"s1","update":{"sessionUpdate":"agent_message_chunk",
            "content":{"type":"text","text":"hi"},"messageId":"m1"}})",
        context);
    REQUIRE(note.has_value());
    const auto& chunk = std::get<schema::AgentMessageChunk>(note->update);
    CHECK(std::get<schema::TextContent>(chunk.content).text == "hi");
    CHECK(chunk.message_id == schema::MessageId{"m1"});
}

TEST_CASE("open enums keep unknown values", "[schema][tolerance]") {
    DecodeContext context;
    auto option = decode<schema::SessionConfigOption>(
        R"({"id":"o","name":"Effort","category":"x_custom","type":"boolean","currentValue":true})",
        context);
    REQUIRE(option.has_value());
    REQUIRE(option->category.has_value());
    CHECK(option->category->unknown() == "x_custom");
    CHECK(encode(*option)["category"] == "x_custom");
}

TEST_CASE("decode errors carry the field path without the value", "[schema][tolerance]") {
    DecodeContext context;
    auto note = decode<schema::SessionNotification>(
        R"({"sessionId":"s1","update":{"sessionUpdate":"tool_call_update","toolCallId":123}})",
        context);
    REQUIRE_FALSE(note.has_value());
    CHECK(note.error().kind == acp::core::ErrorKind::invalid_message);
    CHECK(note.error().data->text() == R"({"path":"/update/toolCallId"})");
    CHECK(note.error().message.find("123") == std::string::npos);
}

TEST_CASE("unknown discriminator without Unknown alternative is an error", "[schema][tolerance]") {
    DecodeContext context;
    auto outcome = decode<schema::RequestPermissionOutcome>(R"({"outcome":"maybe"})", context);
    REQUIRE_FALSE(outcome.has_value());
    CHECK(outcome.error().data->text() == R"({"path":"/outcome"})");
}

TEST_CASE("unknown root fields are ignored and _meta is preserved", "[schema][tolerance]") {
    DecodeContext context;
    auto text = decode<schema::TextContent>(
        R"({"text":"hi","extraField":1,"_meta":{"vendor":{"a":true}}})", context);
    REQUIRE(text.has_value());
    REQUIRE(text->meta.has_value());
    CHECK(text->meta->text() == R"({"vendor":{"a":true}})");
    const auto out = encode(*text);
    CHECK_FALSE(out.contains("extraField"));
    CHECK(out["_meta"]["vendor"]["a"] == true);
}

TEST_CASE("encoder omits empty optionals and never emits null", "[schema][tolerance]") {
    schema::ToolCallUpdate update{};
    update.tool_call_id = schema::ToolCallId{"t"};
    const auto out = encode(update);
    CHECK(out.dump() == R"({"toolCallId":"t"})");
}

TEST_CASE("integer ranges are validated", "[schema][tolerance]") {
    DecodeContext context;
    auto ok = decode<schema::InitializeRequest>(R"({"protocolVersion":1})", context);
    REQUIRE(ok.has_value());
    CHECK(ok->protocol_version == 1);
    auto too_big = decode<schema::InitializeRequest>(R"({"protocolVersion":70000})", context);
    REQUIRE_FALSE(too_big.has_value());
    CHECK(too_big.error().data->text() == R"({"path":"/protocolVersion"})");
    auto negative = decode<schema::InitializeRequest>(R"({"protocolVersion":-1})", context);
    CHECK_FALSE(negative.has_value());
}

TEST_CASE("method descriptors carry the wire names", "[schema][methods]") {
    CHECK(schema::methods::agent::initialize.name == "initialize");
    CHECK(schema::methods::agent::session_prompt.name == "session/prompt");
    CHECK(schema::methods::agent::session_cancel.name == "session/cancel");
    CHECK(schema::methods::client::session_update.name == "session/update");
    CHECK(schema::methods::client::session_request_permission.name == "session/request_permission");
    CHECK(schema::methods::protocol::cancel_request.name == "$/cancel_request");
}
