// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#include "schema/codec_support.hpp"

namespace acp::schema::detail {

bool decode_value(const Json& json, LogoutCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const LogoutCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionAdditionalDirectoriesCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionAdditionalDirectoriesCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionResumeCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionResumeCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "list", out.list, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "delete", out.delete_session, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "additionalDirectories", out.additional_directories, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "systemPrompt", out.system_prompt, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "resume", out.resume, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "close", out.close, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "list", value.list);
    write_optional(json, "delete", value.delete_session);
    write_optional(json, "additionalDirectories", value.additional_directories);
    write_optional(json, "systemPrompt", value.system_prompt);
    write_optional(json, "resume", value.resume);
    write_optional(json, "close", value.close);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ContentBlockUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("type") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const ContentBlockUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["type"] = value.tag;
}

bool decode_value(const Json& json, EmbeddedResource& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "annotations", out.annotations, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_required(json, "resource", out.resource, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const EmbeddedResource& value, Json& json) {
    json = Json::object();
    write_optional(json, "annotations", value.annotations);
    write_field(json, "resource", value.resource);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ContentBlock& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "text") {
            TextContent value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<TextContent>(std::move(value));
            return true;
        }
        if (tag == "image") {
            ImageContent value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ImageContent>(std::move(value));
            return true;
        }
        if (tag == "audio") {
            AudioContent value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<AudioContent>(std::move(value));
            return true;
        }
        if (tag == "resource_link") {
            ResourceLink value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<ResourceLink>(std::move(value));
            return true;
        }
        if (tag == "resource") {
            EmbeddedResource value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<EmbeddedResource>(std::move(value));
            return true;
        }
        ContentBlockUnknown unknown{};
        if (!decode_value(json, unknown, d)) {
            return false;
        }
        out.template emplace<ContentBlockUnknown>(std::move(unknown));
        return true;
    }
    const PathScope scope{d.ctx, "type"};
    return d.fail("discriminador ausente");
}

void encode_value(const ContentBlock& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, TextContent>) {
                encode_value(alt, json);
                json["type"] = "text";
            } else if constexpr (std::is_same_v<A, ImageContent>) {
                encode_value(alt, json);
                json["type"] = "image";
            } else if constexpr (std::is_same_v<A, AudioContent>) {
                encode_value(alt, json);
                json["type"] = "audio";
            } else if constexpr (std::is_same_v<A, ResourceLink>) {
                encode_value(alt, json);
                json["type"] = "resource_link";
            } else if constexpr (std::is_same_v<A, EmbeddedResource>) {
                encode_value(alt, json);
                json["type"] = "resource";
            } else if constexpr (std::is_same_v<A, ContentBlockUnknown>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, AuthCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "terminal", out.terminal, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AuthCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "terminal", value.terminal);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AuthenticateRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "methodId", out.method_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AuthenticateRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "methodId", value.method_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, AvailableCommand& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "name", out.name, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "description", out.description, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "input", out.input, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const AvailableCommand& value, Json& json) {
    json = Json::object();
    write_field(json, "name", value.name);
    write_field(json, "description", value.description);
    write_optional(json, "input", value.input);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CancelNotification& out, Decoder& d) {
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

void encode_value(const CancelNotification& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, NoticeCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const NoticeCapabilities& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, ElicitationUrlCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ElicitationUrlCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SubagentCapabilities& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SubagentCapabilities& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CompactionSummaryChunk& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "compactionId", out.compaction_id, d, FieldFlags{})) {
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

void encode_value(const CompactionSummaryChunk& value, Json& json) {
    json = Json::object();
    write_field(json, "compactionId", value.compaction_id);
    write_field(json, "content", value.content);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionConfigSelectOption& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "value", out.value, d, FieldFlags{})) {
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

void encode_value(const SessionConfigSelectOption& value, Json& json) {
    json = Json::object();
    write_field(json, "value", value.value);
    write_field(json, "name", value.name);
    write_optional(json, "description", value.description);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionConfigOptionKind& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    const auto tag_it = json.find("type");
    if (tag_it != json.end() && tag_it->is_string()) {
        const auto& tag = tag_it->get_ref<const std::string&>();
        if (tag == "select") {
            SessionConfigSelect value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SessionConfigSelect>(std::move(value));
            return true;
        }
        if (tag == "boolean") {
            SessionConfigBoolean value{};
            if (!decode_value(json, value, d)) {
                return false;
            }
            out.template emplace<SessionConfigBoolean>(std::move(value));
            return true;
        }
        const PathScope scope{d.ctx, "type"};
        return d.fail("valor de discriminador desconhecido");
    }
    const PathScope scope{d.ctx, "type"};
    return d.fail("discriminador ausente");
}

void encode_value(const SessionConfigOptionKind& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, SessionConfigSelect>) {
                encode_value(alt, json);
                json["type"] = "select";
            } else if constexpr (std::is_same_v<A, SessionConfigBoolean>) {
                encode_value(alt, json);
                json["type"] = "boolean";
            }
        },
        value);
}

