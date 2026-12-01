// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#include "schema/codec_support.hpp"

namespace acp::schema::detail {

bool decode_value(const Json& json, PromptCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "image", out.image, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "audio", out.audio, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "embeddedContext", out.embedded_context, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PromptCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "image", value.image);
    write_optional(json, "audio", value.audio);
    write_optional(json, "embeddedContext", value.embedded_context);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionListCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionListCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionSystemPromptCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "mode", out.mode, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionSystemPromptCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "mode", value.mode);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AudioContent& out, Decoder& d) {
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
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AudioContent& value, Json& json) {
    json = Json::object();
    write_optional(json, "annotations", value.annotations);
    write_field(json, "data", value.data);
    write_field(json, "mimeType", value.mime_type);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, EmbeddedResourceResource& out, Decoder& d) {
    {
        const auto mark = d.ctx.warning_count();
        TextResourceContents value{};
        if (decode_value(json, value, d)) {
            out.template emplace<TextResourceContents>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    {
        const auto mark = d.ctx.warning_count();
        BlobResourceContents value{};
        if (decode_value(json, value, d)) {
            out.template emplace<BlobResourceContents>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const EmbeddedResourceResource& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, TextResourceContents>) {
                encode_value(alt, json);
            } else if constexpr (std::is_same_v<A, BlobResourceContents>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, TextContent& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "annotations", out.annotations, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_required(json, "text", out.text, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const TextContent& value, Json& json) {
    json = Json::object();
    write_optional(json, "annotations", value.annotations);
    write_field(json, "text", value.text);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AgentThoughtChunk& out, Decoder& d) {
    if (!decode_value(json, static_cast<ContentChunk&>(out), d)) {
        return false;
    }
    return true;
}

void encode_value(const AgentThoughtChunk& value, Json& json) {
    encode_value(static_cast<const ContentChunk&>(value), json);
}

bool decode_value(const Json& json, AuthMethod& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "terminal") {
            AuthMethodTerminal value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<AuthMethodTerminal>(std::move(value));
            return true;
        }
    }
    {
        const auto mark = d.ctx.warning_count();
        AuthMethodAgent value{};
        if (decode_value(json, value, d)) {
            out.template emplace<AuthMethodAgent>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const AuthMethod& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, AuthMethodTerminal>) {
                encode_value(alt, json);
                json["type"] = "terminal";
            } else if constexpr (std::is_same_v<A, AuthMethodAgent>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, AvailableCommandInput& out, Decoder& d) {
    {
        const auto mark = d.ctx.warning_count();
        UnstructuredCommandInput value{};
        if (decode_value(json, value, d)) {
            out.template emplace<UnstructuredCommandInput>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const AvailableCommandInput& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, UnstructuredCommandInput>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, BooleanPropertySchema& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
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

void encode_value(const BooleanPropertySchema& value, Json& json) {
    json = Json::object();
    write_optional(json, "title", value.title);
    write_optional(json, "description", value.description);
    write_optional(json, "default", value.default_value);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CompactionCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const CompactionCapabilities& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, ElicitationFormCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ElicitationFormCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PlanCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PlanCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CloseSessionResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const CloseSessionResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionConfigBoolean& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "currentValue", out.current_value, d, FieldFlags{})) {
        return false;
    }
    return true;
}

void encode_value(const SessionConfigBoolean& value, Json& json) {
    json = Json::object();
    write_field(json, "currentValue", value.current_value);
}

bool decode_value(const Json& json, SessionConfigSelect& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "currentValue", out.current_value, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "options", out.options, d, FieldFlags{})) {
        return false;
    }
    return true;
}

void encode_value(const SessionConfigSelect& value, Json& json) {
    json = Json::object();
    write_field(json, "currentValue", value.current_value);
    write_field(json, "options", value.options);
}

bool decode_value(const Json& json, Content& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "content", out.content, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const Content& value, Json& json) {
    json = Json::object();
    write_field(json, "content", value.content);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ElicitationSessionScope& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "toolCallId", out.tool_call_id, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ElicitationSessionScope& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_optional(json, "toolCallId", value.tool_call_id);
}

bool decode_value(const Json& json, MultiSelectItemsUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("type") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const MultiSelectItemsUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["type"] = value.tag;
}

bool decode_value(const Json& json, MultiSelectItems& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "string") {
            StringMultiSelectItems value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<StringMultiSelectItems>(std::move(value));
            return true;
        }
        MultiSelectItemsUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<MultiSelectItemsUnknown>(std::move(unknown));
        return true;
    }
    {
        const auto mark = d.ctx.warning_count();
        TitledMultiSelectItems value{};
        if (decode_value(json, value, d)) {
            out.template emplace<TitledMultiSelectItems>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const MultiSelectItems& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, StringMultiSelectItems>) {
                encode_value(alt, json);
                json["type"] = "string";
            } else if constexpr (std::is_same_v<A, TitledMultiSelectItems>) {
                encode_value(alt, json);
            } else if constexpr (std::is_same_v<A, MultiSelectItemsUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, ElicitationPropertySchema& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "string") {
            StringPropertySchema value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<StringPropertySchema>(std::move(value));
            return true;
        }
        if (tag == "number") {
            NumberPropertySchema value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<NumberPropertySchema>(std::move(value));
            return true;
        }
        if (tag == "integer") {
            IntegerPropertySchema value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<IntegerPropertySchema>(std::move(value));
            return true;
        }
        if (tag == "boolean") {
            BooleanPropertySchema value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<BooleanPropertySchema>(std::move(value));
            return true;
        }
        if (tag == "array") {
            MultiSelectPropertySchema value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<MultiSelectPropertySchema>(std::move(value));
            return true;
        }
        ElicitationPropertySchemaUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<ElicitationPropertySchemaUnknown>(std::move(unknown));
        return true;
    }
    const PathScope scope{d.ctx, "type"};
    return d.fail("discriminador ausente");
}

void encode_value(const ElicitationPropertySchema& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, StringPropertySchema>) {
                encode_value(alt, json);
                json["type"] = "string";
            } else if constexpr (std::is_same_v<A, NumberPropertySchema>) {
                encode_value(alt, json);
                json["type"] = "number";
            } else if constexpr (std::is_same_v<A, IntegerPropertySchema>) {
                encode_value(alt, json);
                json["type"] = "integer";
            } else if constexpr (std::is_same_v<A, BooleanPropertySchema>) {
                encode_value(alt, json);
                json["type"] = "boolean";
            } else if constexpr (std::is_same_v<A, MultiSelectPropertySchema>) {
                encode_value(alt, json);
                json["type"] = "array";
            } else if constexpr (std::is_same_v<A, ElicitationPropertySchemaUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, CreateElicitationRequestMode& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("mode");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "form") {
            ElicitationFormMode value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ElicitationFormMode>(std::move(value));
            return true;
        }
        if (tag == "url") {
            ElicitationUrlMode value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ElicitationUrlMode>(std::move(value));
            return true;
        }
        CreateElicitationRequestUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<CreateElicitationRequestUnknown>(std::move(unknown));
        return true;
    }
    const PathScope scope{d.ctx, "mode"};
    return d.fail("discriminador ausente");
}

