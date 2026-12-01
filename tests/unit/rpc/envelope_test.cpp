// AT-4: perfil JSON-RPC da seção 5.3 sobre envelopes de fixture.

#include "rpc/envelope.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>

using acp::rpc::RequestId;
using acp::rpc::detail::Envelope;
using acp::rpc::detail::parse_envelope;
using Kind = Envelope::Kind;

namespace {

Envelope parse(const std::string& text) {
    return parse_envelope(text, 128);
}

} // namespace

TEST_CASE("integer and string ids are distinct", "[rpc][envelope]") {
    const auto integer = parse(R"({"jsonrpc":"2.0","id":7,"method":"m"})");
    REQUIRE(integer.kind == Kind::request);
    CHECK(integer.id == RequestId{7});

    const auto text = parse(R"({"jsonrpc":"2.0","id":"7","method":"m"})");
    REQUIRE(text.kind == Kind::request);
    CHECK(text.id == RequestId{std::string{"7"}});
    CHECK(integer.id != text.id);
}

TEST_CASE("fractional and out of range ids are invalid", "[rpc][envelope]") {
    for (const char* text : {R"({"jsonrpc":"2.0","id":1.5,"method":"m"})",
                             R"({"jsonrpc":"2.0","id":7.0,"method":"m"})",
                             R"({"jsonrpc":"2.0","id":9223372036854775808,"method":"m"})",
                             R"({"jsonrpc":"2.0","id":true,"method":"m"})",
                             R"({"jsonrpc":"2.0","id":{},"result":1})"}) {
        const auto env = parse(text);
        CHECK(env.kind == Kind::invalid);
        CHECK(env.code == -32600);
        CHECK_FALSE(env.id.has_value());
    }
    const auto max = parse(R"({"jsonrpc":"2.0","id":9223372036854775807,"method":"m"})");
    CHECK(max.kind == Kind::request);
    const auto negative = parse(R"({"jsonrpc":"2.0","id":-5,"method":"m"})");
    CHECK(negative.id == RequestId{-5});
}

TEST_CASE("null id is accepted only in error responses", "[rpc][envelope]") {
    const auto error =
        parse(R"({"jsonrpc":"2.0","id":null,"error":{"code":-32700,"message":"x"}})");
    REQUIRE(error.kind == Kind::response);
    CHECK(error.null_id);
    CHECK(error.error->code == -32700);

    CHECK(parse(R"({"jsonrpc":"2.0","id":null,"result":1})").kind == Kind::invalid);
    CHECK(parse(R"({"jsonrpc":"2.0","id":null,"method":"m"})").kind == Kind::invalid);
}

TEST_CASE("batches receive a single invalid request", "[rpc][envelope]") {
    const auto env = parse(R"([{"jsonrpc":"2.0","id":1,"method":"m"}])");
    CHECK(env.kind == Kind::invalid);
    CHECK(env.code == -32600);
    CHECK_FALSE(env.id.has_value());
}

TEST_CASE("result together with error is invalid", "[rpc][envelope]") {
    const auto env =
        parse(R"({"jsonrpc":"2.0","id":3,"result":1,"error":{"code":1,"message":"x"}})");
    CHECK(env.kind == Kind::invalid);
    CHECK(env.response_like);
    CHECK(env.id == RequestId{3});
    CHECK(parse(R"({"jsonrpc":"2.0","id":3})").kind == Kind::invalid);
}

TEST_CASE("missing or wrong jsonrpc is invalid", "[rpc][envelope]") {
    const auto missing = parse(R"({"id":1,"method":"m"})");
    CHECK(missing.kind == Kind::invalid);
    CHECK(missing.code == -32600);
    CHECK(missing.id == RequestId{1});
    CHECK(parse(R"({"jsonrpc":"1.0","id":1,"method":"m"})").kind == Kind::invalid);
    CHECK(parse(R"({"jsonrpc":2.0,"id":1,"method":"m"})").kind == Kind::invalid);
}

TEST_CASE("classification follows method and id", "[rpc][envelope]") {
    CHECK(parse(R"({"jsonrpc":"2.0","method":"n"})").kind == Kind::notification);
    CHECK(parse(R"({"jsonrpc":"2.0","id":1,"result":null})").kind == Kind::response);
    CHECK(parse(R"({"jsonrpc":"2.0","method":1})").kind == Kind::invalid);
    CHECK(parse(R"({"jsonrpc":"2.0","id":1,"method":"m","result":1})").kind == Kind::invalid);
    CHECK(parse(R"("text")").kind == Kind::invalid);
}

TEST_CASE("params default to an object and arrays are flagged", "[rpc][envelope]") {
    const auto absent = parse(R"({"jsonrpc":"2.0","id":1,"method":"m"})");
    CHECK(absent.params.is_object());
    CHECK_FALSE(absent.params_invalid);
    const auto array = parse(R"({"jsonrpc":"2.0","id":1,"method":"m","params":[1]})");
    CHECK(array.kind == Kind::request);
    CHECK(array.params_invalid);
}

TEST_CASE("non JSON is a parse error and deep JSON is invalid", "[rpc][envelope]") {
    const auto stray = parse("hello from the agent");
    CHECK(stray.kind == Kind::invalid);
    CHECK(stray.parse_error);
    CHECK(stray.code == -32700);

    const std::string deep = R"({"jsonrpc":"2.0","method":"m","params":)" + std::string(200, '[')
                             + std::string(200, ']') + "}";
    const auto env = parse(deep);
    CHECK(env.kind == Kind::invalid);
    CHECK_FALSE(env.parse_error);
    CHECK(env.code == -32600);
}

TEST_CASE("malformed error objects are invalid responses", "[rpc][envelope]") {
    const auto env = parse(R"({"jsonrpc":"2.0","id":4,"error":{"code":"x","message":"m"}})");
    CHECK(env.kind == Kind::invalid);
    CHECK(env.response_like);
    CHECK(env.id == RequestId{4});
}

TEST_CASE("encoders emit one compact line", "[rpc][envelope]") {
    using acp::rpc::detail::Json;
    const auto request = acp::rpc::detail::encode_request(1, "m", Json::object());
    CHECK(request == "{\"id\":1,\"jsonrpc\":\"2.0\",\"method\":\"m\",\"params\":{}}\n");
    const RequestId id{std::string{"a"}};
    CHECK(acp::rpc::detail::encode_error(&id, -32601, "Method not found", std::nullopt)
          == "{\"error\":{\"code\":-32601,\"message\":\"Method not found\"},\"id\":\"a\","
             "\"jsonrpc\":\"2.0\"}\n");
    CHECK(acp::rpc::detail::encode_error(nullptr, -32700, "Parse error", std::nullopt)
              .find("\"id\":null")
          != std::string::npos);
    const auto multiline = acp::rpc::detail::encode_result(RequestId{2}, Json("a\nb"));
    CHECK(multiline.find('\n') == multiline.size() - 1);
}
