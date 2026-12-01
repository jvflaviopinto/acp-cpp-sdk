// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#pragma once

// Funções de codec dos tipos do schema. Privado de acp::protocol.

#include "acp/core/extensible_enum.hpp"
#include "acp/core/raw_json.hpp"
#include "acp/core/strong_id.hpp"
#include "acp/rpc/codec.hpp"
#include "acp/schema/codecs.hpp"
#include "acp/schema/types.hpp"

#include "core/json_impl.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace acp::schema::detail {

using Json = core::detail::Json;

/// Estado de uma decodificação: o contexto público e o primeiro erro encontrado.
struct Decoder {
    rpc::DecodeContext& ctx;
    std::optional<core::Error> error;

    bool fail(std::string_view reason) {
        if (!error) {
            error = ctx.error(reason);
        }
        return false;
    }
};

/// Entra num campo ou item enquanto existir.
class PathScope {
public:
    PathScope(rpc::DecodeContext& ctx, std::string_view key) : ctx_(ctx) { ctx_.push(key); }
    PathScope(rpc::DecodeContext& ctx, std::size_t index) : ctx_(ctx) { ctx_.push(index); }
    PathScope(const PathScope&) = delete;
    PathScope(PathScope&&) = delete;
    PathScope& operator=(const PathScope&) = delete;
    PathScope& operator=(PathScope&&) = delete;
    ~PathScope() { ctx_.pop(); }

private:
    rpc::DecodeContext& ctx_;
};

/// Anotações x-deserialize-* de um campo (seção 7.1).
struct FieldFlags {
    bool default_on_error = false;
    bool skip_invalid_items = false;
    bool default_on_null = false;
};

// --- Primitivos ------------------------------------------------------------------------------

inline bool decode_value(const Json& json, std::string& out, Decoder& d) {
    if (!json.is_string()) {
        return d.fail("esperado string");
    }
    out = json.get<std::string>();
    return true;
}

inline bool decode_value(const Json& json, bool& out, Decoder& d) {
    if (!json.is_boolean()) {
        return d.fail("esperado booleano");
    }
    out = json.get<bool>();
    return true;
}

inline bool decode_value(const Json& json, double& out, Decoder& d) {
    if (!json.is_number()) {
        return d.fail("esperado número");
    }
    out = json.get<double>();
    return true;
}

inline bool decode_value(const Json& json, core::RawJson& out, Decoder& /*d*/) {
    out = core::detail::RawJsonAccess::from_json(json);
    return true;
}

inline bool decode_value(const Json& json, std::nullptr_t& out, Decoder& d) {
    if (!json.is_null()) {
        return d.fail("esperado null");
    }
    out = nullptr;
    return true;
}

inline void encode_value(const std::string& value, Json& json) {
    json = value;
}
inline void encode_value(bool value, Json& json) {
    json = value;
}
inline void encode_value(double value, Json& json) {
    json = value;
}
inline void encode_value(const core::RawJson& value, Json& json) {
    json = core::detail::RawJsonAccess::to_json(value);
}
inline void encode_value(std::nullptr_t /*value*/, Json& json) {
    json = nullptr;
}

// --- Tipos gerados ---------------------------------------------------------------------------