void encode_value(const CreateElicitationRequestMode& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, ElicitationFormMode>) {
                encode_value(alt, json);
                json["mode"] = "form";
            } else if constexpr (std::is_same_v<A, ElicitationUrlMode>) {
                encode_value(alt, json);
                json["mode"] = "url";
            } else if constexpr (std::is_same_v<A, CreateElicitationRequestUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, CreateElicitationResponseUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("action") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const CreateElicitationResponseUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["action"] = value.tag;
}

bool decode_value(const Json& json, CreateElicitationResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_embedded_optional(json, "action", out.action, d, FieldFlags{.default_on_error = false})) {
        return false;
    }
    return true;
}

void encode_value(const CreateElicitationResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
    if (value.action.has_value()) {
        merge_into(json, value.action.value());
    }
}

bool decode_value(const Json& json, CurrentModeUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "currentModeId", out.current_mode_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const CurrentModeUpdate& value, Json& json) {
    json = Json::object();
    write_field(json, "currentModeId", value.current_mode_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, Error& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "code", out.code, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "message", out.message, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "data", out.data, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const Error& value, Json& json) {
    json = Json::object();
    write_field(json, "code", value.code);
    write_field(json, "message", value.message);
    write_optional(json, "data", value.data);
}

bool decode_value(const Json& json, IdleStateUpdateEndTurn& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const IdleStateUpdateEndTurn& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, IdleStateUpdateRefusal& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const IdleStateUpdateRefusal& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, Implementation& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_required(json, "version", out.version, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const Implementation& value, Json& json) {
    json = Json::object();
    write_field(json, "name", value.name);
    write_optional(json, "title", value.title);
    write_field(json, "version", value.version);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, KillTerminalResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const KillTerminalResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, McpServerHttp& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "url", out.url, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "headers", out.headers, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const McpServerHttp& value, Json& json) {
    json = Json::object();
    write_field(json, "name", value.name);
    write_field(json, "url", value.url);
    write_field(json, "headers", value.headers);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SystemPrompt& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "mode", out.mode, d, FieldFlags{})) {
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

void encode_value(const SystemPrompt& value, Json& json) {
    json = Json::object();
    write_field(json, "mode", value.mode);
    write_field(json, "content", value.content);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, LoadSessionResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "modes", out.modes, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "configOptions", out.config_options, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const LoadSessionResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "modes", value.modes);
    write_optional(json, "configOptions", value.config_options);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, NewSessionResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "modes", out.modes, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "configOptions", out.config_options, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const NewSessionResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_optional(json, "modes", value.modes);
    write_optional(json, "configOptions", value.config_options);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, Plan& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "entries", out.entries, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const Plan& value, Json& json) {
    json = Json::object();
    write_field(json, "entries", value.entries);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PlanUpdateContent& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "items") {
            PlanItems value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<PlanItems>(std::move(value));
            return true;
        }
        if (tag == "markdown") {
            PlanMarkdown value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<PlanMarkdown>(std::move(value));
            return true;
        }
        const PathScope scope{d.ctx, "type"};
        return d.fail("valor de discriminador desconhecido");
    }
    const PathScope scope{d.ctx, "type"};
    return d.fail("discriminador ausente");
}

