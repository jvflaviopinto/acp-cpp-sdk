// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#include "schema/codec_support.hpp"

namespace acp::schema::detail {

bool decode_value(const Json& json, AgentAuthCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "logout", out.logout, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AgentAuthCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "logout", value.logout);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionCloseCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionCloseCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionSystemPromptOverrideCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionSystemPromptOverrideCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AgentCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "loadSession", out.load_session, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "promptCapabilities", out.prompt_capabilities, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "mcpCapabilities", out.mcp_capabilities, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "sessionCapabilities", out.session_capabilities, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "auth", out.auth, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AgentCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "loadSession", value.load_session);
    write_optional(json, "promptCapabilities", value.prompt_capabilities);
    write_optional(json, "mcpCapabilities", value.mcp_capabilities);
    write_optional(json, "sessionCapabilities", value.session_capabilities);
    write_optional(json, "auth", value.auth);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, BlobResourceContents& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "blob", out.blob, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "mimeType", out.mime_type, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_required(json, "uri", out.uri, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const BlobResourceContents& value, Json& json) {
    json = Json::object();
    write_field(json, "blob", value.blob);
    write_optional(json, "mimeType", value.mime_type);
    write_field(json, "uri", value.uri);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ImageContent& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "annotations", out.annotations, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_required(json, "data", out.data, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "mimeType", out.mime_type, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "uri", out.uri, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ImageContent& value, Json& json) {
    json = Json::object();
    write_optional(json, "annotations", value.annotations);
    write_field(json, "data", value.data);
    write_field(json, "mimeType", value.mime_type);
    write_optional(json, "uri", value.uri);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ContentChunk& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "content", out.content, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "messageId", out.message_id, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ContentChunk& value, Json& json) {
    json = Json::object();
    write_field(json, "content", value.content);
    write_optional(json, "messageId", value.message_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AuthMethodAgent& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "id", out.id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AuthMethodAgent& value, Json& json) {
    json = Json::object();
    write_field(json, "id", value.id);
    write_field(json, "name", value.name);
    write_optional(json, "description", value.description);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AuthenticateResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AuthenticateResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AvailableCommandsUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "availableCommands", out.available_commands, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AvailableCommandsUpdate& value, Json& json) {
    json = Json::object();
    write_field(json, "availableCommands", value.available_commands);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, RequestId& out, Decoder& d) {
    if (json.is_number_integer()) {
        std::int64_t value{};
        if (!decode_value(json, value, d)) {
            return false;
        }
        out.template emplace<std::int64_t>(std::move(value));
        return true;
    }
    if (json.is_null()) {
        std::nullptr_t value{};
        if (!decode_value(json, value, d)) {
            return false;
        }
        out.template emplace<std::nullptr_t>(std::move(value));
        return true;
    }
    if (json.is_string()) {
        std::string value{};
        if (!decode_value(json, value, d)) {
            return false;
        }
        out.template emplace<std::string>(std::move(value));
        return true;
    }
    return d.fail("tipo JSON não corresponde a nenhuma alternativa");
}

void encode_value(const RequestId& value, Json& json) {
    std::visit([&json](const auto& alt) { encode_value(alt, json); }, value);
}

bool decode_value(const Json& json, SessionConfigOptionsCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "boolean", out.boolean, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionConfigOptionsCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "boolean", value.boolean);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ElicitationCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "form", out.form, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "url", out.url, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ElicitationCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "form", value.form);
    write_optional(json, "url", value.url);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ClientCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "fs", out.fs, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "terminal", out.terminal, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "session", out.session, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "subagents", out.subagents, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "plan", out.plan, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "auth", out.auth, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "elicitation", out.elicitation, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ClientCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "fs", value.fs);
    write_optional(json, "terminal", value.terminal);
    write_optional(json, "session", value.session);
    write_optional(json, "subagents", value.subagents);
    write_optional(json, "plan", value.plan);
    write_optional(json, "auth", value.auth);
    write_optional(json, "elicitation", value.elicitation);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CompactionUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "compactionId", out.compaction_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "status", out.status, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "summary", out.summary, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "error", out.error, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const CompactionUpdate& value, Json& json) {
    json = Json::object();
    write_field(json, "compactionId", value.compaction_id);
    write_field(json, "status", value.status);
    write_optional(json, "summary", value.summary);
    write_optional(json, "error", value.error);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionConfigSelectGroup& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "group", out.group, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "options", out.options, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionConfigSelectGroup& value, Json& json) {
    json = Json::object();
    write_field(json, "group", value.group);
    write_field(json, "name", value.name);
    write_field(json, "options", value.options);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionConfigOption& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "id", out.id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "category", out.category, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_embedded_optional(json, "type", out.kind, d, FieldFlags{.default_on_error = false})) {
        return false;
    }
    return true;
}