bool decode_value(const Json& json, LogoutCapabilities& out, Decoder& d);
void encode_value(const LogoutCapabilities& value, Json& json);
bool decode_value(const Json& json, AgentAuthCapabilities& out, Decoder& d);
void encode_value(const AgentAuthCapabilities& value, Json& json);
bool decode_value(const Json& json, McpCapabilities& out, Decoder& d);
void encode_value(const McpCapabilities& value, Json& json);
bool decode_value(const Json& json, PromptCapabilities& out, Decoder& d);
void encode_value(const PromptCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionAdditionalDirectoriesCapabilities& out, Decoder& d);
void encode_value(const SessionAdditionalDirectoriesCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionCloseCapabilities& out, Decoder& d);
void encode_value(const SessionCloseCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionDeleteCapabilities& out, Decoder& d);
void encode_value(const SessionDeleteCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionListCapabilities& out, Decoder& d);
void encode_value(const SessionListCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionResumeCapabilities& out, Decoder& d);
void encode_value(const SessionResumeCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionSystemPromptOverrideCapabilities& out, Decoder& d);
void encode_value(const SessionSystemPromptOverrideCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionSystemPromptModeCapabilities& out, Decoder& d);
void encode_value(const SessionSystemPromptModeCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionSystemPromptCapabilities& out, Decoder& d);
void encode_value(const SessionSystemPromptCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionCapabilities& out, Decoder& d);
void encode_value(const SessionCapabilities& value, Json& json);
bool decode_value(const Json& json, AgentCapabilities& out, Decoder& d);
void encode_value(const AgentCapabilities& value, Json& json);
bool decode_value(const Json& json, Annotations& out, Decoder& d);
void encode_value(const Annotations& value, Json& json);
bool decode_value(const Json& json, AudioContent& out, Decoder& d);
void encode_value(const AudioContent& value, Json& json);
bool decode_value(const Json& json, ContentBlockUnknown& out, Decoder& d);
void encode_value(const ContentBlockUnknown& value, Json& json);
bool decode_value(const Json& json, BlobResourceContents& out, Decoder& d);
void encode_value(const BlobResourceContents& value, Json& json);
bool decode_value(const Json& json, TextResourceContents& out, Decoder& d);
void encode_value(const TextResourceContents& value, Json& json);
bool decode_value(const Json& json, EmbeddedResourceResource& out, Decoder& d);
void encode_value(const EmbeddedResourceResource& value, Json& json);
bool decode_value(const Json& json, EmbeddedResource& out, Decoder& d);
void encode_value(const EmbeddedResource& value, Json& json);
bool decode_value(const Json& json, ImageContent& out, Decoder& d);
void encode_value(const ImageContent& value, Json& json);
bool decode_value(const Json& json, ResourceLink& out, Decoder& d);
void encode_value(const ResourceLink& value, Json& json);
bool decode_value(const Json& json, TextContent& out, Decoder& d);
void encode_value(const TextContent& value, Json& json);
bool decode_value(const Json& json, ContentBlock& out, Decoder& d);
void encode_value(const ContentBlock& value, Json& json);
bool decode_value(const Json& json, ContentChunk& out, Decoder& d);
void encode_value(const ContentChunk& value, Json& json);
bool decode_value(const Json& json, AgentMessageChunk& out, Decoder& d);
void encode_value(const AgentMessageChunk& value, Json& json);
bool decode_value(const Json& json, AgentThoughtChunk& out, Decoder& d);
void encode_value(const AgentThoughtChunk& value, Json& json);
bool decode_value(const Json& json, AuthCapabilities& out, Decoder& d);
void encode_value(const AuthCapabilities& value, Json& json);
bool decode_value(const Json& json, AuthMethodAgent& out, Decoder& d);
void encode_value(const AuthMethodAgent& value, Json& json);
bool decode_value(const Json& json, AuthMethodTerminal& out, Decoder& d);
void encode_value(const AuthMethodTerminal& value, Json& json);
bool decode_value(const Json& json, AuthMethod& out, Decoder& d);
void encode_value(const AuthMethod& value, Json& json);
bool decode_value(const Json& json, AuthenticateRequest& out, Decoder& d);
void encode_value(const AuthenticateRequest& value, Json& json);
bool decode_value(const Json& json, AuthenticateResponse& out, Decoder& d);
void encode_value(const AuthenticateResponse& value, Json& json);
bool decode_value(const Json& json, UnstructuredCommandInput& out, Decoder& d);
void encode_value(const UnstructuredCommandInput& value, Json& json);
bool decode_value(const Json& json, AvailableCommandInput& out, Decoder& d);
void encode_value(const AvailableCommandInput& value, Json& json);
bool decode_value(const Json& json, AvailableCommand& out, Decoder& d);
void encode_value(const AvailableCommand& value, Json& json);
bool decode_value(const Json& json, AvailableCommandsUpdate& out, Decoder& d);
void encode_value(const AvailableCommandsUpdate& value, Json& json);
bool decode_value(const Json& json, BooleanConfigOptionCapabilities& out, Decoder& d);
void encode_value(const BooleanConfigOptionCapabilities& value, Json& json);
bool decode_value(const Json& json, BooleanPropertySchema& out, Decoder& d);
void encode_value(const BooleanPropertySchema& value, Json& json);
bool decode_value(const Json& json, CancelNotification& out, Decoder& d);
void encode_value(const CancelNotification& value, Json& json);
bool decode_value(const Json& json, RequestId& out, Decoder& d);
void encode_value(const RequestId& value, Json& json);
bool decode_value(const Json& json, CancelRequestNotification& out, Decoder& d);
void encode_value(const CancelRequestNotification& value, Json& json);
bool decode_value(const Json& json, CompactionCapabilities& out, Decoder& d);
void encode_value(const CompactionCapabilities& value, Json& json);
bool decode_value(const Json& json, NoticeCapabilities& out, Decoder& d);
void encode_value(const NoticeCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionConfigOptionsCapabilities& out, Decoder& d);
void encode_value(const SessionConfigOptionsCapabilities& value, Json& json);
bool decode_value(const Json& json, ClientSessionCapabilities& out, Decoder& d);
void encode_value(const ClientSessionCapabilities& value, Json& json);
bool decode_value(const Json& json, ElicitationFormCapabilities& out, Decoder& d);
void encode_value(const ElicitationFormCapabilities& value, Json& json);
bool decode_value(const Json& json, ElicitationUrlCapabilities& out, Decoder& d);
void encode_value(const ElicitationUrlCapabilities& value, Json& json);
bool decode_value(const Json& json, ElicitationCapabilities& out, Decoder& d);
void encode_value(const ElicitationCapabilities& value, Json& json);
bool decode_value(const Json& json, FileSystemCapabilities& out, Decoder& d);
void encode_value(const FileSystemCapabilities& value, Json& json);
bool decode_value(const Json& json, PlanCapabilities& out, Decoder& d);
void encode_value(const PlanCapabilities& value, Json& json);
bool decode_value(const Json& json, SubagentCapabilities& out, Decoder& d);
void encode_value(const SubagentCapabilities& value, Json& json);
bool decode_value(const Json& json, ClientCapabilities& out, Decoder& d);
void encode_value(const ClientCapabilities& value, Json& json);
bool decode_value(const Json& json, CloseSessionRequest& out, Decoder& d);
void encode_value(const CloseSessionRequest& value, Json& json);
bool decode_value(const Json& json, CloseSessionResponse& out, Decoder& d);
void encode_value(const CloseSessionResponse& value, Json& json);
bool decode_value(const Json& json, CompactionSummaryChunk& out, Decoder& d);
void encode_value(const CompactionSummaryChunk& value, Json& json);
bool decode_value(const Json& json, CompactionUpdate& out, Decoder& d);
void encode_value(const CompactionUpdate& value, Json& json);
bool decode_value(const Json& json, CompleteElicitationNotification& out, Decoder& d);
void encode_value(const CompleteElicitationNotification& value, Json& json);
bool decode_value(const Json& json, SessionConfigBoolean& out, Decoder& d);
void encode_value(const SessionConfigBoolean& value, Json& json);
bool decode_value(const Json& json, SessionConfigSelectOption& out, Decoder& d);
void encode_value(const SessionConfigSelectOption& value, Json& json);
bool decode_value(const Json& json, SessionConfigSelectGroup& out, Decoder& d);
void encode_value(const SessionConfigSelectGroup& value, Json& json);
bool decode_value(const Json& json, SessionConfigSelectOptions& out, Decoder& d);
void encode_value(const SessionConfigSelectOptions& value, Json& json);
bool decode_value(const Json& json, SessionConfigSelect& out, Decoder& d);
void encode_value(const SessionConfigSelect& value, Json& json);
bool decode_value(const Json& json, SessionConfigOptionKind& out, Decoder& d);
void encode_value(const SessionConfigOptionKind& value, Json& json);
bool decode_value(const Json& json, SessionConfigOption& out, Decoder& d);
void encode_value(const SessionConfigOption& value, Json& json);
bool decode_value(const Json& json, ConfigOptionUpdate& out, Decoder& d);
void encode_value(const ConfigOptionUpdate& value, Json& json);
bool decode_value(const Json& json, Content& out, Decoder& d);
void encode_value(const Content& value, Json& json);
bool decode_value(const Json& json, Cost& out, Decoder& d);
void encode_value(const Cost& value, Json& json);
bool decode_value(const Json& json, CreateElicitationRequestUnknown& out, Decoder& d);
void encode_value(const CreateElicitationRequestUnknown& value, Json& json);
bool decode_value(const Json& json, ElicitationRequestScope& out, Decoder& d);
void encode_value(const ElicitationRequestScope& value, Json& json);
bool decode_value(const Json& json, ElicitationSessionScope& out, Decoder& d);
void encode_value(const ElicitationSessionScope& value, Json& json);
bool decode_value(const Json& json, ElicitationFormModeScope& out, Decoder& d);
void encode_value(const ElicitationFormModeScope& value, Json& json);
bool decode_value(const Json& json, ElicitationPropertySchemaUnknown& out, Decoder& d);
void encode_value(const ElicitationPropertySchemaUnknown& value, Json& json);
bool decode_value(const Json& json, IntegerPropertySchema& out, Decoder& d);
void encode_value(const IntegerPropertySchema& value, Json& json);
bool decode_value(const Json& json, MultiSelectItemsUnknown& out, Decoder& d);
void encode_value(const MultiSelectItemsUnknown& value, Json& json);
bool decode_value(const Json& json, StringMultiSelectItems& out, Decoder& d);
void encode_value(const StringMultiSelectItems& value, Json& json);
bool decode_value(const Json& json, EnumOption& out, Decoder& d);
void encode_value(const EnumOption& value, Json& json);
bool decode_value(const Json& json, TitledMultiSelectItems& out, Decoder& d);
void encode_value(const TitledMultiSelectItems& value, Json& json);
bool decode_value(const Json& json, MultiSelectItems& out, Decoder& d);
void encode_value(const MultiSelectItems& value, Json& json);
bool decode_value(const Json& json, MultiSelectPropertySchema& out, Decoder& d);
void encode_value(const MultiSelectPropertySchema& value, Json& json);
bool decode_value(const Json& json, NumberPropertySchema& out, Decoder& d);
void encode_value(const NumberPropertySchema& value, Json& json);
bool decode_value(const Json& json, StringPropertySchema& out, Decoder& d);
void encode_value(const StringPropertySchema& value, Json& json);
bool decode_value(const Json& json, ElicitationPropertySchema& out, Decoder& d);
void encode_value(const ElicitationPropertySchema& value, Json& json);
bool decode_value(const Json& json, ElicitationSchema& out, Decoder& d);
void encode_value(const ElicitationSchema& value, Json& json);
bool decode_value(const Json& json, ElicitationFormMode& out, Decoder& d);
void encode_value(const ElicitationFormMode& value, Json& json);
bool decode_value(const Json& json, ElicitationUrlMode& out, Decoder& d);
void encode_value(const ElicitationUrlMode& value, Json& json);
bool decode_value(const Json& json, CreateElicitationRequestMode& out, Decoder& d);
void encode_value(const CreateElicitationRequestMode& value, Json& json);
bool decode_value(const Json& json, CreateElicitationRequest& out, Decoder& d);
void encode_value(const CreateElicitationRequest& value, Json& json);
bool decode_value(const Json& json, CreateElicitationResponseCancel& out, Decoder& d);
void encode_value(const CreateElicitationResponseCancel& value, Json& json);
bool decode_value(const Json& json, CreateElicitationResponseDecline& out, Decoder& d);
void encode_value(const CreateElicitationResponseDecline& value, Json& json);
bool decode_value(const Json& json, CreateElicitationResponseUnknown& out, Decoder& d);
void encode_value(const CreateElicitationResponseUnknown& value, Json& json);
bool decode_value(const Json& json, ElicitationContentValue& out, Decoder& d);
void encode_value(const ElicitationContentValue& value, Json& json);
bool decode_value(const Json& json, ElicitationAcceptAction& out, Decoder& d);
void encode_value(const ElicitationAcceptAction& value, Json& json);
bool decode_value(const Json& json, CreateElicitationResponseAction& out, Decoder& d);
void encode_value(const CreateElicitationResponseAction& value, Json& json);
bool decode_value(const Json& json, CreateElicitationResponse& out, Decoder& d);
void encode_value(const CreateElicitationResponse& value, Json& json);
bool decode_value(const Json& json, EnvVariable& out, Decoder& d);
void encode_value(const EnvVariable& value, Json& json);
bool decode_value(const Json& json, CreateTerminalRequest& out, Decoder& d);
void encode_value(const CreateTerminalRequest& value, Json& json);
bool decode_value(const Json& json, CreateTerminalResponse& out, Decoder& d);
void encode_value(const CreateTerminalResponse& value, Json& json);
bool decode_value(const Json& json, CurrentModeUpdate& out, Decoder& d);
void encode_value(const CurrentModeUpdate& value, Json& json);
bool decode_value(const Json& json, DeleteSessionRequest& out, Decoder& d);
void encode_value(const DeleteSessionRequest& value, Json& json);
bool decode_value(const Json& json, DeleteSessionResponse& out, Decoder& d);
void encode_value(const DeleteSessionResponse& value, Json& json);
bool decode_value(const Json& json, Diff& out, Decoder& d);
void encode_value(const Diff& value, Json& json);
bool decode_value(const Json& json, Error& out, Decoder& d);
void encode_value(const Error& value, Json& json);
bool decode_value(const Json& json, ErrorStopReason& out, Decoder& d);
void encode_value(const ErrorStopReason& value, Json& json);
bool decode_value(const Json& json, HttpHeader& out, Decoder& d);
void encode_value(const HttpHeader& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdateCancelled& out, Decoder& d);
void encode_value(const IdleStateUpdateCancelled& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdateEndTurn& out, Decoder& d);
void encode_value(const IdleStateUpdateEndTurn& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdateMaxTokens& out, Decoder& d);
void encode_value(const IdleStateUpdateMaxTokens& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdateMaxTurnRequests& out, Decoder& d);
void encode_value(const IdleStateUpdateMaxTurnRequests& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdateNone& out, Decoder& d);
void encode_value(const IdleStateUpdateNone& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdateRefusal& out, Decoder& d);
void encode_value(const IdleStateUpdateRefusal& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdateUnknown& out, Decoder& d);
void encode_value(const IdleStateUpdateUnknown& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdateStopReason& out, Decoder& d);
void encode_value(const IdleStateUpdateStopReason& value, Json& json);
bool decode_value(const Json& json, IdleStateUpdate& out, Decoder& d);
void encode_value(const IdleStateUpdate& value, Json& json);
bool decode_value(const Json& json, Implementation& out, Decoder& d);
void encode_value(const Implementation& value, Json& json);
bool decode_value(const Json& json, InitializeRequest& out, Decoder& d);
void encode_value(const InitializeRequest& value, Json& json);
bool decode_value(const Json& json, InitializeResponse& out, Decoder& d);
void encode_value(const InitializeResponse& value, Json& json);
bool decode_value(const Json& json, KillTerminalRequest& out, Decoder& d);
void encode_value(const KillTerminalRequest& value, Json& json);
bool decode_value(const Json& json, KillTerminalResponse& out, Decoder& d);
void encode_value(const KillTerminalResponse& value, Json& json);
bool decode_value(const Json& json, ListSessionsRequest& out, Decoder& d);
void encode_value(const ListSessionsRequest& value, Json& json);
bool decode_value(const Json& json, SessionInfo& out, Decoder& d);
void encode_value(const SessionInfo& value, Json& json);
bool decode_value(const Json& json, ListSessionsResponse& out, Decoder& d);
void encode_value(const ListSessionsResponse& value, Json& json);
bool decode_value(const Json& json, McpServerHttp& out, Decoder& d);
void encode_value(const McpServerHttp& value, Json& json);
bool decode_value(const Json& json, McpServerSse& out, Decoder& d);
void encode_value(const McpServerSse& value, Json& json);
bool decode_value(const Json& json, McpServerStdio& out, Decoder& d);
void encode_value(const McpServerStdio& value, Json& json);
bool decode_value(const Json& json, McpServer& out, Decoder& d);
void encode_value(const McpServer& value, Json& json);
bool decode_value(const Json& json, SystemPrompt& out, Decoder& d);
void encode_value(const SystemPrompt& value, Json& json);
bool decode_value(const Json& json, LoadSessionRequest& out, Decoder& d);
void encode_value(const LoadSessionRequest& value, Json& json);
bool decode_value(const Json& json, SessionMode& out, Decoder& d);
void encode_value(const SessionMode& value, Json& json);
bool decode_value(const Json& json, SessionModeState& out, Decoder& d);
void encode_value(const SessionModeState& value, Json& json);
bool decode_value(const Json& json, LoadSessionResponse& out, Decoder& d);
void encode_value(const LoadSessionResponse& value, Json& json);
bool decode_value(const Json& json, LogoutRequest& out, Decoder& d);
void encode_value(const LogoutRequest& value, Json& json);
bool decode_value(const Json& json, LogoutResponse& out, Decoder& d);
void encode_value(const LogoutResponse& value, Json& json);
bool decode_value(const Json& json, NewSessionRequest& out, Decoder& d);
void encode_value(const NewSessionRequest& value, Json& json);
bool decode_value(const Json& json, NewSessionResponse& out, Decoder& d);
void encode_value(const NewSessionResponse& value, Json& json);
bool decode_value(const Json& json, Notice& out, Decoder& d);
void encode_value(const Notice& value, Json& json);
bool decode_value(const Json& json, PermissionOption& out, Decoder& d);
void encode_value(const PermissionOption& value, Json& json);
bool decode_value(const Json& json, PlanEntry& out, Decoder& d);
void encode_value(const PlanEntry& value, Json& json);
bool decode_value(const Json& json, Plan& out, Decoder& d);
void encode_value(const Plan& value, Json& json);
bool decode_value(const Json& json, PlanItems& out, Decoder& d);
void encode_value(const PlanItems& value, Json& json);
bool decode_value(const Json& json, PlanMarkdown& out, Decoder& d);
void encode_value(const PlanMarkdown& value, Json& json);
bool decode_value(const Json& json, PlanRemoved& out, Decoder& d);
void encode_value(const PlanRemoved& value, Json& json);
bool decode_value(const Json& json, PlanUpdateContent& out, Decoder& d);
void encode_value(const PlanUpdateContent& value, Json& json);
bool decode_value(const Json& json, PlanUpdate& out, Decoder& d);
void encode_value(const PlanUpdate& value, Json& json);
bool decode_value(const Json& json, PromptRequest& out, Decoder& d);
void encode_value(const PromptRequest& value, Json& json);
bool decode_value(const Json& json, PromptResponse& out, Decoder& d);
void encode_value(const PromptResponse& value, Json& json);
bool decode_value(const Json& json, ReadTextFileRequest& out, Decoder& d);
void encode_value(const ReadTextFileRequest& value, Json& json);
bool decode_value(const Json& json, ReadTextFileResponse& out, Decoder& d);
void encode_value(const ReadTextFileResponse& value, Json& json);
bool decode_value(const Json& json, ReleaseTerminalRequest& out, Decoder& d);
void encode_value(const ReleaseTerminalRequest& value, Json& json);
bool decode_value(const Json& json, ReleaseTerminalResponse& out, Decoder& d);
void encode_value(const ReleaseTerminalResponse& value, Json& json);
bool decode_value(const Json& json, RequestPermissionOutcomeCancelled& out, Decoder& d);
void encode_value(const RequestPermissionOutcomeCancelled& value, Json& json);
bool decode_value(const Json& json, SelectedPermissionOutcome& out, Decoder& d);
void encode_value(const SelectedPermissionOutcome& value, Json& json);
bool decode_value(const Json& json, RequestPermissionOutcome& out, Decoder& d);
void encode_value(const RequestPermissionOutcome& value, Json& json);
bool decode_value(const Json& json, SessionReference& out, Decoder& d);
void encode_value(const SessionReference& value, Json& json);
bool decode_value(const Json& json, Terminal& out, Decoder& d);
void encode_value(const Terminal& value, Json& json);
bool decode_value(const Json& json, ToolCallContentUnknown& out, Decoder& d);
void encode_value(const ToolCallContentUnknown& value, Json& json);
bool decode_value(const Json& json, ToolCallContent& out, Decoder& d);
void encode_value(const ToolCallContent& value, Json& json);
bool decode_value(const Json& json, ToolCallLocation& out, Decoder& d);
void encode_value(const ToolCallLocation& value, Json& json);
bool decode_value(const Json& json, ToolCallUpdate& out, Decoder& d);
void encode_value(const ToolCallUpdate& value, Json& json);
bool decode_value(const Json& json, RequestPermissionRequest& out, Decoder& d);
void encode_value(const RequestPermissionRequest& value, Json& json);
bool decode_value(const Json& json, RequestPermissionResponse& out, Decoder& d);
void encode_value(const RequestPermissionResponse& value, Json& json);
bool decode_value(const Json& json, RequiresActionStateUpdate& out, Decoder& d);
void encode_value(const RequiresActionStateUpdate& value, Json& json);
bool decode_value(const Json& json, ResumeSessionRequest& out, Decoder& d);
void encode_value(const ResumeSessionRequest& value, Json& json);
bool decode_value(const Json& json, ResumeSessionResponse& out, Decoder& d);
void encode_value(const ResumeSessionResponse& value, Json& json);
bool decode_value(const Json& json, RunningStateUpdate& out, Decoder& d);
void encode_value(const RunningStateUpdate& value, Json& json);
bool decode_value(const Json& json, SessionCancelCapabilities& out, Decoder& d);
void encode_value(const SessionCancelCapabilities& value, Json& json);
bool decode_value(const Json& json, SessionInfoUpdate& out, Decoder& d);
void encode_value(const SessionInfoUpdate& value, Json& json);
bool decode_value(const Json& json, SessionMessage& out, Decoder& d);
void encode_value(const SessionMessage& value, Json& json);
bool decode_value(const Json& json, SessionMessageChunk& out, Decoder& d);
void encode_value(const SessionMessageChunk& value, Json& json);
bool decode_value(const Json& json, SessionUpdateUnknown& out, Decoder& d);
void encode_value(const SessionUpdateUnknown& value, Json& json);
bool decode_value(const Json& json, StateUpdateUnknown& out, Decoder& d);
void encode_value(const StateUpdateUnknown& value, Json& json);
bool decode_value(const Json& json, UnknownStateUpdate& out, Decoder& d);
void encode_value(const UnknownStateUpdate& value, Json& json);
bool decode_value(const Json& json, StateUpdate& out, Decoder& d);
void encode_value(const StateUpdate& value, Json& json);
bool decode_value(const Json& json, SubagentSessionCapabilities& out, Decoder& d);
void encode_value(const SubagentSessionCapabilities& value, Json& json);
bool decode_value(const Json& json, SubagentUpdate& out, Decoder& d);
void encode_value(const SubagentUpdate& value, Json& json);
bool decode_value(const Json& json, ToolCall& out, Decoder& d);
void encode_value(const ToolCall& value, Json& json);
bool decode_value(const Json& json, UsageUpdate& out, Decoder& d);
void encode_value(const UsageUpdate& value, Json& json);
bool decode_value(const Json& json, UserMessageChunk& out, Decoder& d);
void encode_value(const UserMessageChunk& value, Json& json);
bool decode_value(const Json& json, SessionUpdate& out, Decoder& d);
void encode_value(const SessionUpdate& value, Json& json);
bool decode_value(const Json& json, SessionNotification& out, Decoder& d);
void encode_value(const SessionNotification& value, Json& json);
bool decode_value(const Json& json, SetSessionConfigOptionRequestBoolean& out, Decoder& d);
void encode_value(const SetSessionConfigOptionRequestBoolean& value, Json& json);
bool decode_value(const Json& json, SetSessionConfigOptionRequestValueId& out, Decoder& d);
void encode_value(const SetSessionConfigOptionRequestValueId& value, Json& json);
bool decode_value(const Json& json, SetSessionConfigOptionRequestValue& out, Decoder& d);
void encode_value(const SetSessionConfigOptionRequestValue& value, Json& json);
bool decode_value(const Json& json, SetSessionConfigOptionRequest& out, Decoder& d);
void encode_value(const SetSessionConfigOptionRequest& value, Json& json);
bool decode_value(const Json& json, SetSessionConfigOptionResponse& out, Decoder& d);
void encode_value(const SetSessionConfigOptionResponse& value, Json& json);
bool decode_value(const Json& json, SetSessionModeRequest& out, Decoder& d);
void encode_value(const SetSessionModeRequest& value, Json& json);
bool decode_value(const Json& json, SetSessionModeResponse& out, Decoder& d);
void encode_value(const SetSessionModeResponse& value, Json& json);
bool decode_value(const Json& json, TerminalExitStatus& out, Decoder& d);
void encode_value(const TerminalExitStatus& value, Json& json);
bool decode_value(const Json& json, TerminalOutputRequest& out, Decoder& d);
void encode_value(const TerminalOutputRequest& value, Json& json);
bool decode_value(const Json& json, TerminalOutputResponse& out, Decoder& d);
void encode_value(const TerminalOutputResponse& value, Json& json);
bool decode_value(const Json& json, WaitForTerminalExitRequest& out, Decoder& d);
void encode_value(const WaitForTerminalExitRequest& value, Json& json);
bool decode_value(const Json& json, WaitForTerminalExitResponse& out, Decoder& d);
void encode_value(const WaitForTerminalExitResponse& value, Json& json);
bool decode_value(const Json& json, WriteTextFileRequest& out, Decoder& d);
void encode_value(const WriteTextFileRequest& value, Json& json);
bool decode_value(const Json& json, WriteTextFileResponse& out, Decoder& d);
void encode_value(const WriteTextFileResponse& value, Json& json);