bool decode_value(const Json& json, Cost& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "amount", out.amount, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "currency", out.currency, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const Cost& value, Json& json) {
    json = Json::object();
    write_field(json, "amount", value.amount);
    write_field(json, "currency", value.currency);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ElicitationFormModeScope& out, Decoder& d) {
    {
        const auto mark = d.ctx.warning_count();
        ElicitationSessionScope value{};
        if (decode_value(json, value, d)) {
            out.template emplace<ElicitationSessionScope>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    {
        const auto mark = d.ctx.warning_count();
        ElicitationRequestScope value{};
        if (decode_value(json, value, d)) {
            out.template emplace<ElicitationRequestScope>(std::move(value));
            return true;
        }
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
    }
    return d.fail("nenhuma alternativa da união corresponde");
}

void encode_value(const ElicitationFormModeScope& value, Json& json) {
    std::visit(
        [&json](const auto& alt) {
            using A = std::decay_t<decltype(alt)>;
            if constexpr (std::is_same_v<A, ElicitationSessionScope>) {
                encode_value(alt, json);
            } else if constexpr (std::is_same_v<A, ElicitationRequestScope>) {
                encode_value(alt, json);
            }
        },
        value);
}

bool decode_value(const Json& json, StringMultiSelectItems& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "enum", out.enum_values, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const StringMultiSelectItems& value, Json& json) {
    json = Json::object();
    write_field(json, "enum", value.enum_values);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, MultiSelectPropertySchema& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "description", out.description, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "minItems", out.min_items, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "maxItems", out.max_items, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "items", out.items, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "default", out.default_value, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const MultiSelectPropertySchema& value, Json& json) {
    json = Json::object();
    write_optional(json, "title", value.title);
    write_optional(json, "description", value.description);
    write_optional(json, "minItems", value.min_items);
    write_optional(json, "maxItems", value.max_items);
    write_field(json, "items", value.items);
    write_optional(json, "default", value.default_value);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ElicitationSchema& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "type", out.type, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "title", out.title, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "properties", out.properties, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "required", out.required, d, FieldFlags{})) {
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

void encode_value(const ElicitationSchema& value, Json& json) {
    json = Json::object();
    write_optional(json, "type", value.type);
    write_optional(json, "title", value.title);
    write_optional(json, "properties", value.properties);
    write_optional(json, "required", value.required);
    write_optional(json, "description", value.description);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, CreateElicitationRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "message", out.message, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_embedded_optional(json, "mode", out.mode, d, FieldFlags{.default_on_error = false})) {
        return false;
    }
    return true;
}

void encode_value(const CreateElicitationRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "message", value.message);
    write_optional(json, "_meta", value.meta);
    if (value.mode.has_value()) {
        merge_into(json, value.mode.value());
    }
}

