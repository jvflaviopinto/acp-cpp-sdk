#include "rpc/envelope.hpp"

#include "acp/rpc/method.hpp"

#include <limits>
#include <utility>

namespace acp::rpc::detail {

namespace {

enum class IdState { absent, valid, null, invalid };

IdState read_id(const Json& message, std::optional<RequestId>& out) {
    const auto it = message.find("id");
    if (it == message.end()) {
        return IdState::absent;
    }
    const Json& id = *it;
    if (id.is_null()) {
        return IdState::null;
    }
    if (id.is_string()) {
        out.emplace(id.get<std::string>());
        return IdState::valid;
    }
    if (id.is_number_unsigned()) {
        const auto value = id.get<std::uint64_t>();
        if (value > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
            return IdState::invalid;
        }
        out.emplace(static_cast<std::int64_t>(value));
        return IdState::valid;
    }
    if (id.is_number_integer()) {
        out.emplace(id.get<std::int64_t>());
        return IdState::valid;
    }
    return IdState::invalid; // fracionário, booleano, objeto ou array
}

Envelope invalid(std::int64_t code, std::string reason, std::optional<RequestId> id = {}) {
    Envelope env;
    env.kind = Envelope::Kind::invalid;
    env.code = code;
    env.reason = std::move(reason);
    env.id = std::move(id);
    return env;
}

std::optional<ErrorObject> read_error(const Json& error) {
    if (!error.is_object()) {
        return std::nullopt;
    }
    const auto code = error.find("code");
    const auto message = error.find("message");
    if (code == error.end() || !code->is_number_integer() || message == error.end()
        || !message->is_string()) {
        return std::nullopt;
    }
    if (code->is_number_unsigned()
        && code->get<std::uint64_t>()
               > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
        return std::nullopt;
    }
    ErrorObject out{.code = code->get<std::int64_t>(),
                    .message = message->get<std::string>(),
                    .data = std::nullopt};
    if (const auto data = error.find("data"); data != error.end()) {
        out.data = *data;
    }
    return out;
}

std::string line(const Json& message) {
    auto text = core::detail::dump_json(message);
    text += '\n';
    return text;
}

} // namespace

Envelope parse_envelope(std::string_view frame, std::size_t max_depth) {
    if (core::detail::json_nesting_depth(frame, max_depth) > max_depth) {
        return invalid(error_code::invalid_request, "aninhamento JSON excede o limite");
    }
    Json message = Json::parse(frame.begin(), frame.end(), nullptr, /*allow_exceptions=*/false);
    if (message.is_discarded()) {
        auto env = invalid(error_code::parse_error, "linha não é JSON");
        env.parse_error = true;
        return env;
    }
    if (message.is_array()) {
        return invalid(error_code::invalid_request, "batch não suportado");
    }
    if (!message.is_object()) {
        return invalid(error_code::invalid_request, "mensagem não é objeto");
    }

    std::optional<RequestId> id;
    const IdState id_state = read_id(message, id);
    const bool has_method = message.contains("method");
    const bool has_result = message.contains("result");
    const bool has_error = message.contains("error");

    const auto version = message.find("jsonrpc");
    if (version == message.end() || !version->is_string() || version->get<std::string>() != "2.0") {
        auto env = invalid(error_code::invalid_request, "jsonrpc deve ser \"2.0\"", id);
        env.response_like = !has_method && (has_result || has_error);
        return env;
    }
    if (id_state == IdState::invalid) {
        return invalid(error_code::invalid_request, "id inválido");
    }

    if (has_method) {
        const Json& method = message["method"];
        if (!method.is_string() || has_result || has_error) {
            return invalid(error_code::invalid_request, "requisição malformada", id);
        }
        if (id_state == IdState::null) {
            return invalid(error_code::invalid_request, "id nulo em requisição");
        }
        Envelope env;
        env.kind =
            id_state == IdState::valid ? Envelope::Kind::request : Envelope::Kind::notification;
        env.id = std::move(id);
        env.method = method.get<std::string>();
        const auto params = message.find("params");
        if (params == message.end()) {
            env.params = Json::object();
        } else if (params->is_object()) {
            env.params = std::move(*params);
        } else {
            env.params = Json::object();
            env.params_invalid = true;
        }
        return env;
    }

    if (id_state == IdState::absent || has_result == has_error) {
        auto env =
            invalid(error_code::invalid_request, "mensagem não é requisição nem resposta", id);
        env.response_like = has_result || has_error;
        return env;
    }
    Envelope env;
    env.kind = Envelope::Kind::response;
    env.id = std::move(id);
    env.null_id = id_state == IdState::null;
    if (has_result) {
        if (env.null_id) {
            return invalid(error_code::invalid_request, "id nulo em resposta de sucesso");
        }
        env.result = std::move(message["result"]);
        return env;
    }
    env.error = read_error(message["error"]);
    if (!env.error) {
        auto bad = invalid(error_code::invalid_request, "objeto de erro malformado", env.id);
        bad.response_like = true;
        return bad;
    }
    return env;
}

Json id_to_json(const RequestId& id) {
    if (auto value = id.integer()) {
        return Json(*value);
    }
    return Json(*id.string());
}

std::string encode_request(std::int64_t id, std::string_view method, const Json& params) {
    Json message = Json::object();
    message["jsonrpc"] = "2.0";
    message["id"] = id;
    message["method"] = method;
    message["params"] = params;
    return line(message);
}

std::string encode_notification(std::string_view method, const Json& params) {
    Json message = Json::object();
    message["jsonrpc"] = "2.0";
    message["method"] = method;
    message["params"] = params;
    return line(message);
}

std::string encode_result(const RequestId& id, const Json& result) {
    Json message = Json::object();
    message["jsonrpc"] = "2.0";
    message["id"] = id_to_json(id);
    message["result"] = result;
    return line(message);
}

std::string encode_error(const RequestId* id, std::int64_t code, std::string_view message,
                         const std::optional<Json>& data) {
    Json error = Json::object();
    error["code"] = code;
    error["message"] = message;
    if (data) {
        error["data"] = *data;
    }
    Json out = Json::object();
    out["jsonrpc"] = "2.0";
    out["id"] = id != nullptr ? id_to_json(*id) : Json(nullptr);
    out["error"] = std::move(error);
    return line(out);
}

std::string_view standard_message(std::int64_t code) noexcept {
    switch (code) {
    case error_code::parse_error:
        return "Parse error";
    case error_code::invalid_request:
        return "Invalid Request";
    case error_code::method_not_found:
        return "Method not found";
    case error_code::invalid_params:
        return "Invalid params";
    case error_code::internal_error:
        return "Internal error";
    case error_code::request_cancelled:
        return "Request cancelled";
    default:
        return "Error";
    }
}

} // namespace acp::rpc::detail