// --- Templates -------------------------------------------------------------------------------

template <class I>
    requires(std::is_integral_v<I> && !std::is_same_v<I, bool>)
bool decode_value(const Json& json, I& out, Decoder& d);
template <class E>
    requires std::is_enum_v<E>
bool decode_value(const Json& json, E& out, Decoder& d);
template <class Tag>
bool decode_value(const Json& json, core::StrongId<Tag>& out, Decoder& d);
template <class E>
bool decode_value(const Json& json, core::ExtensibleEnum<E>& out, Decoder& d);
template <class T>
bool decode_value(const Json& json, std::vector<T>& out, Decoder& d);
template <class T>
bool decode_value(const Json& json, std::map<std::string, T>& out, Decoder& d);

template <class I>
    requires(std::is_integral_v<I> && !std::is_same_v<I, bool>)
void encode_value(I value, Json& json);
template <class E>
    requires std::is_enum_v<E>
void encode_value(E value, Json& json);
template <class Tag>
void encode_value(const core::StrongId<Tag>& value, Json& json);
template <class E>
void encode_value(const core::ExtensibleEnum<E>& value, Json& json);
template <class T>
void encode_value(const std::vector<T>& value, Json& json);
template <class T>
void encode_value(const std::map<std::string, T>& value, Json& json);