bool decode_value(const Json& json, ElicitationContentValue& out, Decoder& d) {
    if (json.is_number_integer()) {
        std::int64_t value{};
        if (!decode_value(json, value, d)) {
            return false;
        }
        out.template emplace<std::int64_t>(std::move(value));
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
    if (json.is_number()) {
        double value{};
        if (!decode_value(json, value, d)) {
            return false;
        }
        out.template emplace<double>(std::move(value));
        return true;
    }
    if (json.is_boolean()) {
        bool value{};
        if (!decode_value(json, value, d)) {
            return false;
        }
        out.template emplace<bool>(std::move(value));
        return true;
    }
    if (json.is_array()) {
        std::vector<std::string> value{};
        if (!decode_value(json, value, d)) {
            return false;
        }
        out.template emplace<std::vector<std::string>>(std::move(value));
        return true;
    }
    return d.fail("tipo JSON não corresponde a nenhuma alternativa");
}

void encode_value(const ElicitationContentValue& value, Json& json) {
    std::visit([&json](const auto& alt) { encode_value(alt, json); }, value);
}

bool decode_value(const Json& json, EnvVariable& out, Decoder& d) {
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

void encode_value(const EnvVariable& value, Json& json) {
    json = Json::object();
    write_field(json, "name", value.name);
    write_field(json, "value", value.value);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, DeleteSessionRequest& out, Decoder& d) {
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

void encode_value(const DeleteSessionRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ErrorStopReason& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "error", out.error, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ErrorStopReason& value, Json& json) {
    json = Json::object();
    write_optional(json, "error", value.error);
}

bool decode_value(const Json& json, IdleStateUpdateMaxTokens& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    (void)out;
    return true;
}

void encode_value(const IdleStateUpdateMaxTokens& value, Json& json) {
    json = Json::object();
    (void)value;
}

bool decode_value(const Json& json, IdleStateUpdateUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("stopReason") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const IdleStateUpdateUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["stopReason"] = value.tag;
}

bool decode_value(const Json& json, InitializeRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "protocolVersion", out.protocol_version, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "clientCapabilities", out.client_capabilities, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "clientInfo", out.client_info, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const InitializeRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "protocolVersion", value.protocol_version);
    write_optional(json, "clientCapabilities", value.client_capabilities);
    write_optional(json, "clientInfo", value.client_info);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ListSessionsRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "cwd", out.cwd, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "cursor", out.cursor, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const ListSessionsRequest& value, Json& json) {
    json = Json::object();
    write_optional(json, "cwd", value.cwd);
    write_optional(json, "cursor", value.cursor);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, McpServerSse& out, Decoder& d) {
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

void encode_value(const McpServerSse& value, Json& json) {
    json = Json::object();
    write_field(json, "name", value.name);
    write_field(json, "url", value.url);
    write_field(json, "headers", value.headers);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, LoadSessionRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "mcpServers", out.mcp_servers, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_required(json, "cwd", out.cwd, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "additionalDirectories", out.additional_directories, d, FieldFlags{.default_on_null = true})) {
        return false;
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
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

void encode_value(const LoadSessionRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "mcpServers", value.mcp_servers);
    write_field(json, "cwd", value.cwd);
    write_optional(json, "additionalDirectories", value.additional_directories);
    write_field(json, "sessionId", value.session_id);
    write_optional(json, "systemPrompt", value.system_prompt);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, LogoutRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const LogoutRequest& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, Notice& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "severity", out.severity, d, FieldFlags{})) {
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

void encode_value(const Notice& value, Json& json) {
    json = Json::object();
    write_field(json, "severity", value.severity);
    write_field(json, "title", value.title);
    write_optional(json, "description", value.description);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PlanItems& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "planId", out.plan_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "entries", out.entries, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PlanItems& value, Json& json) {
    json = Json::object();
    write_field(json, "planId", value.plan_id);
    write_field(json, "entries", value.entries);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, PlanUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "plan", out.plan, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const PlanUpdate& value, Json& json) {
    json = Json::object();
    write_field(json, "plan", value.plan);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ReadTextFileResponse& out, Decoder& d) {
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

void encode_value(const ReadTextFileResponse& value, Json& json) {
    json = Json::object();
    write_field(json, "content", value.content);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SelectedPermissionOutcome& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "optionId", out.option_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SelectedPermissionOutcome& value, Json& json) {
    json = Json::object();
    write_field(json, "optionId", value.option_id);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ToolCallContentUnknown& out, Decoder& d) {
    const auto tag = json.is_object() ? json.find("type") : json.end();
    if (!json.is_object() || tag == json.end() || !tag->is_string()) {
        return d.fail("esperado objeto com discriminador");
    }
    out.tag = tag->get<std::string>();
    out.raw = core::detail::RawJsonAccess::from_json(json);
    return true;
}

void encode_value(const ToolCallContentUnknown& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value.raw);
    if (!json.is_object()) {
        json = Json::object();
    }
    json["type"] = value.tag;
}

bool decode_value(const Json& json, RequestPermissionRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "toolCall", out.tool_call, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "options", out.options, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const RequestPermissionRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "toolCall", value.tool_call);
    write_field(json, "options", value.options);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ResumeSessionResponse& out, Decoder& d) {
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

void encode_value(const ResumeSessionResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "modes", value.modes);
    write_optional(json, "configOptions", value.config_options);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionMessage& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "messageId", out.message_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "senderSessionId", out.sender_session_id, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "recipientSessionId", out.recipient_session_id, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "senderMessageId", out.sender_message_id, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "recipientMessageId", out.recipient_message_id, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "content", out.content, d, FieldFlags{.default_on_error = true, .skip_invalid_items = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionMessage& value, Json& json) {
    json = Json::object();
    write_field(json, "messageId", value.message_id);
    write_optional(json, "senderSessionId", value.sender_session_id);
    write_optional(json, "recipientSessionId", value.recipient_session_id);
    write_optional(json, "senderMessageId", value.sender_message_id);
    write_optional(json, "recipientMessageId", value.recipient_message_id);
    write_optional(json, "content", value.content);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, UnknownStateUpdate& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const UnknownStateUpdate& value, Json& json) {
    json = Json::object();
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, ToolCall& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "toolCallId", out.tool_call_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "title", out.title, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "name", out.name, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "kind", out.kind, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "status", out.status, d, FieldFlags{.default_on_error = true})) {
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

void encode_value(const ToolCall& value, Json& json) {
    json = Json::object();
    write_field(json, "toolCallId", value.tool_call_id);
    write_field(json, "title", value.title);
    write_optional(json, "name", value.name);
    write_optional(json, "kind", value.kind);
    write_optional(json, "status", value.status);
    write_optional(json, "content", value.content);
    write_optional(json, "locations", value.locations);
    write_optional(json, "rawInput", value.raw_input);
    write_optional(json, "rawOutput", value.raw_output);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SessionNotification& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "update", out.update, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const SessionNotification& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "update", value.update);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, SetSessionConfigOptionRequest& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_required(json, "sessionId", out.session_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_required(json, "configId", out.config_id, d, FieldFlags{})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!decode_value(json, out.value, d)) {
        return false;
    }
    return true;
}

void encode_value(const SetSessionConfigOptionRequest& value, Json& json) {
    json = Json::object();
    write_field(json, "sessionId", value.session_id);
    write_field(json, "configId", value.config_id);
    write_optional(json, "_meta", value.meta);
    merge_into(json, value.value);
}

bool decode_value(const Json& json, TerminalExitStatus& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "exitCode", out.exit_code, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "signal", out.signal, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const TerminalExitStatus& value, Json& json) {
    json = Json::object();
    write_optional(json, "exitCode", value.exit_code);
    write_optional(json, "signal", value.signal);
    write_optional(json, "_meta", value.meta);
}

bool decode_value(const Json& json, WaitForTerminalExitResponse& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    if (!read_optional(json, "exitCode", out.exit_code, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "signal", out.signal, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    if (!read_optional(json, "_meta", out.meta, d, FieldFlags{.default_on_error = true})) {
        return false;
    }
    return true;
}

void encode_value(const WaitForTerminalExitResponse& value, Json& json) {
    json = Json::object();
    write_optional(json, "exitCode", value.exit_code);
    write_optional(json, "signal", value.signal);
    write_optional(json, "_meta", value.meta);
}

} // namespace acp::schema::detail

ACP_SCHEMA_DEFINE_CODEC(acp::schema::AgentAuthCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Annotations)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AuthMethodAgent)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::AvailableCommand)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::BooleanConfigOptionCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ClientCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CompactionCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CompleteElicitationNotification)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ContentBlockUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateElicitationRequestMode)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateElicitationResponseCancel)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::CreateTerminalResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Diff)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationFormCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationPropertySchemaUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ElicitationSessionScope)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::EmbeddedResourceResource)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ErrorStopReason)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdateCancelled)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IdleStateUpdateNone)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ImageContent)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::IntegerPropertySchema)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ListSessionsResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::LogoutRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::McpServerHttp)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::MultiSelectItemsUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Notice)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PermissionOption)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanEntry)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PlanMarkdown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::PromptCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ReadTextFileResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::RequestPermissionOutcome)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::RequiresActionStateUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::Role)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionCancelCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigOption)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionConfigSelect)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionDeleteCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionMessage)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionNotification)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SessionSystemPromptModeCapabilities)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SetSessionConfigOptionRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SetSessionConfigOptionResponse)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::StateUpdateUnknown)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::StringPropertySchema)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::SystemPrompt)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::TerminalOutputRequest)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::TitledMultiSelectItems)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::ToolCallLocation)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::UnknownStateUpdate)
ACP_SCHEMA_DEFINE_CODEC(acp::schema::WaitForTerminalExitRequest)