void encode_value(const SessionConfigOption& value, Json& json) {
    json = Json::object();
    write_field(json, "id", value.id);
    write_field(json, "name", value.name);
    write_optional(json, "description", value.description);
    write_optional(json, "category", value.category);
    write_optional(json, "_meta", value.meta);
    if (value.kind.has_value()) {
        merge_into(json, value.kind.value());
    }
}

bool decode_value(const Json& json, CreateElicitationRequestUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("mode") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const CreateElicitationRequestUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["mode"] = value.tag;
}

bool decode_value(const Json& json, ElicitationPropertySchemaUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("type") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const ElicitationPropertySchemaUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["type"] = value.tag;
}

bool decode_value(const Json& json, EnumOption& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "const", out.const_value, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "title", out.title, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const EnumOption& value, Json& json) {
    json = Json::object();
    write_field(json, "const", value.const_value);
    write_field(json, "title", value.title);
    write_optional(json, "description", value.description);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, NumberPropertySchema& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "minimum", out.minimum, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "maximum", out.maximum, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "default", out.default_value, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const NumberPropertySchema& value, Json& json) {
    json = Json::object();
    write_optional(json, "title", value.title);
    write_optional(json, "description", value.description);
    write_optional(json, "minimum", value.minimum);
    write_optional(json, "maximum", value.maximum);
    write_optional(json, "default", value.default_value);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ElicitationFormMode& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "requestedSchema", out.requested_schema, d, FieldFlags{})) {
        return false;
    }
    if (!decode_value(json, out.scope, d)) {
        return false;
    }
    return true;
}

void encode_value(const ElicitationFormMode& value, Json& json) {
    json = Json::object();
    write_field(json, "requestedSchema", value.requested_schema);
    merge_into(json, value.scope);
}

bool decode_value(const Json& json, CreateElicitationResponseCancel& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const CreateElicitationResponseCancel& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, ElicitationAcceptAction& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "content", out.content, d, FieldFlags{})) {
        return false;
    }
    return true;
}

void encode_value(const ElicitationAcceptAction& value, Json& json) {
    json = Json::object();
    write_optional(json, "content", value.content);
}