template <class I>
    requires(std::is_integral_v<I> && !std::is_same_v<I, bool>)
bool decode_value(const Json& json, I& out, Decoder& d) {
    if (json.is_number_unsigned()) {
        const auto value = json.get<std::uint64_t>();
        if (value > static_cast<std::uint64_t>(std::numeric_limits<I>::max())) {
            return d.fail("inteiro fora da faixa");
        }
        out = static_cast<I>(value);
        return true;
    }
    if (json.is_number_integer()) {
        const auto value = json.get<std::int64_t>();
        if constexpr (std::is_unsigned_v<I>) {
            if (value < 0 || static_cast<std::uint64_t>(value) > std::numeric_limits<I>::max()) {
                return d.fail("inteiro fora da faixa");
            }
        } else {
            if (value < static_cast<std::int64_t>(std::numeric_limits<I>::min())
                || value > static_cast<std::int64_t>(std::numeric_limits<I>::max())) {
                return d.fail("inteiro fora da faixa");
            }
        }
        out = static_cast<I>(value);
        return true;
    }
    return d.fail("esperado inteiro");
}

template <class E>
    requires std::is_enum_v<E>
bool decode_value(const Json& json, E& out, Decoder& d) {
    if (!json.is_string()) {
        return d.fail("esperado string");
    }
    const auto known = core::EnumTraits<E>::from_wire(json.get_ref<const std::string&>());
    if (!known.has_value()) {
        return d.fail("valor de enum desconhecido");
    }
    out = known.value();
    return true;
}

