// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#include "schema/codec_support.hpp"

namespace acp::schema::detail {

bool decode_value(const Json& json, McpCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "http", out.http, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "sse", out.sse, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const McpCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "http", value.http);
    write_optional(json, "sse", value.sse);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionDeleteCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionDeleteCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionSystemPromptModeCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "override", out.override, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionSystemPromptModeCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "override", value.override);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, Annotations& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "audience", out.audience, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "lastModified", out.last_modified, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "priority", out.priority, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const Annotations& value, Json& json) {
    json = Json::object();
    write_optional(json, "audience", value.audience);
    write_optional(json, "lastModified", value.last_modified);
    write_optional(json, "priority", value.priority);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, TextResourceContents& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "mimeType", out.mime_type, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_required(json, "text", out.text, d, FieldFlags{})) {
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

void encode_value(const TextResourceContents& value, Json& json) {
    json = Json::object();
    write_optional(json, "mimeType", value.mime_type);
    write_field(json, "text", value.text);
    write_field(json, "uri", value.uri);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ResourceLink& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "annotations", out.annotations, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "mimeType", out.mime_type, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "size", out.size, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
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

void encode_value(const ResourceLink& value, Json& json) {
    json = Json::object();
    write_optional(json, "annotations", value.annotations);
    write_optional(json, "description", value.description);
    write_optional(json, "mimeType", value.mime_type);
    write_field(json, "name", value.name);
    write_optional(json, "size", value.size);
    write_optional(json, "title", value.title);
    write_field(json, "uri", value.uri);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AgentMessageChunk& out, Decoder& d) {
    if (!decode_value(json, static_cast<ContentChunk&>(out), d)) {
        return false;
    }
    return true;
}

void encode_value(const AgentMessageChunk& value, Json& json) {
    encode_value(static_cast<const ContentChunk&>(value), json);
}

bool decode_value(const Json& json, AuthMethodTerminal& out, Decoder& d) {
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
    if (!read_optional(json, "args", out.args, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_optional(json, "env", out.env, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AuthMethodTerminal& value, Json& json) {
    json = Json::object();
    write_field(json, "id", value.id);
    write_field(json, "name", value.name);
    write_optional(json, "description", value.description);
    write_optional(json, "args", value.args);
    write_optional(json, "env", value.env);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, UnstructuredCommandInput& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "hint", out.hint, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const UnstructuredCommandInput& value, Json& json) {
    json = Json::object();
    write_field(json, "hint", value.hint);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, BooleanConfigOptionCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const BooleanConfigOptionCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CancelRequestNotification& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "requestId", out.request_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const CancelRequestNotification& value, Json& json) {
    json = Json::object();
    write_field(json, "requestId", value.request_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ClientSessionCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "compaction", out.compaction, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "configOptions", out.config_options, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "notices", out.notices, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ClientSessionCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "compaction", value.compaction);
    write_optional(json, "configOptions", value.config_options);
    write_optional(json, "notices", value.notices);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, FileSystemCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "readTextFile", out.read_text_file, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "writeTextFile", out.write_text_file, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const FileSystemCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "readTextFile", value.read_text_file);
    write_optional(json, "writeTextFile", value.write_text_file);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CloseSessionRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const CloseSessionRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CompleteElicitationNotification& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "elicitationId", out.elicitation_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const CompleteElicitationNotification& value, Json& json) {
    json = Json::object();
    write_field(json, "elicitationId", value.elicitation_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionConfigSelectOptions& out, Decoder& d) {
    {
        const auto mark = d.ctx.warning_count();
        std::vector<SessionConfigSelectOption> value{};
        if (decode_value(json, value, d)) {
            out.template emplace<std::vector<SessionConfigSelectOption>>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    {
        const auto mark = d.ctx.warning_count();
        std::vector<SessionConfigSelectGroup> value{};
        if (decode_value(json, value, d)) {
            out.template emplace<std::vector<SessionConfigSelectGroup>>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const SessionConfigSelectOptions& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, std::vector<SessionConfigSelectOption>>) {
                encode_value(alt, json);
            } else if constexpr (std::is_same_v<A, std::vector<SessionConfigSelectGroup>>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, ConfigOptionUpdate& out, Decoder& d) {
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

void encode_value(const ConfigOptionUpdate& value, Json& json) {
    json = Json::object();
    write_field(json, "configOptions", value.config_options);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ElicitationRequestScope& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "requestId", out.request_id, d, FieldFlags{})) {
        return false;
    }
    return true;
}

void encode_value(const ElicitationRequestScope& value, Json& json) {
    json = Json::object();
    write_field(json, "requestId", value.request_id);
}

bool decode_value(const Json& json, IntegerPropertySchema& out, Decoder& d) {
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

void encode_value(const IntegerPropertySchema& value, Json& json) {
    json = Json::object();
    write_optional(json, "title", value.title);
    write_optional(json, "description", value.description);
    write_optional(json, "minimum", value.minimum);
    write_optional(json, "maximum", value.maximum);
    write_optional(json, "default", value.default_value);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, TitledMultiSelectItems& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "anyOf", out.any_of, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const TitledMultiSelectItems& value, Json& json) {
    json = Json::object();
    write_field(json, "anyOf", value.any_of);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, StringPropertySchema& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "minLength", out.min_length, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "maxLength", out.max_length, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "pattern", out.pattern, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "format", out.format, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "default", out.default_value, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "enum", out.enum_values, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "oneOf", out.one_of, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const StringPropertySchema& value, Json& json) {
    json = Json::object();
    write_optional(json, "title", value.title);
    write_optional(json, "description", value.description);
    write_optional(json, "minLength", value.min_length);
    write_optional(json, "maxLength", value.max_length);
    write_optional(json, "pattern", value.pattern);
    write_optional(json, "format", value.format);
    write_optional(json, "default", value.default_value);
    write_optional(json, "enum", value.enum_values);
    write_optional(json, "oneOf", value.one_of);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ElicitationUrlMode& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "elicitationId", out.elicitation_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "url", out.url, d, FieldFlags{})) {
        return false;
    }
    if (!decode_value(json, out.scope, d)) {
        return false;
    }
    return true;
}

void encode_value(const ElicitationUrlMode& value, Json& json) {
    json = Json::object();
    write_field(json, "elicitationId", value.elicitation_id);
    write_field(json, "url", value.url);
    merge_into(json, value.scope);
}

bool decode_value(const Json& json, CreateElicitationResponseDecline& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const CreateElicitationResponseDecline& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, CreateElicitationResponseAction& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("action");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "accept") {
            ElicitationAcceptAction value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ElicitationAcceptAction>(std::move(value));
            return true;
        }
        if (tag == "decline") {
            CreateElicitationResponseDecline value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<CreateElicitationResponseDecline>(std::move(value));
            return true;
        }
        if (tag == "cancel") {
            CreateElicitationResponseCancel value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<CreateElicitationResponseCancel>(std::move(value));
            return true;
        }
        CreateElicitationResponseUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<CreateElicitationResponseUnknown>(std::move(unknown));
        return true;
    }
    const PathScope scope{d.ctx, "action"};
    return d.fail("discriminador ausente");
}

void encode_value(const CreateElicitationResponseAction& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, ElicitationAcceptAction>) {
                encode_value(alt, json);
                json["action"] = "accept";
            } else if constexpr (std::is_same_v<A, CreateElicitationResponseDecline>) {
                encode_value(alt, json);
                json["action"] = "decline";
            } else if constexpr (std::is_same_v<A, CreateElicitationResponseCancel>) {
                encode_value(alt, json);
                json["action"] = "cancel";
            } else if constexpr (std::is_same_v<A, CreateElicitationResponseUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, CreateTerminalResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "terminalId", out.terminal_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const CreateTerminalResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "terminalId", value.terminal_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, Diff& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "path", out.path, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "oldText", out.old_text, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_required(json, "newText", out.new_text, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const Diff& value, Json& json) {
    json = Json::object();
    write_field(json, "path", value.path);
    write_optional(json, "oldText", value.old_text);
    write_field(json, "newText", value.new_text);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, IdleStateUpdateCancelled& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const IdleStateUpdateCancelled& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, IdleStateUpdateNone& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const IdleStateUpdateNone& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, IdleStateUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!decode_value(json, out.stop_reason, d)) {
        return false;
    }
    return true;
}

void encode_value(const IdleStateUpdate& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
    merge_into(json, value.stop_reason);
}

bool decode_value(const Json& json, KillTerminalRequest& out, Decoder& d) {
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

void encode_value(const KillTerminalRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "terminalId", value.terminal_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ListSessionsResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessions", out.sessions, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "nextCursor", out.next_cursor, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ListSessionsResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "sessions", value.sessions);
    write_optional(json, "nextCursor", value.next_cursor);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, McpServer& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "http") {
            McpServerHttp value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<McpServerHttp>(std::move(value));
            return true;
        }
        if (tag == "sse") {
            McpServerSse value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<McpServerSse>(std::move(value));
            return true;
        }
    }
    {
        const auto mark = d.ctx.warning_count();
        McpServerStdio value{};
        if (decode_value(json, value, d)) {
            out.template emplace<McpServerStdio>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const McpServer& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, McpServerHttp>) {
                encode_value(alt, json);
                json["type"] = "http";
            } else if constexpr (std::is_same_v<A, McpServerSse>) {
                encode_value(alt, json);
                json["type"] = "sse";
            } else if constexpr (std::is_same_v<A, McpServerStdio>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, SessionModeState& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "currentModeId", out.current_mode_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "availableModes", out.available_modes, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionModeState& value, Json& json) {
    json = Json::object();
    write_field(json, "currentModeId", value.current_mode_id);
    write_field(json, "availableModes", value.available_modes);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, NewSessionRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "cwd", out.cwd, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "additionalDirectories", out.additional_directories, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_required(json, "mcpServers", out.mcp_servers, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_optional(json, "systemPrompt", out.system_prompt, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const NewSessionRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "cwd", value.cwd);
    write_optional(json, "additionalDirectories", value.additional_directories);
    write_field(json, "mcpServers", value.mcp_servers);
    write_optional(json, "systemPrompt", value.system_prompt);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PlanEntry& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "content", out.content, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "priority", out.priority, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "status", out.status, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PlanEntry& value, Json& json) {
    json = Json::object();
    write_field(json, "content", value.content);
    write_field(json, "priority", value.priority);
    write_field(json, "status", value.status);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PlanRemoved& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "planId", out.plan_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PlanRemoved& value, Json& json) {
    json = Json::object();
    write_field(json, "planId", value.plan_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PromptResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "stopReason", out.stop_reason, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PromptResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "stopReason", value.stop_reason);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ReleaseTerminalResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ReleaseTerminalResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionReference& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionReference& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ToolCallLocation& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "path", out.path, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "line", out.line, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ToolCallLocation& value, Json& json) {
    json = Json::object();
    write_field(json, "path", value.path);
    write_optional(json, "line", value.line);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, RequiresActionStateUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const RequiresActionStateUpdate& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionCancelCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionCancelCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionUpdateUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("sessionUpdate") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const SessionUpdateUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["sessionUpdate"] = value.tag;
}

bool decode_value(const Json& json, SubagentSessionCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "cancel", out.cancel, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SubagentSessionCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "cancel", value.cancel);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, UserMessageChunk& out, Decoder& d) {
    if (!decode_value(json, static_cast<ContentChunk&>(out), d)) {
        return false;
    }
    return true;
}

void encode_value(const UserMessageChunk& value, Json& json) {
    encode_value(static_cast<const ContentChunk&>(value), json);
}

bool decode_value(const Json& json, SetSessionConfigOptionRequestValueId& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "value", out.value, d, FieldFlags{})) {
        return false;
    }
    return true;
}

void encode_value(const SetSessionConfigOptionRequestValueId& value, Json& json) {
    json = Json::object();
    write_field(json, "value", value.value);
}

bool decode_value(const Json& json, SetSessionModeRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "modeId", out.mode_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SetSessionModeRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "modeId", value.mode_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, TerminalOutputResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "output", out.output, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "truncated", out.truncated, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "exitStatus", out.exit_status, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const TerminalOutputResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "output", value.output);
    write_field(json, "truncated", value.truncated);
    write_optional(json, "exitStatus", value.exit_status);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, WriteTextFileResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const WriteTextFileResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

} // namespace acp::schema::detail

ACP_SCHEMA_DEFINE_CODEC(acp::schema::AgentMessageChunk)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AuthCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AuthenticateRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AvailableCommandsUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CancelNotification)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CloseSessionRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CompactionSummaryChunk)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Content)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Cost)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateElicitationResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateElicitationResponseUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::DeleteSessionRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationFormModeScope)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationSchema)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationUrlMode)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::EnvVariable)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::HttpHeader)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdateMaxTokens)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdateStopReason)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::InitializeRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::KillTerminalResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::LoadSessionResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::McpCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::McpServerStdio)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::NewSessionRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::NoticeSeverity)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Plan)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanEntryStatus)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PromptResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ReleaseTerminalResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::RequestPermissionRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ResumeSessionRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SelectedPermissionOutcome)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionCloseCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigOptionKind)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigSelectOption)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionInfoUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionMode)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionResumeCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SetSessionConfigOptionRequestValue)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SetSessionModeResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::StringFormat)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SubagentSessionCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Terminal)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::TextContent)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ToolCallContent)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ToolCallUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::UsageUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::WriteTextFileRequest)