bool decode_value(const Json& json, CreateTerminalRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "command", out.command, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "args", out.args, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_optional(json, "env", out.env, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_optional(json, "cwd", out.cwd, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "outputByteLimit", out.output_byte_limit, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const CreateTerminalRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "command", value.command);
    write_optional(json, "args", value.args);
    write_optional(json, "env", value.env);
    write_optional(json, "cwd", value.cwd);
    write_optional(json, "outputByteLimit", value.output_byte_limit);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, DeleteSessionResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const DeleteSessionResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, HttpHeader& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "value", out.value, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const HttpHeader& value, Json& json) {
    json = Json::object();
    write_field(json, "name", value.name);
    write_field(json, "value", value.value);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, IdleStateUpdateMaxTurnRequests& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const IdleStateUpdateMaxTurnRequests& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, IdleStateUpdateStopReason& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("stopReason");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "end_turn") {
            IdleStateUpdateEndTurn value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<IdleStateUpdateEndTurn>(std::move(value));
            return true;
        }
        if (tag == "max_tokens") {
            IdleStateUpdateMaxTokens value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<IdleStateUpdateMaxTokens>(std::move(value));
            return true;
        }
        if (tag == "max_turn_requests") {
            IdleStateUpdateMaxTurnRequests value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<IdleStateUpdateMaxTurnRequests>(std::move(value));
            return true;
        }
        if (tag == "refusal") {
            IdleStateUpdateRefusal value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<IdleStateUpdateRefusal>(std::move(value));
            return true;
        }
        if (tag == "cancelled") {
            IdleStateUpdateCancelled value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<IdleStateUpdateCancelled>(std::move(value));
            return true;
        }
        if (tag == "error") {
            ErrorStopReason value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ErrorStopReason>(std::move(value));
            return true;
        }
        IdleStateUpdateUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<IdleStateUpdateUnknown>(std::move(unknown));
        return true;
    }
    {
        const auto mark = d.ctx.warning_count();
        IdleStateUpdateNone value{};
        if (decode_value(json, value, d)) {
            out.template emplace<IdleStateUpdateNone>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const IdleStateUpdateStopReason& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, IdleStateUpdateEndTurn>) {
                encode_value(alt, json);
                json["stopReason"] = "end_turn";
            } else if constexpr (std::is_same_v<A, IdleStateUpdateMaxTokens>) {
                encode_value(alt, json);
                json["stopReason"] = "max_tokens";
            } else if constexpr (std::is_same_v<A, IdleStateUpdateMaxTurnRequests>) {
                encode_value(alt, json);
                json["stopReason"] = "max_turn_requests";
            } else if constexpr (std::is_same_v<A, IdleStateUpdateRefusal>) {
                encode_value(alt, json);
                json["stopReason"] = "refusal";
            } else if constexpr (std::is_same_v<A, IdleStateUpdateCancelled>) {
                encode_value(alt, json);
                json["stopReason"] = "cancelled";
            } else if constexpr (std::is_same_v<A, ErrorStopReason>) {
                encode_value(alt, json);
                json["stopReason"] = "error";
            } else if constexpr (std::is_same_v<A, IdleStateUpdateNone>) {
                encode_value(alt, json);
            } else if constexpr (std::is_same_v<A, IdleStateUpdateUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, InitializeResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "protocolVersion", out.protocol_version, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "agentCapabilities", out.agent_capabilities, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "authMethods", out.auth_methods, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "agentInfo", out.agent_info, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const InitializeResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "protocolVersion", value.protocol_version);
    write_optional(json, "agentCapabilities", value.agent_capabilities);
    write_optional(json, "authMethods", value.auth_methods);
    write_optional(json, "agentInfo", value.agent_info);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionInfo& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "cwd", out.cwd, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "additionalDirectories", out.additional_directories, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "updatedAt", out.updated_at, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionInfo& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "cwd", value.cwd);
    write_optional(json, "additionalDirectories", value.additional_directories);
    write_optional(json, "title", value.title);
    write_optional(json, "updatedAt", value.updated_at);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, McpServerStdio& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "command", out.command, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "args", out.args, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_required(json, "env", out.env, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const McpServerStdio& value, Json& json) {
    json = Json::object();
    write_field(json, "name", value.name);
    write_field(json, "command", value.command);
    write_field(json, "args", value.args);
    write_field(json, "env", value.env);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionMode& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "id", out.id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionMode& value, Json& json) {
    json = Json::object();
    write_field(json, "id", value.id);
    write_field(json, "name", value.name);
    write_optional(json, "description", value.description);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, LogoutResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const LogoutResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PermissionOption& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "optionId", out.option_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "kind", out.kind, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PermissionOption& value, Json& json) {
    json = Json::object();
    write_field(json, "optionId", value.option_id);
    write_field(json, "name", value.name);
    write_field(json, "kind", value.kind);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PlanMarkdown& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "planId", out.plan_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "content", out.content, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "path", out.path, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PlanMarkdown& value, Json& json) {
    json = Json::object();
    write_field(json, "planId", value.plan_id);
    write_field(json, "content", value.content);
    write_optional(json, "path", value.path);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PromptRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "prompt", out.prompt, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PromptRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "prompt", value.prompt);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ReleaseTerminalRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "terminalId", out.terminal_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ReleaseTerminalRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "terminalId", value.terminal_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, RequestPermissionOutcome& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("outcome");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "cancelled") {
            RequestPermissionOutcomeCancelled value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<RequestPermissionOutcomeCancelled>(std::move(value));
            return true;
        }
        if (tag == "selected") {
            SelectedPermissionOutcome value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SelectedPermissionOutcome>(std::move(value));
            return true;
        }
        const PathScope scope{d.ctx, "outcome"};
        return d.fail("valor de discriminador desconhecido");
    }
    const PathScope scope{d.ctx, "outcome"};
    return d.fail("discriminador ausente");
}

void encode_value(const RequestPermissionOutcome& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, RequestPermissionOutcomeCancelled>) {
                encode_value(alt, json);
                json["outcome"] = "cancelled";
            } else if constexpr (std::is_same_v<A, SelectedPermissionOutcome>) {
                encode_value(alt, json);
                json["outcome"] = "selected";
            }
        },
        value);
}

bool decode_value(const Json& json, ToolCallContent& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "content") {
            Content value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<Content>(std::move(value));
            return true;
        }
        if (tag == "diff") {
            Diff value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<Diff>(std::move(value));
            return true;
        }
        if (tag == "terminal") {
            Terminal value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<Terminal>(std::move(value));
            return true;
        }
        if (tag == "session") {
            SessionReference value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SessionReference>(std::move(value));
            return true;
        }
        ToolCallContentUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<ToolCallContentUnknown>(std::move(unknown));
        return true;
    }
    const PathScope scope{d.ctx, "type"};
    return d.fail("discriminador ausente");
}