template <class Tag>
bool decode_value(const Json& json, core::StrongId<Tag>& out, Decoder& d) {
    if (!json.is_string()) {
        return d.fail("esperado string");
    }
    out = core::StrongId<Tag>{json.get<std::string>()};
    return true;
}

template <class E>
bool decode_value(const Json& json, core::ExtensibleEnum<E>& out, Decoder& d) {
    if (!json.is_string()) {
        return d.fail("esperado string");
    }
    out = core::ExtensibleEnum<E>::from_wire(json.get_ref<const std::string&>());
    return true;
}

template <class T>
bool decode_value(const Json& json, std::vector<T>& out, Decoder& d) {
    if (!json.is_array()) {
        return d.fail("esperado array");
    }
    out.clear();
    out.reserve(json.size());
    for (std::size_t i = 0; i < json.size(); ++i) {
        const PathScope scope{d.ctx, i};
        T item{};
        if (!decode_value(json[i], item, d)) {
            return false;
        }
        out.push_back(std::move(item));
    }
    return true;
}

/// x-deserialize-skip-invalid-items: item inválido é descartado com aviso.
template <class T>
bool decode_vector_skipping(const Json& json, std::vector<T>& out, Decoder& d) {
    if (!json.is_array()) {
        return d.fail("esperado array");
    }
    out.clear();
    for (std::size_t i = 0; i < json.size(); ++i) {
        const PathScope scope{d.ctx, i};
        const auto mark = d.ctx.warning_count();
        T item{};
        if (decode_value(json[i], item, d)) {
            out.push_back(std::move(item));
        } else {
            d.error.reset();
            d.ctx.drop_warnings_from(mark);
            d.ctx.warn("item inválido descartado (x-deserialize-skip-invalid-items)");
        }
    }
    return true;
}