void encode_value(const PlanUpdateContent& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, PlanItems>) {
                encode_value(alt, json);
                json["type"] = "items";
            } else if constexpr (std::is_same_v<A, PlanMarkdown>) {
                encode_value(alt, json);
                json["type"] = "markdown";
            }
        },
        value);
}

bool decode_value(const Json& json, ReadTextFileRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "path", out.path, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "line", out.line, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "limit", out.limit, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ReadTextFileRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "path", value.path);
    write_optional(json, "line", value.line);
    write_optional(json, "limit", value.limit);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, RequestPermissionOutcomeCancelled& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const RequestPermissionOutcomeCancelled& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, Terminal& out, Decoder& d) {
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

void encode_value(const Terminal& value, Json& json) {
    json = Json::object();
    write_field(json, "terminalId", value.terminal_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ToolCallUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "toolCallId", out.tool_call_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "kind", out.kind, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "status", out.status, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "name", out.name, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "content", out.content, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "locations", out.locations, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "rawInput", out.raw_input, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "rawOutput", out.raw_output, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ToolCallUpdate& value, Json& json) {
    json = Json::object();
    write_field(json, "toolCallId", value.tool_call_id);
    write_optional(json, "kind", value.kind);
    write_optional(json, "status", value.status);
    write_optional(json, "title", value.title);
    write_optional(json, "name", value.name);
    write_optional(json, "content", value.content);
    write_optional(json, "locations", value.locations);
    write_optional(json, "rawInput", value.raw_input);
    write_optional(json, "rawOutput", value.raw_output);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ResumeSessionRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "cwd", out.cwd, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "additionalDirectories", out.additional_directories, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_optional(json, "mcpServers", out.mcp_servers, d, FieldFlags{.default_on_null = true})) {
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

void encode_value(const ResumeSessionRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "cwd", value.cwd);
    write_optional(json, "additionalDirectories", value.additional_directories);
    write_optional(json, "mcpServers", value.mcp_servers);
    write_optional(json, "systemPrompt", value.system_prompt);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionInfoUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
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

void encode_value(const SessionInfoUpdate& value, Json& json) {
    json = Json::object();
    write_optional(json, "title", value.title);
    write_optional(json, "updatedAt", value.updated_at);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, StateUpdateUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("state") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const StateUpdateUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["state"] = value.tag;
}

bool decode_value(const Json& json, SubagentUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "capabilities", out.capabilities, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "state", out.state, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "cwd", out.cwd, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "additionalDirectories", out.additional_directories, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SubagentUpdate& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_optional(json, "title", value.title);
    write_optional(json, "description", value.description);
    write_optional(json, "capabilities", value.capabilities);
    write_optional(json, "state", value.state);
    write_optional(json, "cwd", value.cwd);
    write_optional(json, "additionalDirectories", value.additional_directories);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("sessionUpdate");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "user_message_chunk") {
            UserMessageChunk value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<UserMessageChunk>(std::move(value));
            return true;
        }
        if (tag == "agent_message_chunk") {
            AgentMessageChunk value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<AgentMessageChunk>(std::move(value));
            return true;
        }
        if (tag == "agent_thought_chunk") {
            AgentThoughtChunk value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<AgentThoughtChunk>(std::move(value));
            return true;
        }
        if (tag == "tool_call") {
            ToolCall value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ToolCall>(std::move(value));
            return true;
        }
        if (tag == "tool_call_update") {
            ToolCallUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ToolCallUpdate>(std::move(value));
            return true;
        }
        if (tag == "plan") {
            Plan value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<Plan>(std::move(value));
            return true;
        }
        if (tag == "plan_update") {
            PlanUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<PlanUpdate>(std::move(value));
            return true;
        }
        if (tag == "plan_removed") {
            PlanRemoved value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<PlanRemoved>(std::move(value));
            return true;
        }
        if (tag == "available_commands_update") {
            AvailableCommandsUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<AvailableCommandsUpdate>(std::move(value));
            return true;
        }
        if (tag == "current_mode_update") {
            CurrentModeUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<CurrentModeUpdate>(std::move(value));
            return true;
        }
        if (tag == "config_option_update") {
            ConfigOptionUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ConfigOptionUpdate>(std::move(value));
            return true;
        }
        if (tag == "session_info_update") {
            SessionInfoUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SessionInfoUpdate>(std::move(value));
            return true;
        }
        if (tag == "usage_update") {
            UsageUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<UsageUpdate>(std::move(value));
            return true;
        }
        if (tag == "notice") {
            Notice value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<Notice>(std::move(value));
            return true;
        }
        if (tag == "compaction_update") {
            CompactionUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<CompactionUpdate>(std::move(value));
            return true;
        }
        if (tag == "compaction_summary_chunk") {
            CompactionSummaryChunk value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<CompactionSummaryChunk>(std::move(value));
            return true;
        }
        if (tag == "subagent_update") {
            SubagentUpdate value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SubagentUpdate>(std::move(value));
            return true;
        }
        if (tag == "session_message") {
            SessionMessage value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SessionMessage>(std::move(value));
            return true;
        }
        if (tag == "session_message_chunk") {
            SessionMessageChunk value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SessionMessageChunk>(std::move(value));
            return true;
        }
        SessionUpdateUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<SessionUpdateUnknown>(std::move(unknown));
        return true;
    }
    const PathScope scope{d.ctx, "sessionUpdate"};
    return d.fail("discriminador ausente");
}

void encode_value(const SessionUpdate& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, UserMessageChunk>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "user_message_chunk";
            } else if constexpr (std::is_same_v<A, AgentMessageChunk>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "agent_message_chunk";
            } else if constexpr (std::is_same_v<A, AgentThoughtChunk>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "agent_thought_chunk";
            } else if constexpr (std::is_same_v<A, ToolCall>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "tool_call";
            } else if constexpr (std::is_same_v<A, ToolCallUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "tool_call_update";
            } else if constexpr (std::is_same_v<A, Plan>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "plan";
            } else if constexpr (std::is_same_v<A, PlanUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "plan_update";
            } else if constexpr (std::is_same_v<A, PlanRemoved>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "plan_removed";
            } else if constexpr (std::is_same_v<A, AvailableCommandsUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "available_commands_update";
            } else if constexpr (std::is_same_v<A, CurrentModeUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "current_mode_update";
            } else if constexpr (std::is_same_v<A, ConfigOptionUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "config_option_update";
            } else if constexpr (std::is_same_v<A, SessionInfoUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "session_info_update";
            } else if constexpr (std::is_same_v<A, UsageUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "usage_update";
            } else if constexpr (std::is_same_v<A, Notice>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "notice";
            } else if constexpr (std::is_same_v<A, CompactionUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "compaction_update";
            } else if constexpr (std::is_same_v<A, CompactionSummaryChunk>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "compaction_summary_chunk";
            } else if constexpr (std::is_same_v<A, SubagentUpdate>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "subagent_update";
            } else if constexpr (std::is_same_v<A, SessionMessage>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "session_message";
            } else if constexpr (std::is_same_v<A, SessionMessageChunk>) {
                encode_value(alt, json);
                json["sessionUpdate"] = "session_message_chunk";
            } else if constexpr (std::is_same_v<A, SessionUpdateUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, SetSessionConfigOptionRequestValue& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "boolean") {
            SetSessionConfigOptionRequestBoolean value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SetSessionConfigOptionRequestBoolean>(std::move(value));
            return true;
        }
    }
    {
        const auto mark = d.ctx.warning_count();
        SetSessionConfigOptionRequestValueId value{};
        if (decode_value(json, value, d)) {
            out.template emplace<SetSessionConfigOptionRequestValueId>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const SetSessionConfigOptionRequestValue& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, SetSessionConfigOptionRequestBoolean>) {
                encode_value(alt, json);
                json["type"] = "boolean";
            } else if constexpr (std::is_same_v<A, SetSessionConfigOptionRequestValueId>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, SetSessionModeResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SetSessionModeResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, WaitForTerminalExitRequest& out, Decoder& d) {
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

void encode_value(const WaitForTerminalExitRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "terminalId", value.terminal_id);
    write_optional(json, "_meta", value.meta);
}

} // namespace acp::schema::detail

ACP_SCHEMA_DEFINE_CODEC(acp::schema::AgentThoughtChunk)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AuthMethod)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AuthenticateResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::BlobResourceContents)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CancelRequestNotification)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CloseSessionResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CompactionUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ContentBlock)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateElicitationRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateElicitationResponseAction)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateTerminalRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::DeleteSessionResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationContentValue)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationPropertySchema)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationSchemaType)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::EmbeddedResource)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Error)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdateMaxTurnRequests)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdateUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::InitializeResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ListSessionsRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::LogoutCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::McpServer)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::MultiSelectItems)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::NewSessionResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::NumberPropertySchema)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanItems)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanUpdateContent)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ReadTextFileRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::RequestId)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::RequestPermissionResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ResumeSessionResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionAdditionalDirectoriesCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigBoolean)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigOptionsCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigSelectOptions)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionListCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionModeState)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionSystemPromptCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionUpdateUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SetSessionConfigOptionRequestValueId)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::StateUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::StringMultiSelectItems)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SubagentUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::TerminalExitStatus)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::TextResourceContents)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ToolCallContentUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ToolKind)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::UserMessageChunk)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::WriteTextFileResponse)