void encode_value(const ToolCallContent& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, Content>) {
                encode_value(alt, json);
                json["type"] = "content";
            } else if constexpr (std::is_same_v<A, Diff>) {
                encode_value(alt, json);
                json["type"] = "diff";
            } else if constexpr (std::is_same_v<A, Terminal>) {
                encode_value(alt, json);
                json["type"] = "terminal";
            } else if constexpr (std::is_same_v<A, SessionReference>) {
                encode_value(alt, json);
                json["type"] = "session";
            } else if constexpr (std::is_same_v<A, ToolCallContentUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, RequestPermissionResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "outcome", out.outcome, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const RequestPermissionResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "outcome", value.outcome);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, RunningStateUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const RunningStateUpdate& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionMessageChunk& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "messageId", out.message_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "content", out.content, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionMessageChunk& value, Json& json) {
    json = Json::object();
    write_field(json, "messageId", value.message_id);
    write_field(json, "content", value.content);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, StateUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("state");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "running") {
            RunningStateUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<RunningStateUpdate>(std::move(value));
            return true;
        }
        if (tag == "idle") {
            IdleStateUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<IdleStateUpdate>(std::move(value));
            return true;
        }
        if (tag == "requires_action") {
            RequiresActionStateUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<RequiresActionStateUpdate>(std::move(value));
            return true;
        }
        if (tag == "unknown") {
            UnknownStateUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<UnknownStateUpdate>(std::move(value));
            return true;
        }
        StateUpdateUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<StateUpdateUnknown>(std::move(unknown));
        return true;
    }
    const PathScope scope{d.ctx, "state"};
    return d.fail("discriminador ausente");
}

void encode_value(const StateUpdate& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, RunningStateUpdate>) {
                encode_value(alt, json);
                json["state"] = "running";
            } else if constexpr (std::is_same_v<A, IdleStateUpdate>) {
                encode_value(alt, json);
                json["state"] = "idle";
            } else if constexpr (std::is_same_v<A, RequiresActionStateUpdate>) {
                encode_value(alt, json);
                json["state"] = "requires_action";
            } else if constexpr (std::is_same_v<A, UnknownStateUpdate>) {
                encode_value(alt, json);
                json["state"] = "unknown";
            } else if constexpr (std::is_same_v<A, StateUpdateUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, UsageUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "used", out.used, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "size", out.size, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "cost", out.cost, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const UsageUpdate& value, Json& json) {
    json = Json::object();
    write_field(json, "used", value.used);
    write_field(json, "size", value.size);
    write_optional(json, "cost", value.cost);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SetSessionConfigOptionRequestBoolean& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "value", out.value, d, FieldFlags{})) {
        return false;
    }
    return true;
}

void encode_value(const SetSessionConfigOptionRequestBoolean& value, Json& json) {
    json = Json::object();
    write_field(json, "value", value.value);
}

bool decode_value(const Json& json, SetSessionConfigOptionResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "configOptions", out.config_options, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SetSessionConfigOptionResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "configOptions", value.config_options);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, TerminalOutputRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "terminalId", out.terminal_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const TerminalOutputRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "terminalId", value.terminal_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, WriteTextFileRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "path", out.path, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "content", out.content, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const WriteTextFileRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "path", value.path);
    write_field(json, "content", value.content);
    write_optional(json, "_meta", value.meta);
}

} // namespace acp::schema::detail

ACP_SCHEMA_DEFINE_CODEC(acp::schema::AgentCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AudioContent)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AuthMethodTerminal)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AvailableCommandInput)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::BooleanPropertySchema)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ClientSessionCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CompactionStatus)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ConfigOptionUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ContentChunk)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateElicitationRequestUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateElicitationResponseDecline)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CurrentModeUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationAcceptAction)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationFormMode)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationRequestScope)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationUrlCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::EnumOption)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::FileSystemCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdateEndTurn)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdateRefusal)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Implementation)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::KillTerminalRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::LoadSessionRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::LogoutResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::McpServerSse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::MultiSelectPropertySchema)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::NoticeCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PermissionOptionKind)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanEntryPriority)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanRemoved)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PromptRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ReleaseTerminalRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::RequestPermissionOutcomeCancelled)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ResourceLink)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::RunningStateUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigOptionCategory)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigSelectGroup)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionInfo)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionMessageChunk)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionReference)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionSystemPromptOverrideCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SetSessionConfigOptionRequestBoolean)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SetSessionModeRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::StopReason)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SubagentCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SystemPromptMode)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::TerminalOutputResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ToolCall)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ToolCallStatus)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::UnstructuredCommandInput)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::WaitForTerminalExitResponse)