template <class T>
bool decode_value(const Json& json, std::map<std::string, T>& out, Decoder& d) {
    if (!json.is_object()) {
        return d.fail("esperado objeto");
    }
    out.clear();
    for (const auto& [key, item] : json.items()) {
        const PathScope scope{d.ctx, key};
        T value{};
        if (!decode_value(item, value, d)) {
            return false;
        }
        out.emplace(key, std::move(value));
    }
    return true;
}

template <class I>
    requires(std::is_integral_v<I> && !std::is_same_v<I, bool>)
void encode_value(I value, Json& json) {
    json = value;
}

template <class E>
    requires std::is_enum_v<E>
void encode_value(E value, Json& json) {
    json = core::EnumTraits<E>::to_wire(value);
}

template <class Tag>
void encode_value(const core::StrongId<Tag>& value, Json& json) {
    json = value.value();
}

template <class E>
void encode_value(const core::ExtensibleEnum<E>& value, Json& json) {
    json = value.wire();
}

template <class T>
void encode_value(const std::vector<T>& value, Json& json) {
    json = Json::array();
    for (const auto& item : value) {
        Json element;
        encode_value(item, element);
        json.push_back(std::move(element));
    }
}

template <class T>
void encode_value(const std::map<std::string, T>& value, Json& json) {
    json = Json::object();
    for (const auto& [key, item] : value) {
        encode_value(item, json[key]);
    }
}

// --- Campos ----------------------------------------------------------------------------------

template <class T>
struct is_vector : std::false_type {};
template <class T>
struct is_vector<std::vector<T>> : std::true_type {};

template <class T>
bool read_present(const Json& json, T& out, Decoder& d, FieldFlags flags) {
    const auto mark = d.ctx.warning_count();
    bool ok = false;
    if constexpr (is_vector<T>::value) {
        ok = flags.skip_invalid_items ? decode_vector_skipping(json, out, d)
                                      : decode_value(json, out, d);
    } else {
        ok = decode_value(json, out, d);
    }
    if (!ok && flags.default_on_error) {
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
        d.ctx.warn("valor inválido substituído pelo padrão (x-deserialize-default-on-error)");
        out = T{};
        return true;
    }
    return ok;
}

template <class T>
bool read_required(const Json& object, std::string_view key, T& out, Decoder& d,
                   FieldFlags flags) {
    const PathScope scope{d.ctx, key};
    const auto it = object.find(key);
    if (it == object.end()) {
        if (flags.default_on_error) {
            d.ctx.warn("campo obrigatório ausente; usando o padrão (x-deserialize-default-on-error)");
            out = T{};
            return true;
        }
        return d.fail("campo obrigatório ausente");
    }
    if (it->is_null() && flags.default_on_null) {
        out = T{};
        return true;
    }
    return read_present(*it, out, d, flags);
}

template <class T>
bool read_optional(const Json& object, std::string_view key, std::optional<T>& out, Decoder& d,
                   FieldFlags flags) {
    const auto it = object.find(key);
    if (it == object.end() || it->is_null()) {
        out.reset();
        return true;
    }
    const PathScope scope{d.ctx, key};
    const auto mark = d.ctx.warning_count();
    T value{};
    if (read_present(*it, value, d, FieldFlags{.skip_invalid_items = flags.skip_invalid_items})) {
        out = std::move(value);
        return true;
    }
    if (flags.default_on_error) {
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
        d.ctx.warn("valor inválido descartado (x-deserialize-default-on-error)");
        out.reset();
        return true;
    }
    return false;
}

/// União embutida opcional: ausente quando o discriminador está ausente ou é null.
template <class U>
bool read_embedded_optional(const Json& object, std::string_view key, std::optional<U>& out,
                            Decoder& d, FieldFlags flags) {
    const auto it = object.find(key);
    if (it == object.end() || it->is_null()) {
        out.reset();
        return true;
    }
    const auto mark = d.ctx.warning_count();
    U value{};
    if (decode_value(object, value, d)) {
        out = std::move(value);
        return true;
    }
    if (flags.default_on_error) {
        d.error.reset();
        d.ctx.drop_warnings_from(mark);
        const PathScope scope{d.ctx, key};
        d.ctx.warn("valor inválido descartado (x-deserialize-default-on-error)");
        out.reset();
        return true;
    }
    return false;
}

template <class T>
void write_field(Json& object, std::string_view key, const T& value) {
    encode_value(value, object[std::string{key}]);
}

/// Opcionais vazios são omitidos; nunca se emite null (REQ-SCH-6).
template <class T>
void write_optional(Json& object, std::string_view key, const std::optional<T>& value) {
    if (value.has_value()) {
        encode_value(value.value(), object[std::string{key}]);
    }
}

/// Codifica uma união embutida e copia seus campos para `object`.
template <class U>
void merge_into(Json& object, const U& value) {
    Json fields;
    encode_value(value, fields);
    if (fields.is_object()) {
        for (auto& [key, item] : fields.items()) {
            if (!object.contains(key)) {
                object[key] = std::move(item);
            }
        }
    }
}

} // namespace acp::schema::detail

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): definições repetitivas
#define ACP_SCHEMA_DEFINE_CODEC(T)                                                            \
    acp::core::Result<T> acp::rpc::Codec<T>::decode(const JsonValue& json,                     \
                                                    DecodeContext& context) {                  \
        T out{};                                                                               \
        acp::schema::detail::Decoder decoder{context, std::nullopt};                           \
        if (!acp::schema::detail::decode_value(json.json, out, decoder)) {                     \
            return std::unexpected(decoder.error.value_or(context.error("valor inválido")));   \
        }                                                                                      \
        return out;                                                                            \
    }                                                                                          \
    void acp::rpc::Codec<T>::encode(const T& value, JsonValue& json) {                         \
        acp::schema::detail::encode_value(value, json.json);                                   \
    }
