// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
// T3.7: decode(encode(x)) == x para todos os tipos gerados (REQ-SCH-7).

#include "acp/schema/schema.hpp"

#include "core/json_impl.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

namespace {

acp::core::RawJson raw_sample() {
    return acp::core::RawJson::parse(R"({"k":[1,"v",{"n":null}]})").value();
}

template <class T>
void check_roundtrip(const T& value) {
    acp::rpc::JsonValue json;
    acp::rpc::Codec<T>::encode(value, json);
    acp::rpc::DecodeContext context;
    auto back = acp::rpc::Codec<T>::decode(json, context);
    INFO(json.json.dump());
    REQUIRE(back.has_value());
    CHECK(*back == value);
    CHECK(context.warnings().empty());
}

acp::schema::LogoutCapabilities full_LogoutCapabilities();
acp::schema::AgentAuthCapabilities full_AgentAuthCapabilities();
acp::schema::McpCapabilities full_McpCapabilities();
acp::schema::PromptCapabilities full_PromptCapabilities();
acp::schema::SessionAdditionalDirectoriesCapabilities full_SessionAdditionalDirectoriesCapabilities();
acp::schema::SessionCloseCapabilities full_SessionCloseCapabilities();
acp::schema::SessionDeleteCapabilities full_SessionDeleteCapabilities();
acp::schema::SessionListCapabilities full_SessionListCapabilities();
acp::schema::SessionResumeCapabilities full_SessionResumeCapabilities();
acp::schema::SessionSystemPromptOverrideCapabilities full_SessionSystemPromptOverrideCapabilities();
acp::schema::SessionSystemPromptModeCapabilities full_SessionSystemPromptModeCapabilities();
acp::schema::SessionSystemPromptCapabilities full_SessionSystemPromptCapabilities();
acp::schema::SessionCapabilities full_SessionCapabilities();
acp::schema::AgentCapabilities full_AgentCapabilities();
acp::schema::Annotations full_Annotations();
acp::schema::AudioContent full_AudioContent();
acp::schema::ContentBlockUnknown full_ContentBlockUnknown();
acp::schema::BlobResourceContents full_BlobResourceContents();
acp::schema::TextResourceContents full_TextResourceContents();
std::vector<acp::schema::EmbeddedResourceResource> all_EmbeddedResourceResource();
acp::schema::EmbeddedResource full_EmbeddedResource();
acp::schema::ImageContent full_ImageContent();
acp::schema::ResourceLink full_ResourceLink();
acp::schema::TextContent full_TextContent();
std::vector<acp::schema::ContentBlock> all_ContentBlock();
acp::schema::ContentChunk full_ContentChunk();
acp::schema::AgentMessageChunk full_AgentMessageChunk();
acp::schema::AgentThoughtChunk full_AgentThoughtChunk();
acp::schema::AuthCapabilities full_AuthCapabilities();
acp::schema::AuthMethodAgent full_AuthMethodAgent();
acp::schema::AuthMethodTerminal full_AuthMethodTerminal();
std::vector<acp::schema::AuthMethod> all_AuthMethod();
acp::schema::AuthenticateRequest full_AuthenticateRequest();
acp::schema::AuthenticateResponse full_AuthenticateResponse();
acp::schema::UnstructuredCommandInput full_UnstructuredCommandInput();
std::vector<acp::schema::AvailableCommandInput> all_AvailableCommandInput();
acp::schema::AvailableCommand full_AvailableCommand();
acp::schema::AvailableCommandsUpdate full_AvailableCommandsUpdate();
acp::schema::BooleanConfigOptionCapabilities full_BooleanConfigOptionCapabilities();
acp::schema::BooleanPropertySchema full_BooleanPropertySchema();
acp::schema::CancelNotification full_CancelNotification();
std::vector<acp::schema::RequestId> all_RequestId();
acp::schema::CancelRequestNotification full_CancelRequestNotification();
acp::schema::CompactionCapabilities full_CompactionCapabilities();
acp::schema::NoticeCapabilities full_NoticeCapabilities();
acp::schema::SessionConfigOptionsCapabilities full_SessionConfigOptionsCapabilities();
acp::schema::ClientSessionCapabilities full_ClientSessionCapabilities();
acp::schema::ElicitationFormCapabilities full_ElicitationFormCapabilities();
acp::schema::ElicitationUrlCapabilities full_ElicitationUrlCapabilities();
acp::schema::ElicitationCapabilities full_ElicitationCapabilities();
acp::schema::FileSystemCapabilities full_FileSystemCapabilities();
acp::schema::PlanCapabilities full_PlanCapabilities();
acp::schema::SubagentCapabilities full_SubagentCapabilities();
acp::schema::ClientCapabilities full_ClientCapabilities();
acp::schema::CloseSessionRequest full_CloseSessionRequest();
acp::schema::CloseSessionResponse full_CloseSessionResponse();
acp::schema::CompactionSummaryChunk full_CompactionSummaryChunk();
acp::schema::CompactionUpdate full_CompactionUpdate();
acp::schema::CompleteElicitationNotification full_CompleteElicitationNotification();
acp::schema::SessionConfigBoolean full_SessionConfigBoolean();
acp::schema::SessionConfigSelectOption full_SessionConfigSelectOption();
acp::schema::SessionConfigSelectGroup full_SessionConfigSelectGroup();
std::vector<acp::schema::SessionConfigSelectOptions> all_SessionConfigSelectOptions();
acp::schema::SessionConfigSelect full_SessionConfigSelect();
std::vector<acp::schema::SessionConfigOptionKind> all_SessionConfigOptionKind();
acp::schema::SessionConfigOption full_SessionConfigOption();
acp::schema::ConfigOptionUpdate full_ConfigOptionUpdate();
acp::schema::Content full_Content();
acp::schema::Cost full_Cost();
acp::schema::CreateElicitationRequestUnknown full_CreateElicitationRequestUnknown();
acp::schema::ElicitationRequestScope full_ElicitationRequestScope();
acp::schema::ElicitationSessionScope full_ElicitationSessionScope();
std::vector<acp::schema::ElicitationFormModeScope> all_ElicitationFormModeScope();
acp::schema::ElicitationPropertySchemaUnknown full_ElicitationPropertySchemaUnknown();
acp::schema::IntegerPropertySchema full_IntegerPropertySchema();
acp::schema::MultiSelectItemsUnknown full_MultiSelectItemsUnknown();
acp::schema::StringMultiSelectItems full_StringMultiSelectItems();
acp::schema::EnumOption full_EnumOption();
acp::schema::TitledMultiSelectItems full_TitledMultiSelectItems();
std::vector<acp::schema::MultiSelectItems> all_MultiSelectItems();
acp::schema::MultiSelectPropertySchema full_MultiSelectPropertySchema();
acp::schema::NumberPropertySchema full_NumberPropertySchema();
acp::schema::StringPropertySchema full_StringPropertySchema();
std::vector<acp::schema::ElicitationPropertySchema> all_ElicitationPropertySchema();
acp::schema::ElicitationSchema full_ElicitationSchema();
acp::schema::ElicitationFormMode full_ElicitationFormMode();
acp::schema::ElicitationUrlMode full_ElicitationUrlMode();
std::vector<acp::schema::CreateElicitationRequestMode> all_CreateElicitationRequestMode();
acp::schema::CreateElicitationRequest full_CreateElicitationRequest();
acp::schema::CreateElicitationResponseCancel full_CreateElicitationResponseCancel();
acp::schema::CreateElicitationResponseDecline full_CreateElicitationResponseDecline();
acp::schema::CreateElicitationResponseUnknown full_CreateElicitationResponseUnknown();
std::vector<acp::schema::ElicitationContentValue> all_ElicitationContentValue();
acp::schema::ElicitationAcceptAction full_ElicitationAcceptAction();
std::vector<acp::schema::CreateElicitationResponseAction> all_CreateElicitationResponseAction();
acp::schema::CreateElicitationResponse full_CreateElicitationResponse();
acp::schema::EnvVariable full_EnvVariable();
acp::schema::CreateTerminalRequest full_CreateTerminalRequest();
acp::schema::CreateTerminalResponse full_CreateTerminalResponse();
acp::schema::CurrentModeUpdate full_CurrentModeUpdate();
acp::schema::DeleteSessionRequest full_DeleteSessionRequest();
acp::schema::DeleteSessionResponse full_DeleteSessionResponse();
acp::schema::Diff full_Diff();
acp::schema::Error full_Error();
acp::schema::ErrorStopReason full_ErrorStopReason();
acp::schema::HttpHeader full_HttpHeader();
acp::schema::IdleStateUpdateCancelled full_IdleStateUpdateCancelled();
acp::schema::IdleStateUpdateEndTurn full_IdleStateUpdateEndTurn();
acp::schema::IdleStateUpdateMaxTokens full_IdleStateUpdateMaxTokens();
acp::schema::IdleStateUpdateMaxTurnRequests full_IdleStateUpdateMaxTurnRequests();
acp::schema::IdleStateUpdateNone full_IdleStateUpdateNone();
acp::schema::IdleStateUpdateRefusal full_IdleStateUpdateRefusal();
acp::schema::IdleStateUpdateUnknown full_IdleStateUpdateUnknown();
std::vector<acp::schema::IdleStateUpdateStopReason> all_IdleStateUpdateStopReason();
acp::schema::IdleStateUpdate full_IdleStateUpdate();
acp::schema::Implementation full_Implementation();
acp::schema::InitializeRequest full_InitializeRequest();
acp::schema::InitializeResponse full_InitializeResponse();
acp::schema::KillTerminalRequest full_KillTerminalRequest();
acp::schema::KillTerminalResponse full_KillTerminalResponse();
acp::schema::ListSessionsRequest full_ListSessionsRequest();
acp::schema::SessionInfo full_SessionInfo();
acp::schema::ListSessionsResponse full_ListSessionsResponse();
acp::schema::McpServerHttp full_McpServerHttp();
acp::schema::McpServerSse full_McpServerSse();
acp::schema::McpServerStdio full_McpServerStdio();
std::vector<acp::schema::McpServer> all_McpServer();
acp::schema::SystemPrompt full_SystemPrompt();
acp::schema::LoadSessionRequest full_LoadSessionRequest();
acp::schema::SessionMode full_SessionMode();
acp::schema::SessionModeState full_SessionModeState();
acp::schema::LoadSessionResponse full_LoadSessionResponse();
acp::schema::LogoutRequest full_LogoutRequest();
acp::schema::LogoutResponse full_LogoutResponse();
acp::schema::NewSessionRequest full_NewSessionRequest();
acp::schema::NewSessionResponse full_NewSessionResponse();
acp::schema::Notice full_Notice();
acp::schema::PermissionOption full_PermissionOption();
acp::schema::PlanEntry full_PlanEntry();
acp::schema::Plan full_Plan();
acp::schema::PlanItems full_PlanItems();
acp::schema::PlanMarkdown full_PlanMarkdown();
acp::schema::PlanRemoved full_PlanRemoved();
std::vector<acp::schema::PlanUpdateContent> all_PlanUpdateContent();
acp::schema::PlanUpdate full_PlanUpdate();
acp::schema::PromptRequest full_PromptRequest();
acp::schema::PromptResponse full_PromptResponse();
acp::schema::ReadTextFileRequest full_ReadTextFileRequest();
acp::schema::ReadTextFileResponse full_ReadTextFileResponse();
acp::schema::ReleaseTerminalRequest full_ReleaseTerminalRequest();
acp::schema::ReleaseTerminalResponse full_ReleaseTerminalResponse();
acp::schema::RequestPermissionOutcomeCancelled full_RequestPermissionOutcomeCancelled();
acp::schema::SelectedPermissionOutcome full_SelectedPermissionOutcome();
std::vector<acp::schema::RequestPermissionOutcome> all_RequestPermissionOutcome();
acp::schema::SessionReference full_SessionReference();
acp::schema::Terminal full_Terminal();
acp::schema::ToolCallContentUnknown full_ToolCallContentUnknown();
std::vector<acp::schema::ToolCallContent> all_ToolCallContent();
acp::schema::ToolCallLocation full_ToolCallLocation();
acp::schema::ToolCallUpdate full_ToolCallUpdate();
acp::schema::RequestPermissionRequest full_RequestPermissionRequest();
acp::schema::RequestPermissionResponse full_RequestPermissionResponse();
acp::schema::RequiresActionStateUpdate full_RequiresActionStateUpdate();
acp::schema::ResumeSessionRequest full_ResumeSessionRequest();
acp::schema::ResumeSessionResponse full_ResumeSessionResponse();
acp::schema::RunningStateUpdate full_RunningStateUpdate();
acp::schema::SessionCancelCapabilities full_SessionCancelCapabilities();
acp::schema::SessionInfoUpdate full_SessionInfoUpdate();
acp::schema::SessionMessage full_SessionMessage();
acp::schema::SessionMessageChunk full_SessionMessageChunk();
acp::schema::SessionUpdateUnknown full_SessionUpdateUnknown();
acp::schema::StateUpdateUnknown full_StateUpdateUnknown();
acp::schema::UnknownStateUpdate full_UnknownStateUpdate();
std::vector<acp::schema::StateUpdate> all_StateUpdate();
acp::schema::SubagentSessionCapabilities full_SubagentSessionCapabilities();
acp::schema::SubagentUpdate full_SubagentUpdate();
acp::schema::ToolCall full_ToolCall();
acp::schema::UsageUpdate full_UsageUpdate();
acp::schema::UserMessageChunk full_UserMessageChunk();
std::vector<acp::schema::SessionUpdate> all_SessionUpdate();
acp::schema::SessionNotification full_SessionNotification();
acp::schema::SetSessionConfigOptionRequestBoolean full_SetSessionConfigOptionRequestBoolean();
acp::schema::SetSessionConfigOptionRequestValueId full_SetSessionConfigOptionRequestValueId();
std::vector<acp::schema::SetSessionConfigOptionRequestValue> all_SetSessionConfigOptionRequestValue();
acp::schema::SetSessionConfigOptionRequest full_SetSessionConfigOptionRequest();
acp::schema::SetSessionConfigOptionResponse full_SetSessionConfigOptionResponse();
acp::schema::SetSessionModeRequest full_SetSessionModeRequest();
acp::schema::SetSessionModeResponse full_SetSessionModeResponse();
acp::schema::TerminalExitStatus full_TerminalExitStatus();
acp::schema::TerminalOutputRequest full_TerminalOutputRequest();
acp::schema::TerminalOutputResponse full_TerminalOutputResponse();
acp::schema::WaitForTerminalExitRequest full_WaitForTerminalExitRequest();
acp::schema::WaitForTerminalExitResponse full_WaitForTerminalExitResponse();
acp::schema::WriteTextFileRequest full_WriteTextFileRequest();
acp::schema::WriteTextFileResponse full_WriteTextFileResponse();

acp::schema::LogoutCapabilities full_LogoutCapabilities() {
    acp::schema::LogoutCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::AgentAuthCapabilities full_AgentAuthCapabilities() {
    acp::schema::AgentAuthCapabilities value{};
    value.logout = full_LogoutCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::McpCapabilities full_McpCapabilities() {
    acp::schema::McpCapabilities value{};
    value.http = true;
    value.sse = true;
    value.meta = raw_sample();
    return value;
}

acp::schema::PromptCapabilities full_PromptCapabilities() {
    acp::schema::PromptCapabilities value{};
    value.image = true;
    value.audio = true;
    value.embedded_context = true;
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionAdditionalDirectoriesCapabilities full_SessionAdditionalDirectoriesCapabilities() {
    acp::schema::SessionAdditionalDirectoriesCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionCloseCapabilities full_SessionCloseCapabilities() {
    acp::schema::SessionCloseCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionDeleteCapabilities full_SessionDeleteCapabilities() {
    acp::schema::SessionDeleteCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionListCapabilities full_SessionListCapabilities() {
    acp::schema::SessionListCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionResumeCapabilities full_SessionResumeCapabilities() {
    acp::schema::SessionResumeCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionSystemPromptOverrideCapabilities full_SessionSystemPromptOverrideCapabilities() {
    acp::schema::SessionSystemPromptOverrideCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionSystemPromptModeCapabilities full_SessionSystemPromptModeCapabilities() {
    acp::schema::SessionSystemPromptModeCapabilities value{};
    value.override = full_SessionSystemPromptOverrideCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionSystemPromptCapabilities full_SessionSystemPromptCapabilities() {
    acp::schema::SessionSystemPromptCapabilities value{};
    value.mode = full_SessionSystemPromptModeCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionCapabilities full_SessionCapabilities() {
    acp::schema::SessionCapabilities value{};
    value.list = full_SessionListCapabilities();
    value.delete_session = full_SessionDeleteCapabilities();
    value.additional_directories = full_SessionAdditionalDirectoriesCapabilities();
    value.system_prompt = full_SessionSystemPromptCapabilities();
    value.resume = full_SessionResumeCapabilities();
    value.close = full_SessionCloseCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::AgentCapabilities full_AgentCapabilities() {
    acp::schema::AgentCapabilities value{};
    value.load_session = true;
    value.prompt_capabilities = full_PromptCapabilities();
    value.mcp_capabilities = full_McpCapabilities();
    value.session_capabilities = full_SessionCapabilities();
    value.auth = full_AgentAuthCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::Annotations full_Annotations() {
    acp::schema::Annotations value{};
    value.audience = std::vector<acp::schema::Role>{acp::schema::Role::user};
    value.last_modified = std::string{"s"};
    value.priority = 1.5;
    value.meta = raw_sample();
    return value;
}

acp::schema::AudioContent full_AudioContent() {
    acp::schema::AudioContent value{};
    value.annotations = full_Annotations();
    value.data = std::string{"s"};
    value.mime_type = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::ContentBlockUnknown full_ContentBlockUnknown() {
    acp::schema::ContentBlockUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"extra\": 1, \"type\": \"x_unknown\"}").value();
    return value;
}

acp::schema::BlobResourceContents full_BlobResourceContents() {
    acp::schema::BlobResourceContents value{};
    value.blob = std::string{"s"};
    value.mime_type = std::string{"s"};
    value.uri = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::TextResourceContents full_TextResourceContents() {
    acp::schema::TextResourceContents value{};
    value.mime_type = std::string{"s"};
    value.text = std::string{"s"};
    value.uri = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::EmbeddedResourceResource> all_EmbeddedResourceResource() {
    return {
        acp::schema::EmbeddedResourceResource{std::in_place_type<acp::schema::TextResourceContents>, full_TextResourceContents()},
        acp::schema::EmbeddedResourceResource{std::in_place_type<acp::schema::BlobResourceContents>, full_BlobResourceContents()},
    };
}

acp::schema::EmbeddedResource full_EmbeddedResource() {
    acp::schema::EmbeddedResource value{};
    value.annotations = full_Annotations();
    value.resource = all_EmbeddedResourceResource().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::ImageContent full_ImageContent() {
    acp::schema::ImageContent value{};
    value.annotations = full_Annotations();
    value.data = std::string{"s"};
    value.mime_type = std::string{"s"};
    value.uri = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::ResourceLink full_ResourceLink() {
    acp::schema::ResourceLink value{};
    value.annotations = full_Annotations();
    value.description = std::string{"s"};
    value.mime_type = std::string{"s"};
    value.name = std::string{"s"};
    value.size = static_cast<std::int64_t>(7);
    value.title = std::string{"s"};
    value.uri = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::TextContent full_TextContent() {
    acp::schema::TextContent value{};
    value.annotations = full_Annotations();
    value.text = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::ContentBlock> all_ContentBlock() {
    return {
        acp::schema::ContentBlock{std::in_place_type<acp::schema::TextContent>, full_TextContent()},
        acp::schema::ContentBlock{std::in_place_type<acp::schema::ImageContent>, full_ImageContent()},
        acp::schema::ContentBlock{std::in_place_type<acp::schema::AudioContent>, full_AudioContent()},
        acp::schema::ContentBlock{std::in_place_type<acp::schema::ResourceLink>, full_ResourceLink()},
        acp::schema::ContentBlock{std::in_place_type<acp::schema::EmbeddedResource>, full_EmbeddedResource()},
        acp::schema::ContentBlock{std::in_place_type<acp::schema::ContentBlockUnknown>, full_ContentBlockUnknown()},
    };
}

acp::schema::ContentChunk full_ContentChunk() {
    acp::schema::ContentChunk value{};
    value.content = all_ContentBlock().front();
    value.message_id = acp::schema::MessageId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::AgentMessageChunk full_AgentMessageChunk() {
    acp::schema::AgentMessageChunk value{};
    static_cast<acp::schema::ContentChunk&>(value) = full_ContentChunk();
    return value;
}

acp::schema::AgentThoughtChunk full_AgentThoughtChunk() {
    acp::schema::AgentThoughtChunk value{};
    static_cast<acp::schema::ContentChunk&>(value) = full_ContentChunk();
    return value;
}

acp::schema::AuthCapabilities full_AuthCapabilities() {
    acp::schema::AuthCapabilities value{};
    value.terminal = true;
    value.meta = raw_sample();
    return value;
}

acp::schema::AuthMethodAgent full_AuthMethodAgent() {
    acp::schema::AuthMethodAgent value{};
    value.id = acp::schema::AuthMethodId{"id-1"};
    value.name = std::string{"s"};
    value.description = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::AuthMethodTerminal full_AuthMethodTerminal() {
    acp::schema::AuthMethodTerminal value{};
    value.id = acp::schema::AuthMethodId{"id-1"};
    value.name = std::string{"s"};
    value.description = std::string{"s"};
    value.args = std::vector<std::string>{std::string{"s"}};
    value.env = std::map<std::string, std::string>{{"k", std::string{"s"}}};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::AuthMethod> all_AuthMethod() {
    return {
        acp::schema::AuthMethod{std::in_place_type<acp::schema::AuthMethodTerminal>, full_AuthMethodTerminal()},
        acp::schema::AuthMethod{std::in_place_type<acp::schema::AuthMethodAgent>, full_AuthMethodAgent()},
    };
}

acp::schema::AuthenticateRequest full_AuthenticateRequest() {
    acp::schema::AuthenticateRequest value{};
    value.method_id = acp::schema::AuthMethodId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::AuthenticateResponse full_AuthenticateResponse() {
    acp::schema::AuthenticateResponse value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::UnstructuredCommandInput full_UnstructuredCommandInput() {
    acp::schema::UnstructuredCommandInput value{};
    value.hint = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::AvailableCommandInput> all_AvailableCommandInput() {
    return {
        acp::schema::AvailableCommandInput{std::in_place_type<acp::schema::UnstructuredCommandInput>, full_UnstructuredCommandInput()},
    };
}

acp::schema::AvailableCommand full_AvailableCommand() {
    acp::schema::AvailableCommand value{};
    value.name = std::string{"s"};
    value.description = std::string{"s"};
    value.input = all_AvailableCommandInput().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::AvailableCommandsUpdate full_AvailableCommandsUpdate() {
    acp::schema::AvailableCommandsUpdate value{};
    value.available_commands = std::vector<acp::schema::AvailableCommand>{full_AvailableCommand()};
    value.meta = raw_sample();
    return value;
}

acp::schema::BooleanConfigOptionCapabilities full_BooleanConfigOptionCapabilities() {
    acp::schema::BooleanConfigOptionCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::BooleanPropertySchema full_BooleanPropertySchema() {
    acp::schema::BooleanPropertySchema value{};
    value.title = std::string{"s"};
    value.description = std::string{"s"};
    value.default_value = true;
    value.meta = raw_sample();
    return value;
}

acp::schema::CancelNotification full_CancelNotification() {
    acp::schema::CancelNotification value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::RequestId> all_RequestId() {
    return {
        acp::schema::RequestId{std::in_place_type<std::nullptr_t>, nullptr},
        acp::schema::RequestId{std::in_place_type<std::int64_t>, static_cast<std::int64_t>(7)},
        acp::schema::RequestId{std::in_place_type<std::string>, std::string{"s"}},
    };
}

acp::schema::CancelRequestNotification full_CancelRequestNotification() {
    acp::schema::CancelRequestNotification value{};
    value.request_id = all_RequestId().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::CompactionCapabilities full_CompactionCapabilities() {
    acp::schema::CompactionCapabilities value{};
    return value;
}

acp::schema::NoticeCapabilities full_NoticeCapabilities() {
    acp::schema::NoticeCapabilities value{};
    return value;
}

acp::schema::SessionConfigOptionsCapabilities full_SessionConfigOptionsCapabilities() {
    acp::schema::SessionConfigOptionsCapabilities value{};
    value.boolean = full_BooleanConfigOptionCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::ClientSessionCapabilities full_ClientSessionCapabilities() {
    acp::schema::ClientSessionCapabilities value{};
    value.compaction = full_CompactionCapabilities();
    value.config_options = full_SessionConfigOptionsCapabilities();
    value.notices = full_NoticeCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::ElicitationFormCapabilities full_ElicitationFormCapabilities() {
    acp::schema::ElicitationFormCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::ElicitationUrlCapabilities full_ElicitationUrlCapabilities() {
    acp::schema::ElicitationUrlCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::ElicitationCapabilities full_ElicitationCapabilities() {
    acp::schema::ElicitationCapabilities value{};
    value.form = full_ElicitationFormCapabilities();
    value.url = full_ElicitationUrlCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::FileSystemCapabilities full_FileSystemCapabilities() {
    acp::schema::FileSystemCapabilities value{};
    value.read_text_file = true;
    value.write_text_file = true;
    value.meta = raw_sample();
    return value;
}

acp::schema::PlanCapabilities full_PlanCapabilities() {
    acp::schema::PlanCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SubagentCapabilities full_SubagentCapabilities() {
    acp::schema::SubagentCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::ClientCapabilities full_ClientCapabilities() {
    acp::schema::ClientCapabilities value{};
    value.fs = full_FileSystemCapabilities();
    value.terminal = true;
    value.session = full_ClientSessionCapabilities();
    value.subagents = full_SubagentCapabilities();
    value.plan = full_PlanCapabilities();
    value.auth = full_AuthCapabilities();
    value.elicitation = full_ElicitationCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::CloseSessionRequest full_CloseSessionRequest() {
    acp::schema::CloseSessionRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::CloseSessionResponse full_CloseSessionResponse() {
    acp::schema::CloseSessionResponse value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::CompactionSummaryChunk full_CompactionSummaryChunk() {
    acp::schema::CompactionSummaryChunk value{};
    value.compaction_id = acp::schema::CompactionId{"id-1"};
    value.content = all_ContentBlock().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::CompactionUpdate full_CompactionUpdate() {
    acp::schema::CompactionUpdate value{};
    value.compaction_id = acp::schema::CompactionId{"id-1"};
    value.status = acp::schema::CompactionStatus::from_wire("x_future");
    value.summary = std::vector<acp::schema::ContentBlock>{all_ContentBlock().front()};
    value.error = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::CompleteElicitationNotification full_CompleteElicitationNotification() {
    acp::schema::CompleteElicitationNotification value{};
    value.elicitation_id = acp::schema::ElicitationId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionConfigBoolean full_SessionConfigBoolean() {
    acp::schema::SessionConfigBoolean value{};
    value.current_value = true;
    return value;
}

acp::schema::SessionConfigSelectOption full_SessionConfigSelectOption() {
    acp::schema::SessionConfigSelectOption value{};
    value.value = acp::schema::SessionConfigValueId{"id-1"};
    value.name = std::string{"s"};
    value.description = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionConfigSelectGroup full_SessionConfigSelectGroup() {
    acp::schema::SessionConfigSelectGroup value{};
    value.group = acp::schema::SessionConfigGroupId{"id-1"};
    value.name = std::string{"s"};
    value.options = std::vector<acp::schema::SessionConfigSelectOption>{full_SessionConfigSelectOption()};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::SessionConfigSelectOptions> all_SessionConfigSelectOptions() {
    return {
        acp::schema::SessionConfigSelectOptions{std::in_place_type<std::vector<acp::schema::SessionConfigSelectOption>>, std::vector<acp::schema::SessionConfigSelectOption>{full_SessionConfigSelectOption()}},
        acp::schema::SessionConfigSelectOptions{std::in_place_type<std::vector<acp::schema::SessionConfigSelectGroup>>, std::vector<acp::schema::SessionConfigSelectGroup>{full_SessionConfigSelectGroup()}},
    };
}

acp::schema::SessionConfigSelect full_SessionConfigSelect() {
    acp::schema::SessionConfigSelect value{};
    value.current_value = acp::schema::SessionConfigValueId{"id-1"};
    value.options = all_SessionConfigSelectOptions().front();
    return value;
}

std::vector<acp::schema::SessionConfigOptionKind> all_SessionConfigOptionKind() {
    return {
        acp::schema::SessionConfigOptionKind{std::in_place_type<acp::schema::SessionConfigSelect>, full_SessionConfigSelect()},
        acp::schema::SessionConfigOptionKind{std::in_place_type<acp::schema::SessionConfigBoolean>, full_SessionConfigBoolean()},
    };
}

acp::schema::SessionConfigOption full_SessionConfigOption() {
    acp::schema::SessionConfigOption value{};
    value.id = acp::schema::SessionConfigId{"id-1"};
    value.name = std::string{"s"};
    value.description = std::string{"s"};
    value.category = acp::schema::SessionConfigOptionCategory::from_wire("x_future");
    value.meta = raw_sample();
    value.kind = all_SessionConfigOptionKind().front();
    return value;
}

acp::schema::ConfigOptionUpdate full_ConfigOptionUpdate() {
    acp::schema::ConfigOptionUpdate value{};
    value.config_options = std::vector<acp::schema::SessionConfigOption>{full_SessionConfigOption()};
    value.meta = raw_sample();
    return value;
}

acp::schema::Content full_Content() {
    acp::schema::Content value{};
    value.content = all_ContentBlock().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::Cost full_Cost() {
    acp::schema::Cost value{};
    value.amount = 1.5;
    value.currency = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::CreateElicitationRequestUnknown full_CreateElicitationRequestUnknown() {
    acp::schema::CreateElicitationRequestUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"extra\": 1, \"mode\": \"x_unknown\"}").value();
    return value;
}

acp::schema::ElicitationRequestScope full_ElicitationRequestScope() {
    acp::schema::ElicitationRequestScope value{};
    value.request_id = all_RequestId().front();
    return value;
}

acp::schema::ElicitationSessionScope full_ElicitationSessionScope() {
    acp::schema::ElicitationSessionScope value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.tool_call_id = acp::schema::ToolCallId{"id-1"};
    return value;
}

std::vector<acp::schema::ElicitationFormModeScope> all_ElicitationFormModeScope() {
    return {
        acp::schema::ElicitationFormModeScope{std::in_place_type<acp::schema::ElicitationSessionScope>, full_ElicitationSessionScope()},
        acp::schema::ElicitationFormModeScope{std::in_place_type<acp::schema::ElicitationRequestScope>, full_ElicitationRequestScope()},
    };
}

acp::schema::ElicitationPropertySchemaUnknown full_ElicitationPropertySchemaUnknown() {
    acp::schema::ElicitationPropertySchemaUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"extra\": 1, \"type\": \"x_unknown\"}").value();
    return value;
}

acp::schema::IntegerPropertySchema full_IntegerPropertySchema() {
    acp::schema::IntegerPropertySchema value{};
    value.title = std::string{"s"};
    value.description = std::string{"s"};
    value.minimum = static_cast<std::int64_t>(7);
    value.maximum = static_cast<std::int64_t>(7);
    value.default_value = static_cast<std::int64_t>(7);
    value.meta = raw_sample();
    return value;
}

acp::schema::MultiSelectItemsUnknown full_MultiSelectItemsUnknown() {
    acp::schema::MultiSelectItemsUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"extra\": 1, \"type\": \"x_unknown\"}").value();
    return value;
}

acp::schema::StringMultiSelectItems full_StringMultiSelectItems() {
    acp::schema::StringMultiSelectItems value{};
    value.enum_values = std::vector<std::string>{std::string{"s"}};
    value.meta = raw_sample();
    return value;
}

acp::schema::EnumOption full_EnumOption() {
    acp::schema::EnumOption value{};
    value.const_value = std::string{"s"};
    value.title = std::string{"s"};
    value.description = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::TitledMultiSelectItems full_TitledMultiSelectItems() {
    acp::schema::TitledMultiSelectItems value{};
    value.any_of = std::vector<acp::schema::EnumOption>{full_EnumOption()};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::MultiSelectItems> all_MultiSelectItems() {
    return {
        acp::schema::MultiSelectItems{std::in_place_type<acp::schema::StringMultiSelectItems>, full_StringMultiSelectItems()},
        acp::schema::MultiSelectItems{std::in_place_type<acp::schema::TitledMultiSelectItems>, full_TitledMultiSelectItems()},
        acp::schema::MultiSelectItems{std::in_place_type<acp::schema::MultiSelectItemsUnknown>, full_MultiSelectItemsUnknown()},
    };
}

acp::schema::MultiSelectPropertySchema full_MultiSelectPropertySchema() {
    acp::schema::MultiSelectPropertySchema value{};
    value.title = std::string{"s"};
    value.description = std::string{"s"};
    value.min_items = static_cast<std::uint64_t>(7);
    value.max_items = static_cast<std::uint64_t>(7);
    value.items = all_MultiSelectItems().front();
    value.default_value = std::vector<std::string>{std::string{"s"}};
    value.meta = raw_sample();
    return value;
}

acp::schema::NumberPropertySchema full_NumberPropertySchema() {
    acp::schema::NumberPropertySchema value{};
    value.title = std::string{"s"};
    value.description = std::string{"s"};
    value.minimum = 1.5;
    value.maximum = 1.5;
    value.default_value = 1.5;
    value.meta = raw_sample();
    return value;
}

acp::schema::StringPropertySchema full_StringPropertySchema() {
    acp::schema::StringPropertySchema value{};
    value.title = std::string{"s"};
    value.description = std::string{"s"};
    value.min_length = static_cast<std::uint32_t>(7);
    value.max_length = static_cast<std::uint32_t>(7);
    value.pattern = std::string{"s"};
    value.format = acp::schema::StringFormat::date_time;
    value.default_value = std::string{"s"};
    value.enum_values = std::vector<std::string>{std::string{"s"}};
    value.one_of = std::vector<acp::schema::EnumOption>{full_EnumOption()};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::ElicitationPropertySchema> all_ElicitationPropertySchema() {
    return {
        acp::schema::ElicitationPropertySchema{std::in_place_type<acp::schema::StringPropertySchema>, full_StringPropertySchema()},
        acp::schema::ElicitationPropertySchema{std::in_place_type<acp::schema::NumberPropertySchema>, full_NumberPropertySchema()},
        acp::schema::ElicitationPropertySchema{std::in_place_type<acp::schema::IntegerPropertySchema>, full_IntegerPropertySchema()},
        acp::schema::ElicitationPropertySchema{std::in_place_type<acp::schema::BooleanPropertySchema>, full_BooleanPropertySchema()},
        acp::schema::ElicitationPropertySchema{std::in_place_type<acp::schema::MultiSelectPropertySchema>, full_MultiSelectPropertySchema()},
        acp::schema::ElicitationPropertySchema{std::in_place_type<acp::schema::ElicitationPropertySchemaUnknown>, full_ElicitationPropertySchemaUnknown()},
    };
}

acp::schema::ElicitationSchema full_ElicitationSchema() {
    acp::schema::ElicitationSchema value{};
    value.type = acp::schema::ElicitationSchemaType::object;
    value.title = std::string{"s"};
    value.properties = std::map<std::string, acp::schema::ElicitationPropertySchema>{{"k", all_ElicitationPropertySchema().front()}};
    value.required = std::vector<std::string>{std::string{"s"}};
    value.description = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::ElicitationFormMode full_ElicitationFormMode() {
    acp::schema::ElicitationFormMode value{};
    value.requested_schema = full_ElicitationSchema();
    value.scope = all_ElicitationFormModeScope().front();
    return value;
}

acp::schema::ElicitationUrlMode full_ElicitationUrlMode() {
    acp::schema::ElicitationUrlMode value{};
    value.elicitation_id = acp::schema::ElicitationId{"id-1"};
    value.url = std::string{"s"};
    value.scope = all_ElicitationFormModeScope().front();
    return value;
}

std::vector<acp::schema::CreateElicitationRequestMode> all_CreateElicitationRequestMode() {
    return {
        acp::schema::CreateElicitationRequestMode{std::in_place_type<acp::schema::ElicitationFormMode>, full_ElicitationFormMode()},
        acp::schema::CreateElicitationRequestMode{std::in_place_type<acp::schema::ElicitationUrlMode>, full_ElicitationUrlMode()},
        acp::schema::CreateElicitationRequestMode{std::in_place_type<acp::schema::CreateElicitationRequestUnknown>, full_CreateElicitationRequestUnknown()},
    };
}

acp::schema::CreateElicitationRequest full_CreateElicitationRequest() {
    acp::schema::CreateElicitationRequest value{};
    value.message = std::string{"s"};
    value.meta = raw_sample();
    value.mode = all_CreateElicitationRequestMode().front();
    return value;
}

acp::schema::CreateElicitationResponseCancel full_CreateElicitationResponseCancel() {
    acp::schema::CreateElicitationResponseCancel value{};
    return value;
}

acp::schema::CreateElicitationResponseDecline full_CreateElicitationResponseDecline() {
    acp::schema::CreateElicitationResponseDecline value{};
    return value;
}

acp::schema::CreateElicitationResponseUnknown full_CreateElicitationResponseUnknown() {
    acp::schema::CreateElicitationResponseUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"action\": \"x_unknown\", \"extra\": 1}").value();
    return value;
}

std::vector<acp::schema::ElicitationContentValue> all_ElicitationContentValue() {
    return {
        acp::schema::ElicitationContentValue{std::in_place_type<std::string>, std::string{"s"}},
        acp::schema::ElicitationContentValue{std::in_place_type<std::int64_t>, static_cast<std::int64_t>(7)},
        acp::schema::ElicitationContentValue{std::in_place_type<double>, 1.5},
        acp::schema::ElicitationContentValue{std::in_place_type<bool>, true},
        acp::schema::ElicitationContentValue{std::in_place_type<std::vector<std::string>>, std::vector<std::string>{std::string{"s"}}},
    };
}

acp::schema::ElicitationAcceptAction full_ElicitationAcceptAction() {
    acp::schema::ElicitationAcceptAction value{};
    value.content = std::map<std::string, acp::schema::ElicitationContentValue>{{"k", all_ElicitationContentValue().front()}};
    return value;
}

std::vector<acp::schema::CreateElicitationResponseAction> all_CreateElicitationResponseAction() {
    return {
        acp::schema::CreateElicitationResponseAction{std::in_place_type<acp::schema::ElicitationAcceptAction>, full_ElicitationAcceptAction()},
        acp::schema::CreateElicitationResponseAction{std::in_place_type<acp::schema::CreateElicitationResponseDecline>, full_CreateElicitationResponseDecline()},
        acp::schema::CreateElicitationResponseAction{std::in_place_type<acp::schema::CreateElicitationResponseCancel>, full_CreateElicitationResponseCancel()},
        acp::schema::CreateElicitationResponseAction{std::in_place_type<acp::schema::CreateElicitationResponseUnknown>, full_CreateElicitationResponseUnknown()},
    };
}

acp::schema::CreateElicitationResponse full_CreateElicitationResponse() {
    acp::schema::CreateElicitationResponse value{};
    value.meta = raw_sample();
    value.action = all_CreateElicitationResponseAction().front();
    return value;
}

acp::schema::EnvVariable full_EnvVariable() {
    acp::schema::EnvVariable value{};
    value.name = std::string{"s"};
    value.value = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::CreateTerminalRequest full_CreateTerminalRequest() {
    acp::schema::CreateTerminalRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.command = std::string{"s"};
    value.args = std::vector<std::string>{std::string{"s"}};
    value.env = std::vector<acp::schema::EnvVariable>{full_EnvVariable()};
    value.cwd = std::string{"s"};
    value.output_byte_limit = static_cast<std::uint64_t>(7);
    value.meta = raw_sample();
    return value;
}

acp::schema::CreateTerminalResponse full_CreateTerminalResponse() {
    acp::schema::CreateTerminalResponse value{};
    value.terminal_id = acp::schema::TerminalId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::CurrentModeUpdate full_CurrentModeUpdate() {
    acp::schema::CurrentModeUpdate value{};
    value.current_mode_id = acp::schema::SessionModeId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::DeleteSessionRequest full_DeleteSessionRequest() {
    acp::schema::DeleteSessionRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::DeleteSessionResponse full_DeleteSessionResponse() {
    acp::schema::DeleteSessionResponse value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::Diff full_Diff() {
    acp::schema::Diff value{};
    value.path = std::string{"s"};
    value.old_text = std::string{"s"};
    value.new_text = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::Error full_Error() {
    acp::schema::Error value{};
    value.code = static_cast<acp::schema::ErrorCode>(7);
    value.message = std::string{"s"};
    value.data = raw_sample();
    return value;
}

acp::schema::ErrorStopReason full_ErrorStopReason() {
    acp::schema::ErrorStopReason value{};
    value.error = full_Error();
    return value;
}

acp::schema::HttpHeader full_HttpHeader() {
    acp::schema::HttpHeader value{};
    value.name = std::string{"s"};
    value.value = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::IdleStateUpdateCancelled full_IdleStateUpdateCancelled() {
    acp::schema::IdleStateUpdateCancelled value{};
    return value;
}

acp::schema::IdleStateUpdateEndTurn full_IdleStateUpdateEndTurn() {
    acp::schema::IdleStateUpdateEndTurn value{};
    return value;
}

acp::schema::IdleStateUpdateMaxTokens full_IdleStateUpdateMaxTokens() {
    acp::schema::IdleStateUpdateMaxTokens value{};
    return value;
}

acp::schema::IdleStateUpdateMaxTurnRequests full_IdleStateUpdateMaxTurnRequests() {
    acp::schema::IdleStateUpdateMaxTurnRequests value{};
    return value;
}

acp::schema::IdleStateUpdateNone full_IdleStateUpdateNone() {
    acp::schema::IdleStateUpdateNone value{};
    return value;
}

acp::schema::IdleStateUpdateRefusal full_IdleStateUpdateRefusal() {
    acp::schema::IdleStateUpdateRefusal value{};
    return value;
}

acp::schema::IdleStateUpdateUnknown full_IdleStateUpdateUnknown() {
    acp::schema::IdleStateUpdateUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"extra\": 1, \"stopReason\": \"x_unknown\"}").value();
    return value;
}

std::vector<acp::schema::IdleStateUpdateStopReason> all_IdleStateUpdateStopReason() {
    return {
        acp::schema::IdleStateUpdateStopReason{std::in_place_type<acp::schema::IdleStateUpdateEndTurn>, full_IdleStateUpdateEndTurn()},
        acp::schema::IdleStateUpdateStopReason{std::in_place_type<acp::schema::IdleStateUpdateMaxTokens>, full_IdleStateUpdateMaxTokens()},
        acp::schema::IdleStateUpdateStopReason{std::in_place_type<acp::schema::IdleStateUpdateMaxTurnRequests>, full_IdleStateUpdateMaxTurnRequests()},
        acp::schema::IdleStateUpdateStopReason{std::in_place_type<acp::schema::IdleStateUpdateRefusal>, full_IdleStateUpdateRefusal()},
        acp::schema::IdleStateUpdateStopReason{std::in_place_type<acp::schema::IdleStateUpdateCancelled>, full_IdleStateUpdateCancelled()},
        acp::schema::IdleStateUpdateStopReason{std::in_place_type<acp::schema::ErrorStopReason>, full_ErrorStopReason()},
        acp::schema::IdleStateUpdateStopReason{std::in_place_type<acp::schema::IdleStateUpdateNone>, full_IdleStateUpdateNone()},
        acp::schema::IdleStateUpdateStopReason{std::in_place_type<acp::schema::IdleStateUpdateUnknown>, full_IdleStateUpdateUnknown()},
    };
}

acp::schema::IdleStateUpdate full_IdleStateUpdate() {
    acp::schema::IdleStateUpdate value{};
    value.meta = raw_sample();
    value.stop_reason = all_IdleStateUpdateStopReason().front();
    return value;
}

acp::schema::Implementation full_Implementation() {
    acp::schema::Implementation value{};
    value.name = std::string{"s"};
    value.title = std::string{"s"};
    value.version = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::InitializeRequest full_InitializeRequest() {
    acp::schema::InitializeRequest value{};
    value.protocol_version = static_cast<acp::schema::ProtocolVersion>(7);
    value.client_capabilities = full_ClientCapabilities();
    value.client_info = full_Implementation();
    value.meta = raw_sample();
    return value;
}

acp::schema::InitializeResponse full_InitializeResponse() {
    acp::schema::InitializeResponse value{};
    value.protocol_version = static_cast<acp::schema::ProtocolVersion>(7);
    value.agent_capabilities = full_AgentCapabilities();
    value.auth_methods = std::vector<acp::schema::AuthMethod>{all_AuthMethod().front()};
    value.agent_info = full_Implementation();
    value.meta = raw_sample();
    return value;
}

acp::schema::KillTerminalRequest full_KillTerminalRequest() {
    acp::schema::KillTerminalRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.terminal_id = acp::schema::TerminalId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::KillTerminalResponse full_KillTerminalResponse() {
    acp::schema::KillTerminalResponse value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::ListSessionsRequest full_ListSessionsRequest() {
    acp::schema::ListSessionsRequest value{};
    value.cwd = std::string{"s"};
    value.cursor = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionInfo full_SessionInfo() {
    acp::schema::SessionInfo value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.cwd = std::string{"s"};
    value.additional_directories = std::vector<std::string>{std::string{"s"}};
    value.title = std::string{"s"};
    value.updated_at = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::ListSessionsResponse full_ListSessionsResponse() {
    acp::schema::ListSessionsResponse value{};
    value.sessions = std::vector<acp::schema::SessionInfo>{full_SessionInfo()};
    value.next_cursor = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::McpServerHttp full_McpServerHttp() {
    acp::schema::McpServerHttp value{};
    value.name = std::string{"s"};
    value.url = std::string{"s"};
    value.headers = std::vector<acp::schema::HttpHeader>{full_HttpHeader()};
    value.meta = raw_sample();
    return value;
}

acp::schema::McpServerSse full_McpServerSse() {
    acp::schema::McpServerSse value{};
    value.name = std::string{"s"};
    value.url = std::string{"s"};
    value.headers = std::vector<acp::schema::HttpHeader>{full_HttpHeader()};
    value.meta = raw_sample();
    return value;
}

acp::schema::McpServerStdio full_McpServerStdio() {
    acp::schema::McpServerStdio value{};
    value.name = std::string{"s"};
    value.command = std::string{"s"};
    value.args = std::vector<std::string>{std::string{"s"}};
    value.env = std::vector<acp::schema::EnvVariable>{full_EnvVariable()};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::McpServer> all_McpServer() {
    return {
        acp::schema::McpServer{std::in_place_type<acp::schema::McpServerHttp>, full_McpServerHttp()},
        acp::schema::McpServer{std::in_place_type<acp::schema::McpServerSse>, full_McpServerSse()},
        acp::schema::McpServer{std::in_place_type<acp::schema::McpServerStdio>, full_McpServerStdio()},
    };
}

acp::schema::SystemPrompt full_SystemPrompt() {
    acp::schema::SystemPrompt value{};
    value.mode = acp::schema::SystemPromptMode::from_wire("x_future");
    value.content = std::vector<acp::schema::ContentBlock>{all_ContentBlock().front()};
    value.meta = raw_sample();
    return value;
}

acp::schema::LoadSessionRequest full_LoadSessionRequest() {
    acp::schema::LoadSessionRequest value{};
    value.mcp_servers = std::vector<acp::schema::McpServer>{all_McpServer().front()};
    value.cwd = std::string{"s"};
    value.additional_directories = std::vector<std::string>{std::string{"s"}};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.system_prompt = full_SystemPrompt();
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionMode full_SessionMode() {
    acp::schema::SessionMode value{};
    value.id = acp::schema::SessionModeId{"id-1"};
    value.name = std::string{"s"};
    value.description = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionModeState full_SessionModeState() {
    acp::schema::SessionModeState value{};
    value.current_mode_id = acp::schema::SessionModeId{"id-1"};
    value.available_modes = std::vector<acp::schema::SessionMode>{full_SessionMode()};
    value.meta = raw_sample();
    return value;
}

acp::schema::LoadSessionResponse full_LoadSessionResponse() {
    acp::schema::LoadSessionResponse value{};
    value.modes = full_SessionModeState();
    value.config_options = std::vector<acp::schema::SessionConfigOption>{full_SessionConfigOption()};
    value.meta = raw_sample();
    return value;
}

acp::schema::LogoutRequest full_LogoutRequest() {
    acp::schema::LogoutRequest value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::LogoutResponse full_LogoutResponse() {
    acp::schema::LogoutResponse value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::NewSessionRequest full_NewSessionRequest() {
    acp::schema::NewSessionRequest value{};
    value.cwd = std::string{"s"};
    value.additional_directories = std::vector<std::string>{std::string{"s"}};
    value.mcp_servers = std::vector<acp::schema::McpServer>{all_McpServer().front()};
    value.system_prompt = full_SystemPrompt();
    value.meta = raw_sample();
    return value;
}

acp::schema::NewSessionResponse full_NewSessionResponse() {
    acp::schema::NewSessionResponse value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.modes = full_SessionModeState();
    value.config_options = std::vector<acp::schema::SessionConfigOption>{full_SessionConfigOption()};
    value.meta = raw_sample();
    return value;
}

acp::schema::Notice full_Notice() {
    acp::schema::Notice value{};
    value.severity = acp::schema::NoticeSeverity::from_wire("x_future");
    value.title = std::string{"s"};
    value.description = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::PermissionOption full_PermissionOption() {
    acp::schema::PermissionOption value{};
    value.option_id = acp::schema::PermissionOptionId{"id-1"};
    value.name = std::string{"s"};
    value.kind = acp::schema::PermissionOptionKind::reject_always;
    value.meta = raw_sample();
    return value;
}

acp::schema::PlanEntry full_PlanEntry() {
    acp::schema::PlanEntry value{};
    value.content = std::string{"s"};
    value.priority = acp::schema::PlanEntryPriority::low;
    value.status = acp::schema::PlanEntryStatus::completed;
    value.meta = raw_sample();
    return value;
}

acp::schema::Plan full_Plan() {
    acp::schema::Plan value{};
    value.entries = std::vector<acp::schema::PlanEntry>{full_PlanEntry()};
    value.meta = raw_sample();
    return value;
}

acp::schema::PlanItems full_PlanItems() {
    acp::schema::PlanItems value{};
    value.plan_id = acp::schema::PlanId{"id-1"};
    value.entries = std::vector<acp::schema::PlanEntry>{full_PlanEntry()};
    value.meta = raw_sample();
    return value;
}

acp::schema::PlanMarkdown full_PlanMarkdown() {
    acp::schema::PlanMarkdown value{};
    value.plan_id = acp::schema::PlanId{"id-1"};
    value.content = std::string{"s"};
    value.path = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::PlanRemoved full_PlanRemoved() {
    acp::schema::PlanRemoved value{};
    value.plan_id = acp::schema::PlanId{"id-1"};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::PlanUpdateContent> all_PlanUpdateContent() {
    return {
        acp::schema::PlanUpdateContent{std::in_place_type<acp::schema::PlanItems>, full_PlanItems()},
        acp::schema::PlanUpdateContent{std::in_place_type<acp::schema::PlanMarkdown>, full_PlanMarkdown()},
    };
}

acp::schema::PlanUpdate full_PlanUpdate() {
    acp::schema::PlanUpdate value{};
    value.plan = all_PlanUpdateContent().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::PromptRequest full_PromptRequest() {
    acp::schema::PromptRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.prompt = std::vector<acp::schema::ContentBlock>{all_ContentBlock().front()};
    value.meta = raw_sample();
    return value;
}

acp::schema::PromptResponse full_PromptResponse() {
    acp::schema::PromptResponse value{};
    value.stop_reason = acp::schema::StopReason::cancelled;
    value.meta = raw_sample();
    return value;
}

acp::schema::ReadTextFileRequest full_ReadTextFileRequest() {
    acp::schema::ReadTextFileRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.path = std::string{"s"};
    value.line = static_cast<std::uint32_t>(7);
    value.limit = static_cast<std::uint32_t>(7);
    value.meta = raw_sample();
    return value;
}

acp::schema::ReadTextFileResponse full_ReadTextFileResponse() {
    acp::schema::ReadTextFileResponse value{};
    value.content = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::ReleaseTerminalRequest full_ReleaseTerminalRequest() {
    acp::schema::ReleaseTerminalRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.terminal_id = acp::schema::TerminalId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::ReleaseTerminalResponse full_ReleaseTerminalResponse() {
    acp::schema::ReleaseTerminalResponse value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::RequestPermissionOutcomeCancelled full_RequestPermissionOutcomeCancelled() {
    acp::schema::RequestPermissionOutcomeCancelled value{};
    return value;
}

acp::schema::SelectedPermissionOutcome full_SelectedPermissionOutcome() {
    acp::schema::SelectedPermissionOutcome value{};
    value.option_id = acp::schema::PermissionOptionId{"id-1"};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::RequestPermissionOutcome> all_RequestPermissionOutcome() {
    return {
        acp::schema::RequestPermissionOutcome{std::in_place_type<acp::schema::RequestPermissionOutcomeCancelled>, full_RequestPermissionOutcomeCancelled()},
        acp::schema::RequestPermissionOutcome{std::in_place_type<acp::schema::SelectedPermissionOutcome>, full_SelectedPermissionOutcome()},
    };
}

acp::schema::SessionReference full_SessionReference() {
    acp::schema::SessionReference value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::Terminal full_Terminal() {
    acp::schema::Terminal value{};
    value.terminal_id = acp::schema::TerminalId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::ToolCallContentUnknown full_ToolCallContentUnknown() {
    acp::schema::ToolCallContentUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"extra\": 1, \"type\": \"x_unknown\"}").value();
    return value;
}

std::vector<acp::schema::ToolCallContent> all_ToolCallContent() {
    return {
        acp::schema::ToolCallContent{std::in_place_type<acp::schema::Content>, full_Content()},
        acp::schema::ToolCallContent{std::in_place_type<acp::schema::Diff>, full_Diff()},
        acp::schema::ToolCallContent{std::in_place_type<acp::schema::Terminal>, full_Terminal()},
        acp::schema::ToolCallContent{std::in_place_type<acp::schema::SessionReference>, full_SessionReference()},
        acp::schema::ToolCallContent{std::in_place_type<acp::schema::ToolCallContentUnknown>, full_ToolCallContentUnknown()},
    };
}

acp::schema::ToolCallLocation full_ToolCallLocation() {
    acp::schema::ToolCallLocation value{};
    value.path = std::string{"s"};
    value.line = static_cast<std::uint32_t>(7);
    value.meta = raw_sample();
    return value;
}

acp::schema::ToolCallUpdate full_ToolCallUpdate() {
    acp::schema::ToolCallUpdate value{};
    value.tool_call_id = acp::schema::ToolCallId{"id-1"};
    value.kind = acp::schema::ToolKind::other;
    value.status = acp::schema::ToolCallStatus::failed;
    value.title = std::string{"s"};
    value.name = std::string{"s"};
    value.content = std::vector<acp::schema::ToolCallContent>{all_ToolCallContent().front()};
    value.locations = std::vector<acp::schema::ToolCallLocation>{full_ToolCallLocation()};
    value.raw_input = raw_sample();
    value.raw_output = raw_sample();
    value.meta = raw_sample();
    return value;
}

acp::schema::RequestPermissionRequest full_RequestPermissionRequest() {
    acp::schema::RequestPermissionRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.tool_call = full_ToolCallUpdate();
    value.options = std::vector<acp::schema::PermissionOption>{full_PermissionOption()};
    value.meta = raw_sample();
    return value;
}

acp::schema::RequestPermissionResponse full_RequestPermissionResponse() {
    acp::schema::RequestPermissionResponse value{};
    value.outcome = all_RequestPermissionOutcome().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::RequiresActionStateUpdate full_RequiresActionStateUpdate() {
    acp::schema::RequiresActionStateUpdate value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::ResumeSessionRequest full_ResumeSessionRequest() {
    acp::schema::ResumeSessionRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.cwd = std::string{"s"};
    value.additional_directories = std::vector<std::string>{std::string{"s"}};
    value.mcp_servers = std::vector<acp::schema::McpServer>{all_McpServer().front()};
    value.system_prompt = full_SystemPrompt();
    value.meta = raw_sample();
    return value;
}

acp::schema::ResumeSessionResponse full_ResumeSessionResponse() {
    acp::schema::ResumeSessionResponse value{};
    value.modes = full_SessionModeState();
    value.config_options = std::vector<acp::schema::SessionConfigOption>{full_SessionConfigOption()};
    value.meta = raw_sample();
    return value;
}

acp::schema::RunningStateUpdate full_RunningStateUpdate() {
    acp::schema::RunningStateUpdate value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionCancelCapabilities full_SessionCancelCapabilities() {
    acp::schema::SessionCancelCapabilities value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionInfoUpdate full_SessionInfoUpdate() {
    acp::schema::SessionInfoUpdate value{};
    value.title = std::string{"s"};
    value.updated_at = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionMessage full_SessionMessage() {
    acp::schema::SessionMessage value{};
    value.message_id = acp::schema::MessageId{"id-1"};
    value.sender_session_id = acp::schema::SessionId{"id-1"};
    value.recipient_session_id = acp::schema::SessionId{"id-1"};
    value.sender_message_id = acp::schema::MessageId{"id-1"};
    value.recipient_message_id = acp::schema::MessageId{"id-1"};
    value.content = std::vector<acp::schema::ContentBlock>{all_ContentBlock().front()};
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionMessageChunk full_SessionMessageChunk() {
    acp::schema::SessionMessageChunk value{};
    value.message_id = acp::schema::MessageId{"id-1"};
    value.content = all_ContentBlock().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::SessionUpdateUnknown full_SessionUpdateUnknown() {
    acp::schema::SessionUpdateUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"extra\": 1, \"sessionUpdate\": \"x_unknown\"}").value();
    return value;
}

acp::schema::StateUpdateUnknown full_StateUpdateUnknown() {
    acp::schema::StateUpdateUnknown value{};
    value.tag = "x_unknown";
    value.raw = acp::core::RawJson::parse("{\"extra\": 1, \"state\": \"x_unknown\"}").value();
    return value;
}

acp::schema::UnknownStateUpdate full_UnknownStateUpdate() {
    acp::schema::UnknownStateUpdate value{};
    value.meta = raw_sample();
    return value;
}

std::vector<acp::schema::StateUpdate> all_StateUpdate() {
    return {
        acp::schema::StateUpdate{std::in_place_type<acp::schema::RunningStateUpdate>, full_RunningStateUpdate()},
        acp::schema::StateUpdate{std::in_place_type<acp::schema::IdleStateUpdate>, full_IdleStateUpdate()},
        acp::schema::StateUpdate{std::in_place_type<acp::schema::RequiresActionStateUpdate>, full_RequiresActionStateUpdate()},
        acp::schema::StateUpdate{std::in_place_type<acp::schema::UnknownStateUpdate>, full_UnknownStateUpdate()},
        acp::schema::StateUpdate{std::in_place_type<acp::schema::StateUpdateUnknown>, full_StateUpdateUnknown()},
    };
}

acp::schema::SubagentSessionCapabilities full_SubagentSessionCapabilities() {
    acp::schema::SubagentSessionCapabilities value{};
    value.cancel = full_SessionCancelCapabilities();
    value.meta = raw_sample();
    return value;
}

acp::schema::SubagentUpdate full_SubagentUpdate() {
    acp::schema::SubagentUpdate value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.title = std::string{"s"};
    value.description = std::string{"s"};
    value.capabilities = full_SubagentSessionCapabilities();
    value.state = all_StateUpdate().front();
    value.cwd = std::string{"s"};
    value.additional_directories = std::vector<std::string>{std::string{"s"}};
    value.meta = raw_sample();
    return value;
}

acp::schema::ToolCall full_ToolCall() {
    acp::schema::ToolCall value{};
    value.tool_call_id = acp::schema::ToolCallId{"id-1"};
    value.title = std::string{"s"};
    value.name = std::string{"s"};
    value.kind = acp::schema::ToolKind::other;
    value.status = acp::schema::ToolCallStatus::failed;
    value.content = std::vector<acp::schema::ToolCallContent>{all_ToolCallContent().front()};
    value.locations = std::vector<acp::schema::ToolCallLocation>{full_ToolCallLocation()};
    value.raw_input = raw_sample();
    value.raw_output = raw_sample();
    value.meta = raw_sample();
    return value;
}

acp::schema::UsageUpdate full_UsageUpdate() {
    acp::schema::UsageUpdate value{};
    value.used = static_cast<std::uint64_t>(7);
    value.size = static_cast<std::uint64_t>(7);
    value.cost = full_Cost();
    value.meta = raw_sample();
    return value;
}

acp::schema::UserMessageChunk full_UserMessageChunk() {
    acp::schema::UserMessageChunk value{};
    static_cast<acp::schema::ContentChunk&>(value) = full_ContentChunk();
    return value;
}

std::vector<acp::schema::SessionUpdate> all_SessionUpdate() {
    return {
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::UserMessageChunk>, full_UserMessageChunk()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::AgentMessageChunk>, full_AgentMessageChunk()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::AgentThoughtChunk>, full_AgentThoughtChunk()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::ToolCall>, full_ToolCall()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::ToolCallUpdate>, full_ToolCallUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::Plan>, full_Plan()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::PlanUpdate>, full_PlanUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::PlanRemoved>, full_PlanRemoved()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::AvailableCommandsUpdate>, full_AvailableCommandsUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::CurrentModeUpdate>, full_CurrentModeUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::ConfigOptionUpdate>, full_ConfigOptionUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::SessionInfoUpdate>, full_SessionInfoUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::UsageUpdate>, full_UsageUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::Notice>, full_Notice()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::CompactionUpdate>, full_CompactionUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::CompactionSummaryChunk>, full_CompactionSummaryChunk()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::SubagentUpdate>, full_SubagentUpdate()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::SessionMessage>, full_SessionMessage()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::SessionMessageChunk>, full_SessionMessageChunk()},
        acp::schema::SessionUpdate{std::in_place_type<acp::schema::SessionUpdateUnknown>, full_SessionUpdateUnknown()},
    };
}

acp::schema::SessionNotification full_SessionNotification() {
    acp::schema::SessionNotification value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.update = all_SessionUpdate().front();
    value.meta = raw_sample();
    return value;
}

acp::schema::SetSessionConfigOptionRequestBoolean full_SetSessionConfigOptionRequestBoolean() {
    acp::schema::SetSessionConfigOptionRequestBoolean value{};
    value.value = true;
    return value;
}

acp::schema::SetSessionConfigOptionRequestValueId full_SetSessionConfigOptionRequestValueId() {
    acp::schema::SetSessionConfigOptionRequestValueId value{};
    value.value = acp::schema::SessionConfigValueId{"id-1"};
    return value;
}

std::vector<acp::schema::SetSessionConfigOptionRequestValue> all_SetSessionConfigOptionRequestValue() {
    return {
        acp::schema::SetSessionConfigOptionRequestValue{std::in_place_type<acp::schema::SetSessionConfigOptionRequestBoolean>, full_SetSessionConfigOptionRequestBoolean()},
        acp::schema::SetSessionConfigOptionRequestValue{std::in_place_type<acp::schema::SetSessionConfigOptionRequestValueId>, full_SetSessionConfigOptionRequestValueId()},
    };
}

acp::schema::SetSessionConfigOptionRequest full_SetSessionConfigOptionRequest() {
    acp::schema::SetSessionConfigOptionRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.config_id = acp::schema::SessionConfigId{"id-1"};
    value.meta = raw_sample();
    value.value = all_SetSessionConfigOptionRequestValue().front();
    return value;
}

acp::schema::SetSessionConfigOptionResponse full_SetSessionConfigOptionResponse() {
    acp::schema::SetSessionConfigOptionResponse value{};
    value.config_options = std::vector<acp::schema::SessionConfigOption>{full_SessionConfigOption()};
    value.meta = raw_sample();
    return value;
}

acp::schema::SetSessionModeRequest full_SetSessionModeRequest() {
    acp::schema::SetSessionModeRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.mode_id = acp::schema::SessionModeId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::SetSessionModeResponse full_SetSessionModeResponse() {
    acp::schema::SetSessionModeResponse value{};
    value.meta = raw_sample();
    return value;
}

acp::schema::TerminalExitStatus full_TerminalExitStatus() {
    acp::schema::TerminalExitStatus value{};
    value.exit_code = static_cast<std::uint32_t>(7);
    value.signal = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::TerminalOutputRequest full_TerminalOutputRequest() {
    acp::schema::TerminalOutputRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.terminal_id = acp::schema::TerminalId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::TerminalOutputResponse full_TerminalOutputResponse() {
    acp::schema::TerminalOutputResponse value{};
    value.output = std::string{"s"};
    value.truncated = true;
    value.exit_status = full_TerminalExitStatus();
    value.meta = raw_sample();
    return value;
}

acp::schema::WaitForTerminalExitRequest full_WaitForTerminalExitRequest() {
    acp::schema::WaitForTerminalExitRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.terminal_id = acp::schema::TerminalId{"id-1"};
    value.meta = raw_sample();
    return value;
}

acp::schema::WaitForTerminalExitResponse full_WaitForTerminalExitResponse() {
    acp::schema::WaitForTerminalExitResponse value{};
    value.exit_code = static_cast<std::uint32_t>(7);
    value.signal = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::WriteTextFileRequest full_WriteTextFileRequest() {
    acp::schema::WriteTextFileRequest value{};
    value.session_id = acp::schema::SessionId{"id-1"};
    value.path = std::string{"s"};
    value.content = std::string{"s"};
    value.meta = raw_sample();
    return value;
}

acp::schema::WriteTextFileResponse full_WriteTextFileResponse() {
    acp::schema::WriteTextFileResponse value{};
    value.meta = raw_sample();
    return value;
}

} // namespace

TEST_CASE("roundtrip LogoutCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_LogoutCapabilities());
    check_roundtrip(acp::schema::LogoutCapabilities{});
}

TEST_CASE("roundtrip AgentAuthCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_AgentAuthCapabilities());
    check_roundtrip(acp::schema::AgentAuthCapabilities{});
}

TEST_CASE("roundtrip McpCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_McpCapabilities());
    check_roundtrip(acp::schema::McpCapabilities{});
}

TEST_CASE("roundtrip PromptCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_PromptCapabilities());
    check_roundtrip(acp::schema::PromptCapabilities{});
}

TEST_CASE("roundtrip SessionAdditionalDirectoriesCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionAdditionalDirectoriesCapabilities());
    check_roundtrip(acp::schema::SessionAdditionalDirectoriesCapabilities{});
}

TEST_CASE("roundtrip SessionCloseCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionCloseCapabilities());
    check_roundtrip(acp::schema::SessionCloseCapabilities{});
}

TEST_CASE("roundtrip SessionDeleteCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionDeleteCapabilities());
    check_roundtrip(acp::schema::SessionDeleteCapabilities{});
}

TEST_CASE("roundtrip SessionListCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionListCapabilities());
    check_roundtrip(acp::schema::SessionListCapabilities{});
}

TEST_CASE("roundtrip SessionResumeCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionResumeCapabilities());
    check_roundtrip(acp::schema::SessionResumeCapabilities{});
}

TEST_CASE("roundtrip SessionSystemPromptOverrideCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionSystemPromptOverrideCapabilities());
    check_roundtrip(acp::schema::SessionSystemPromptOverrideCapabilities{});
}

TEST_CASE("roundtrip SessionSystemPromptModeCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionSystemPromptModeCapabilities());
    check_roundtrip(acp::schema::SessionSystemPromptModeCapabilities{});
}

TEST_CASE("roundtrip SessionSystemPromptCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionSystemPromptCapabilities());
    check_roundtrip(acp::schema::SessionSystemPromptCapabilities{});
}

TEST_CASE("roundtrip SessionCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionCapabilities());
    check_roundtrip(acp::schema::SessionCapabilities{});
}

TEST_CASE("roundtrip AgentCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_AgentCapabilities());
    check_roundtrip(acp::schema::AgentCapabilities{});
}

TEST_CASE("roundtrip Annotations", "[schema][roundtrip]") {
    check_roundtrip(full_Annotations());
    check_roundtrip(acp::schema::Annotations{});
}

TEST_CASE("roundtrip AudioContent", "[schema][roundtrip]") {
    check_roundtrip(full_AudioContent());
    check_roundtrip(acp::schema::AudioContent{});
}

TEST_CASE("roundtrip ContentBlockUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_ContentBlockUnknown());
}

TEST_CASE("roundtrip BlobResourceContents", "[schema][roundtrip]") {
    check_roundtrip(full_BlobResourceContents());
    check_roundtrip(acp::schema::BlobResourceContents{});
}

TEST_CASE("roundtrip TextResourceContents", "[schema][roundtrip]") {
    check_roundtrip(full_TextResourceContents());
    check_roundtrip(acp::schema::TextResourceContents{});
}

TEST_CASE("roundtrip EmbeddedResourceResource", "[schema][roundtrip]") {
    for (const auto& value : all_EmbeddedResourceResource()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip EmbeddedResource", "[schema][roundtrip]") {
    check_roundtrip(full_EmbeddedResource());
    check_roundtrip(acp::schema::EmbeddedResource{});
}

TEST_CASE("roundtrip ImageContent", "[schema][roundtrip]") {
    check_roundtrip(full_ImageContent());
    check_roundtrip(acp::schema::ImageContent{});
}

TEST_CASE("roundtrip ResourceLink", "[schema][roundtrip]") {
    check_roundtrip(full_ResourceLink());
    check_roundtrip(acp::schema::ResourceLink{});
}

TEST_CASE("roundtrip TextContent", "[schema][roundtrip]") {
    check_roundtrip(full_TextContent());
    check_roundtrip(acp::schema::TextContent{});
}

TEST_CASE("roundtrip ContentBlock", "[schema][roundtrip]") {
    for (const auto& value : all_ContentBlock()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip ContentChunk", "[schema][roundtrip]") {
    check_roundtrip(full_ContentChunk());
    check_roundtrip(acp::schema::ContentChunk{});
}

TEST_CASE("roundtrip AgentMessageChunk", "[schema][roundtrip]") {
    check_roundtrip(full_AgentMessageChunk());
    check_roundtrip(acp::schema::AgentMessageChunk{});
}

TEST_CASE("roundtrip AgentThoughtChunk", "[schema][roundtrip]") {
    check_roundtrip(full_AgentThoughtChunk());
    check_roundtrip(acp::schema::AgentThoughtChunk{});
}

TEST_CASE("roundtrip AuthCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_AuthCapabilities());
    check_roundtrip(acp::schema::AuthCapabilities{});
}

TEST_CASE("roundtrip AuthMethodAgent", "[schema][roundtrip]") {
    check_roundtrip(full_AuthMethodAgent());
    check_roundtrip(acp::schema::AuthMethodAgent{});
}

TEST_CASE("roundtrip AuthMethodTerminal", "[schema][roundtrip]") {
    check_roundtrip(full_AuthMethodTerminal());
    check_roundtrip(acp::schema::AuthMethodTerminal{});
}

TEST_CASE("roundtrip AuthMethod", "[schema][roundtrip]") {
    for (const auto& value : all_AuthMethod()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip AuthenticateRequest", "[schema][roundtrip]") {
    check_roundtrip(full_AuthenticateRequest());
    check_roundtrip(acp::schema::AuthenticateRequest{});
}

TEST_CASE("roundtrip AuthenticateResponse", "[schema][roundtrip]") {
    check_roundtrip(full_AuthenticateResponse());
    check_roundtrip(acp::schema::AuthenticateResponse{});
}

TEST_CASE("roundtrip UnstructuredCommandInput", "[schema][roundtrip]") {
    check_roundtrip(full_UnstructuredCommandInput());
    check_roundtrip(acp::schema::UnstructuredCommandInput{});
}

TEST_CASE("roundtrip AvailableCommandInput", "[schema][roundtrip]") {
    for (const auto& value : all_AvailableCommandInput()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip AvailableCommand", "[schema][roundtrip]") {
    check_roundtrip(full_AvailableCommand());
    check_roundtrip(acp::schema::AvailableCommand{});
}

TEST_CASE("roundtrip AvailableCommandsUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_AvailableCommandsUpdate());
    check_roundtrip(acp::schema::AvailableCommandsUpdate{});
}

TEST_CASE("roundtrip BooleanConfigOptionCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_BooleanConfigOptionCapabilities());
    check_roundtrip(acp::schema::BooleanConfigOptionCapabilities{});
}

TEST_CASE("roundtrip BooleanPropertySchema", "[schema][roundtrip]") {
    check_roundtrip(full_BooleanPropertySchema());
    check_roundtrip(acp::schema::BooleanPropertySchema{});
}

TEST_CASE("roundtrip CancelNotification", "[schema][roundtrip]") {
    check_roundtrip(full_CancelNotification());
    check_roundtrip(acp::schema::CancelNotification{});
}

TEST_CASE("roundtrip RequestId", "[schema][roundtrip]") {
    for (const auto& value : all_RequestId()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip CancelRequestNotification", "[schema][roundtrip]") {
    check_roundtrip(full_CancelRequestNotification());
    check_roundtrip(acp::schema::CancelRequestNotification{});
}

TEST_CASE("roundtrip CompactionCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_CompactionCapabilities());
    check_roundtrip(acp::schema::CompactionCapabilities{});
}

TEST_CASE("roundtrip NoticeCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_NoticeCapabilities());
    check_roundtrip(acp::schema::NoticeCapabilities{});
}

TEST_CASE("roundtrip SessionConfigOptionsCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionConfigOptionsCapabilities());
    check_roundtrip(acp::schema::SessionConfigOptionsCapabilities{});
}

TEST_CASE("roundtrip ClientSessionCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_ClientSessionCapabilities());
    check_roundtrip(acp::schema::ClientSessionCapabilities{});
}

TEST_CASE("roundtrip ElicitationFormCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationFormCapabilities());
    check_roundtrip(acp::schema::ElicitationFormCapabilities{});
}

TEST_CASE("roundtrip ElicitationUrlCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationUrlCapabilities());
    check_roundtrip(acp::schema::ElicitationUrlCapabilities{});
}

TEST_CASE("roundtrip ElicitationCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationCapabilities());
    check_roundtrip(acp::schema::ElicitationCapabilities{});
}

TEST_CASE("roundtrip FileSystemCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_FileSystemCapabilities());
    check_roundtrip(acp::schema::FileSystemCapabilities{});
}

TEST_CASE("roundtrip PlanCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_PlanCapabilities());
    check_roundtrip(acp::schema::PlanCapabilities{});
}

TEST_CASE("roundtrip SubagentCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SubagentCapabilities());
    check_roundtrip(acp::schema::SubagentCapabilities{});
}

TEST_CASE("roundtrip ClientCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_ClientCapabilities());
    check_roundtrip(acp::schema::ClientCapabilities{});
}

TEST_CASE("roundtrip CloseSessionRequest", "[schema][roundtrip]") {
    check_roundtrip(full_CloseSessionRequest());
    check_roundtrip(acp::schema::CloseSessionRequest{});
}

TEST_CASE("roundtrip CloseSessionResponse", "[schema][roundtrip]") {
    check_roundtrip(full_CloseSessionResponse());
    check_roundtrip(acp::schema::CloseSessionResponse{});
}

TEST_CASE("roundtrip CompactionSummaryChunk", "[schema][roundtrip]") {
    check_roundtrip(full_CompactionSummaryChunk());
    check_roundtrip(acp::schema::CompactionSummaryChunk{});
}

TEST_CASE("roundtrip CompactionUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_CompactionUpdate());
    check_roundtrip(acp::schema::CompactionUpdate{});
}

TEST_CASE("roundtrip CompleteElicitationNotification", "[schema][roundtrip]") {
    check_roundtrip(full_CompleteElicitationNotification());
    check_roundtrip(acp::schema::CompleteElicitationNotification{});
}

TEST_CASE("roundtrip SessionConfigBoolean", "[schema][roundtrip]") {
    check_roundtrip(full_SessionConfigBoolean());
    check_roundtrip(acp::schema::SessionConfigBoolean{});
}

TEST_CASE("roundtrip SessionConfigSelectOption", "[schema][roundtrip]") {
    check_roundtrip(full_SessionConfigSelectOption());
    check_roundtrip(acp::schema::SessionConfigSelectOption{});
}

TEST_CASE("roundtrip SessionConfigSelectGroup", "[schema][roundtrip]") {
    check_roundtrip(full_SessionConfigSelectGroup());
    check_roundtrip(acp::schema::SessionConfigSelectGroup{});
}

TEST_CASE("roundtrip SessionConfigSelectOptions", "[schema][roundtrip]") {
    for (const auto& value : all_SessionConfigSelectOptions()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip SessionConfigSelect", "[schema][roundtrip]") {
    check_roundtrip(full_SessionConfigSelect());
    check_roundtrip(acp::schema::SessionConfigSelect{});
}

TEST_CASE("roundtrip SessionConfigOptionKind", "[schema][roundtrip]") {
    for (const auto& value : all_SessionConfigOptionKind()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip SessionConfigOption", "[schema][roundtrip]") {
    check_roundtrip(full_SessionConfigOption());
    check_roundtrip(acp::schema::SessionConfigOption{});
}

TEST_CASE("roundtrip ConfigOptionUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_ConfigOptionUpdate());
    check_roundtrip(acp::schema::ConfigOptionUpdate{});
}

TEST_CASE("roundtrip Content", "[schema][roundtrip]") {
    check_roundtrip(full_Content());
    check_roundtrip(acp::schema::Content{});
}

TEST_CASE("roundtrip Cost", "[schema][roundtrip]") {
    check_roundtrip(full_Cost());
    check_roundtrip(acp::schema::Cost{});
}

TEST_CASE("roundtrip CreateElicitationRequestUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_CreateElicitationRequestUnknown());
}

TEST_CASE("roundtrip ElicitationRequestScope", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationRequestScope());
    check_roundtrip(acp::schema::ElicitationRequestScope{});
}

TEST_CASE("roundtrip ElicitationSessionScope", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationSessionScope());
    check_roundtrip(acp::schema::ElicitationSessionScope{});
}

TEST_CASE("roundtrip ElicitationFormModeScope", "[schema][roundtrip]") {
    for (const auto& value : all_ElicitationFormModeScope()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip ElicitationPropertySchemaUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationPropertySchemaUnknown());
}

TEST_CASE("roundtrip IntegerPropertySchema", "[schema][roundtrip]") {
    check_roundtrip(full_IntegerPropertySchema());
    check_roundtrip(acp::schema::IntegerPropertySchema{});
}

TEST_CASE("roundtrip MultiSelectItemsUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_MultiSelectItemsUnknown());
}

TEST_CASE("roundtrip StringMultiSelectItems", "[schema][roundtrip]") {
    check_roundtrip(full_StringMultiSelectItems());
    check_roundtrip(acp::schema::StringMultiSelectItems{});
}

TEST_CASE("roundtrip EnumOption", "[schema][roundtrip]") {
    check_roundtrip(full_EnumOption());
    check_roundtrip(acp::schema::EnumOption{});
}

TEST_CASE("roundtrip TitledMultiSelectItems", "[schema][roundtrip]") {
    check_roundtrip(full_TitledMultiSelectItems());
    check_roundtrip(acp::schema::TitledMultiSelectItems{});
}

TEST_CASE("roundtrip MultiSelectItems", "[schema][roundtrip]") {
    for (const auto& value : all_MultiSelectItems()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip MultiSelectPropertySchema", "[schema][roundtrip]") {
    check_roundtrip(full_MultiSelectPropertySchema());
    check_roundtrip(acp::schema::MultiSelectPropertySchema{});
}

TEST_CASE("roundtrip NumberPropertySchema", "[schema][roundtrip]") {
    check_roundtrip(full_NumberPropertySchema());
    check_roundtrip(acp::schema::NumberPropertySchema{});
}

TEST_CASE("roundtrip StringPropertySchema", "[schema][roundtrip]") {
    check_roundtrip(full_StringPropertySchema());
    check_roundtrip(acp::schema::StringPropertySchema{});
}

TEST_CASE("roundtrip ElicitationPropertySchema", "[schema][roundtrip]") {
    for (const auto& value : all_ElicitationPropertySchema()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip ElicitationSchema", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationSchema());
    check_roundtrip(acp::schema::ElicitationSchema{});
}

TEST_CASE("roundtrip ElicitationFormMode", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationFormMode());
    check_roundtrip(acp::schema::ElicitationFormMode{});
}

TEST_CASE("roundtrip ElicitationUrlMode", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationUrlMode());
    check_roundtrip(acp::schema::ElicitationUrlMode{});
}

TEST_CASE("roundtrip CreateElicitationRequestMode", "[schema][roundtrip]") {
    for (const auto& value : all_CreateElicitationRequestMode()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip CreateElicitationRequest", "[schema][roundtrip]") {
    check_roundtrip(full_CreateElicitationRequest());
    check_roundtrip(acp::schema::CreateElicitationRequest{});
}

TEST_CASE("roundtrip CreateElicitationResponseCancel", "[schema][roundtrip]") {
    check_roundtrip(full_CreateElicitationResponseCancel());
    check_roundtrip(acp::schema::CreateElicitationResponseCancel{});
}

TEST_CASE("roundtrip CreateElicitationResponseDecline", "[schema][roundtrip]") {
    check_roundtrip(full_CreateElicitationResponseDecline());
    check_roundtrip(acp::schema::CreateElicitationResponseDecline{});
}

TEST_CASE("roundtrip CreateElicitationResponseUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_CreateElicitationResponseUnknown());
}

TEST_CASE("roundtrip ElicitationContentValue", "[schema][roundtrip]") {
    for (const auto& value : all_ElicitationContentValue()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip ElicitationAcceptAction", "[schema][roundtrip]") {
    check_roundtrip(full_ElicitationAcceptAction());
    check_roundtrip(acp::schema::ElicitationAcceptAction{});
}

TEST_CASE("roundtrip CreateElicitationResponseAction", "[schema][roundtrip]") {
    for (const auto& value : all_CreateElicitationResponseAction()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip CreateElicitationResponse", "[schema][roundtrip]") {
    check_roundtrip(full_CreateElicitationResponse());
    check_roundtrip(acp::schema::CreateElicitationResponse{});
}

TEST_CASE("roundtrip EnvVariable", "[schema][roundtrip]") {
    check_roundtrip(full_EnvVariable());
    check_roundtrip(acp::schema::EnvVariable{});
}

TEST_CASE("roundtrip CreateTerminalRequest", "[schema][roundtrip]") {
    check_roundtrip(full_CreateTerminalRequest());
    check_roundtrip(acp::schema::CreateTerminalRequest{});
}

TEST_CASE("roundtrip CreateTerminalResponse", "[schema][roundtrip]") {
    check_roundtrip(full_CreateTerminalResponse());
    check_roundtrip(acp::schema::CreateTerminalResponse{});
}

TEST_CASE("roundtrip CurrentModeUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_CurrentModeUpdate());
    check_roundtrip(acp::schema::CurrentModeUpdate{});
}

TEST_CASE("roundtrip DeleteSessionRequest", "[schema][roundtrip]") {
    check_roundtrip(full_DeleteSessionRequest());
    check_roundtrip(acp::schema::DeleteSessionRequest{});
}

TEST_CASE("roundtrip DeleteSessionResponse", "[schema][roundtrip]") {
    check_roundtrip(full_DeleteSessionResponse());
    check_roundtrip(acp::schema::DeleteSessionResponse{});
}

TEST_CASE("roundtrip Diff", "[schema][roundtrip]") {
    check_roundtrip(full_Diff());
    check_roundtrip(acp::schema::Diff{});
}

TEST_CASE("roundtrip Error", "[schema][roundtrip]") {
    check_roundtrip(full_Error());
    check_roundtrip(acp::schema::Error{});
}

TEST_CASE("roundtrip ErrorStopReason", "[schema][roundtrip]") {
    check_roundtrip(full_ErrorStopReason());
    check_roundtrip(acp::schema::ErrorStopReason{});
}

TEST_CASE("roundtrip HttpHeader", "[schema][roundtrip]") {
    check_roundtrip(full_HttpHeader());
    check_roundtrip(acp::schema::HttpHeader{});
}

TEST_CASE("roundtrip IdleStateUpdateCancelled", "[schema][roundtrip]") {
    check_roundtrip(full_IdleStateUpdateCancelled());
    check_roundtrip(acp::schema::IdleStateUpdateCancelled{});
}

TEST_CASE("roundtrip IdleStateUpdateEndTurn", "[schema][roundtrip]") {
    check_roundtrip(full_IdleStateUpdateEndTurn());
    check_roundtrip(acp::schema::IdleStateUpdateEndTurn{});
}

TEST_CASE("roundtrip IdleStateUpdateMaxTokens", "[schema][roundtrip]") {
    check_roundtrip(full_IdleStateUpdateMaxTokens());
    check_roundtrip(acp::schema::IdleStateUpdateMaxTokens{});
}

TEST_CASE("roundtrip IdleStateUpdateMaxTurnRequests", "[schema][roundtrip]") {
    check_roundtrip(full_IdleStateUpdateMaxTurnRequests());
    check_roundtrip(acp::schema::IdleStateUpdateMaxTurnRequests{});
}

TEST_CASE("roundtrip IdleStateUpdateNone", "[schema][roundtrip]") {
    check_roundtrip(full_IdleStateUpdateNone());
    check_roundtrip(acp::schema::IdleStateUpdateNone{});
}

TEST_CASE("roundtrip IdleStateUpdateRefusal", "[schema][roundtrip]") {
    check_roundtrip(full_IdleStateUpdateRefusal());
    check_roundtrip(acp::schema::IdleStateUpdateRefusal{});
}

TEST_CASE("roundtrip IdleStateUpdateUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_IdleStateUpdateUnknown());
}

TEST_CASE("roundtrip IdleStateUpdateStopReason", "[schema][roundtrip]") {
    for (const auto& value : all_IdleStateUpdateStopReason()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip IdleStateUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_IdleStateUpdate());
    check_roundtrip(acp::schema::IdleStateUpdate{});
}

TEST_CASE("roundtrip Implementation", "[schema][roundtrip]") {
    check_roundtrip(full_Implementation());
    check_roundtrip(acp::schema::Implementation{});
}

TEST_CASE("roundtrip InitializeRequest", "[schema][roundtrip]") {
    check_roundtrip(full_InitializeRequest());
    check_roundtrip(acp::schema::InitializeRequest{});
}

TEST_CASE("roundtrip InitializeResponse", "[schema][roundtrip]") {
    check_roundtrip(full_InitializeResponse());
    check_roundtrip(acp::schema::InitializeResponse{});
}

TEST_CASE("roundtrip KillTerminalRequest", "[schema][roundtrip]") {
    check_roundtrip(full_KillTerminalRequest());
    check_roundtrip(acp::schema::KillTerminalRequest{});
}

TEST_CASE("roundtrip KillTerminalResponse", "[schema][roundtrip]") {
    check_roundtrip(full_KillTerminalResponse());
    check_roundtrip(acp::schema::KillTerminalResponse{});
}

TEST_CASE("roundtrip ListSessionsRequest", "[schema][roundtrip]") {
    check_roundtrip(full_ListSessionsRequest());
    check_roundtrip(acp::schema::ListSessionsRequest{});
}

TEST_CASE("roundtrip SessionInfo", "[schema][roundtrip]") {
    check_roundtrip(full_SessionInfo());
    check_roundtrip(acp::schema::SessionInfo{});
}

TEST_CASE("roundtrip ListSessionsResponse", "[schema][roundtrip]") {
    check_roundtrip(full_ListSessionsResponse());
    check_roundtrip(acp::schema::ListSessionsResponse{});
}

TEST_CASE("roundtrip McpServerHttp", "[schema][roundtrip]") {
    check_roundtrip(full_McpServerHttp());
    check_roundtrip(acp::schema::McpServerHttp{});
}

TEST_CASE("roundtrip McpServerSse", "[schema][roundtrip]") {
    check_roundtrip(full_McpServerSse());
    check_roundtrip(acp::schema::McpServerSse{});
}

TEST_CASE("roundtrip McpServerStdio", "[schema][roundtrip]") {
    check_roundtrip(full_McpServerStdio());
    check_roundtrip(acp::schema::McpServerStdio{});
}

TEST_CASE("roundtrip McpServer", "[schema][roundtrip]") {
    for (const auto& value : all_McpServer()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip SystemPrompt", "[schema][roundtrip]") {
    check_roundtrip(full_SystemPrompt());
    check_roundtrip(acp::schema::SystemPrompt{});
}

TEST_CASE("roundtrip LoadSessionRequest", "[schema][roundtrip]") {
    check_roundtrip(full_LoadSessionRequest());
    check_roundtrip(acp::schema::LoadSessionRequest{});
}

TEST_CASE("roundtrip SessionMode", "[schema][roundtrip]") {
    check_roundtrip(full_SessionMode());
    check_roundtrip(acp::schema::SessionMode{});
}

TEST_CASE("roundtrip SessionModeState", "[schema][roundtrip]") {
    check_roundtrip(full_SessionModeState());
    check_roundtrip(acp::schema::SessionModeState{});
}

TEST_CASE("roundtrip LoadSessionResponse", "[schema][roundtrip]") {
    check_roundtrip(full_LoadSessionResponse());
    check_roundtrip(acp::schema::LoadSessionResponse{});
}

TEST_CASE("roundtrip LogoutRequest", "[schema][roundtrip]") {
    check_roundtrip(full_LogoutRequest());
    check_roundtrip(acp::schema::LogoutRequest{});
}

TEST_CASE("roundtrip LogoutResponse", "[schema][roundtrip]") {
    check_roundtrip(full_LogoutResponse());
    check_roundtrip(acp::schema::LogoutResponse{});
}

TEST_CASE("roundtrip NewSessionRequest", "[schema][roundtrip]") {
    check_roundtrip(full_NewSessionRequest());
    check_roundtrip(acp::schema::NewSessionRequest{});
}

TEST_CASE("roundtrip NewSessionResponse", "[schema][roundtrip]") {
    check_roundtrip(full_NewSessionResponse());
    check_roundtrip(acp::schema::NewSessionResponse{});
}

TEST_CASE("roundtrip Notice", "[schema][roundtrip]") {
    check_roundtrip(full_Notice());
    check_roundtrip(acp::schema::Notice{});
}

TEST_CASE("roundtrip PermissionOption", "[schema][roundtrip]") {
    check_roundtrip(full_PermissionOption());
    check_roundtrip(acp::schema::PermissionOption{});
}

TEST_CASE("roundtrip PlanEntry", "[schema][roundtrip]") {
    check_roundtrip(full_PlanEntry());
    check_roundtrip(acp::schema::PlanEntry{});
}

TEST_CASE("roundtrip Plan", "[schema][roundtrip]") {
    check_roundtrip(full_Plan());
    check_roundtrip(acp::schema::Plan{});
}

TEST_CASE("roundtrip PlanItems", "[schema][roundtrip]") {
    check_roundtrip(full_PlanItems());
    check_roundtrip(acp::schema::PlanItems{});
}

TEST_CASE("roundtrip PlanMarkdown", "[schema][roundtrip]") {
    check_roundtrip(full_PlanMarkdown());
    check_roundtrip(acp::schema::PlanMarkdown{});
}

TEST_CASE("roundtrip PlanRemoved", "[schema][roundtrip]") {
    check_roundtrip(full_PlanRemoved());
    check_roundtrip(acp::schema::PlanRemoved{});
}

TEST_CASE("roundtrip PlanUpdateContent", "[schema][roundtrip]") {
    for (const auto& value : all_PlanUpdateContent()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip PlanUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_PlanUpdate());
    check_roundtrip(acp::schema::PlanUpdate{});
}

TEST_CASE("roundtrip PromptRequest", "[schema][roundtrip]") {
    check_roundtrip(full_PromptRequest());
    check_roundtrip(acp::schema::PromptRequest{});
}

TEST_CASE("roundtrip PromptResponse", "[schema][roundtrip]") {
    check_roundtrip(full_PromptResponse());
    check_roundtrip(acp::schema::PromptResponse{});
}

TEST_CASE("roundtrip ReadTextFileRequest", "[schema][roundtrip]") {
    check_roundtrip(full_ReadTextFileRequest());
    check_roundtrip(acp::schema::ReadTextFileRequest{});
}

TEST_CASE("roundtrip ReadTextFileResponse", "[schema][roundtrip]") {
    check_roundtrip(full_ReadTextFileResponse());
    check_roundtrip(acp::schema::ReadTextFileResponse{});
}

TEST_CASE("roundtrip ReleaseTerminalRequest", "[schema][roundtrip]") {
    check_roundtrip(full_ReleaseTerminalRequest());
    check_roundtrip(acp::schema::ReleaseTerminalRequest{});
}

TEST_CASE("roundtrip ReleaseTerminalResponse", "[schema][roundtrip]") {
    check_roundtrip(full_ReleaseTerminalResponse());
    check_roundtrip(acp::schema::ReleaseTerminalResponse{});
}

TEST_CASE("roundtrip RequestPermissionOutcomeCancelled", "[schema][roundtrip]") {
    check_roundtrip(full_RequestPermissionOutcomeCancelled());
    check_roundtrip(acp::schema::RequestPermissionOutcomeCancelled{});
}

TEST_CASE("roundtrip SelectedPermissionOutcome", "[schema][roundtrip]") {
    check_roundtrip(full_SelectedPermissionOutcome());
    check_roundtrip(acp::schema::SelectedPermissionOutcome{});
}

TEST_CASE("roundtrip RequestPermissionOutcome", "[schema][roundtrip]") {
    for (const auto& value : all_RequestPermissionOutcome()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip SessionReference", "[schema][roundtrip]") {
    check_roundtrip(full_SessionReference());
    check_roundtrip(acp::schema::SessionReference{});
}

TEST_CASE("roundtrip Terminal", "[schema][roundtrip]") {
    check_roundtrip(full_Terminal());
    check_roundtrip(acp::schema::Terminal{});
}

TEST_CASE("roundtrip ToolCallContentUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_ToolCallContentUnknown());
}

TEST_CASE("roundtrip ToolCallContent", "[schema][roundtrip]") {
    for (const auto& value : all_ToolCallContent()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip ToolCallLocation", "[schema][roundtrip]") {
    check_roundtrip(full_ToolCallLocation());
    check_roundtrip(acp::schema::ToolCallLocation{});
}

TEST_CASE("roundtrip ToolCallUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_ToolCallUpdate());
    check_roundtrip(acp::schema::ToolCallUpdate{});
}

TEST_CASE("roundtrip RequestPermissionRequest", "[schema][roundtrip]") {
    check_roundtrip(full_RequestPermissionRequest());
    check_roundtrip(acp::schema::RequestPermissionRequest{});
}

TEST_CASE("roundtrip RequestPermissionResponse", "[schema][roundtrip]") {
    check_roundtrip(full_RequestPermissionResponse());
    check_roundtrip(acp::schema::RequestPermissionResponse{});
}

TEST_CASE("roundtrip RequiresActionStateUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_RequiresActionStateUpdate());
    check_roundtrip(acp::schema::RequiresActionStateUpdate{});
}

TEST_CASE("roundtrip ResumeSessionRequest", "[schema][roundtrip]") {
    check_roundtrip(full_ResumeSessionRequest());
    check_roundtrip(acp::schema::ResumeSessionRequest{});
}

TEST_CASE("roundtrip ResumeSessionResponse", "[schema][roundtrip]") {
    check_roundtrip(full_ResumeSessionResponse());
    check_roundtrip(acp::schema::ResumeSessionResponse{});
}

TEST_CASE("roundtrip RunningStateUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_RunningStateUpdate());
    check_roundtrip(acp::schema::RunningStateUpdate{});
}

TEST_CASE("roundtrip SessionCancelCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SessionCancelCapabilities());
    check_roundtrip(acp::schema::SessionCancelCapabilities{});
}

TEST_CASE("roundtrip SessionInfoUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_SessionInfoUpdate());
    check_roundtrip(acp::schema::SessionInfoUpdate{});
}

TEST_CASE("roundtrip SessionMessage", "[schema][roundtrip]") {
    check_roundtrip(full_SessionMessage());
    check_roundtrip(acp::schema::SessionMessage{});
}

TEST_CASE("roundtrip SessionMessageChunk", "[schema][roundtrip]") {
    check_roundtrip(full_SessionMessageChunk());
    check_roundtrip(acp::schema::SessionMessageChunk{});
}

TEST_CASE("roundtrip SessionUpdateUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_SessionUpdateUnknown());
}

TEST_CASE("roundtrip StateUpdateUnknown", "[schema][roundtrip]") {
    check_roundtrip(full_StateUpdateUnknown());
}

TEST_CASE("roundtrip UnknownStateUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_UnknownStateUpdate());
    check_roundtrip(acp::schema::UnknownStateUpdate{});
}

TEST_CASE("roundtrip StateUpdate", "[schema][roundtrip]") {
    for (const auto& value : all_StateUpdate()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip SubagentSessionCapabilities", "[schema][roundtrip]") {
    check_roundtrip(full_SubagentSessionCapabilities());
    check_roundtrip(acp::schema::SubagentSessionCapabilities{});
}

TEST_CASE("roundtrip SubagentUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_SubagentUpdate());
    check_roundtrip(acp::schema::SubagentUpdate{});
}

TEST_CASE("roundtrip ToolCall", "[schema][roundtrip]") {
    check_roundtrip(full_ToolCall());
    check_roundtrip(acp::schema::ToolCall{});
}

TEST_CASE("roundtrip UsageUpdate", "[schema][roundtrip]") {
    check_roundtrip(full_UsageUpdate());
    check_roundtrip(acp::schema::UsageUpdate{});
}

TEST_CASE("roundtrip UserMessageChunk", "[schema][roundtrip]") {
    check_roundtrip(full_UserMessageChunk());
    check_roundtrip(acp::schema::UserMessageChunk{});
}

TEST_CASE("roundtrip SessionUpdate", "[schema][roundtrip]") {
    for (const auto& value : all_SessionUpdate()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip SessionNotification", "[schema][roundtrip]") {
    check_roundtrip(full_SessionNotification());
    check_roundtrip(acp::schema::SessionNotification{});
}

TEST_CASE("roundtrip SetSessionConfigOptionRequestBoolean", "[schema][roundtrip]") {
    check_roundtrip(full_SetSessionConfigOptionRequestBoolean());
    check_roundtrip(acp::schema::SetSessionConfigOptionRequestBoolean{});
}

TEST_CASE("roundtrip SetSessionConfigOptionRequestValueId", "[schema][roundtrip]") {
    check_roundtrip(full_SetSessionConfigOptionRequestValueId());
    check_roundtrip(acp::schema::SetSessionConfigOptionRequestValueId{});
}

TEST_CASE("roundtrip SetSessionConfigOptionRequestValue", "[schema][roundtrip]") {
    for (const auto& value : all_SetSessionConfigOptionRequestValue()) {
        check_roundtrip(value);
    }
}

TEST_CASE("roundtrip SetSessionConfigOptionRequest", "[schema][roundtrip]") {
    check_roundtrip(full_SetSessionConfigOptionRequest());
    check_roundtrip(acp::schema::SetSessionConfigOptionRequest{});
}

TEST_CASE("roundtrip SetSessionConfigOptionResponse", "[schema][roundtrip]") {
    check_roundtrip(full_SetSessionConfigOptionResponse());
    check_roundtrip(acp::schema::SetSessionConfigOptionResponse{});
}

TEST_CASE("roundtrip SetSessionModeRequest", "[schema][roundtrip]") {
    check_roundtrip(full_SetSessionModeRequest());
    check_roundtrip(acp::schema::SetSessionModeRequest{});
}

TEST_CASE("roundtrip SetSessionModeResponse", "[schema][roundtrip]") {
    check_roundtrip(full_SetSessionModeResponse());
    check_roundtrip(acp::schema::SetSessionModeResponse{});
}

TEST_CASE("roundtrip TerminalExitStatus", "[schema][roundtrip]") {
    check_roundtrip(full_TerminalExitStatus());
    check_roundtrip(acp::schema::TerminalExitStatus{});
}

TEST_CASE("roundtrip TerminalOutputRequest", "[schema][roundtrip]") {
    check_roundtrip(full_TerminalOutputRequest());
    check_roundtrip(acp::schema::TerminalOutputRequest{});
}

TEST_CASE("roundtrip TerminalOutputResponse", "[schema][roundtrip]") {
    check_roundtrip(full_TerminalOutputResponse());
    check_roundtrip(acp::schema::TerminalOutputResponse{});
}

TEST_CASE("roundtrip WaitForTerminalExitRequest", "[schema][roundtrip]") {
    check_roundtrip(full_WaitForTerminalExitRequest());
    check_roundtrip(acp::schema::WaitForTerminalExitRequest{});
}

TEST_CASE("roundtrip WaitForTerminalExitResponse", "[schema][roundtrip]") {
    check_roundtrip(full_WaitForTerminalExitResponse());
    check_roundtrip(acp::schema::WaitForTerminalExitResponse{});
}

TEST_CASE("roundtrip WriteTextFileRequest", "[schema][roundtrip]") {
    check_roundtrip(full_WriteTextFileRequest());
    check_roundtrip(acp::schema::WriteTextFileRequest{});
}

TEST_CASE("roundtrip WriteTextFileResponse", "[schema][roundtrip]") {
    check_roundtrip(full_WriteTextFileResponse());
    check_roundtrip(acp::schema::WriteTextFileResponse{});
}

TEST_CASE("roundtrip CompactionStatus", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::CompactionStatus{acp::schema::CompactionStatusKnown::in_progress});
    check_roundtrip(acp::schema::CompactionStatus{acp::schema::CompactionStatusKnown::completed});
    check_roundtrip(acp::schema::CompactionStatus{acp::schema::CompactionStatusKnown::failed});
    check_roundtrip(acp::schema::CompactionStatus{acp::schema::CompactionStatusKnown::cancelled});
    check_roundtrip(acp::schema::CompactionStatus::from_wire("x_future"));
}

TEST_CASE("roundtrip ElicitationSchemaType", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::ElicitationSchemaType{acp::schema::ElicitationSchemaType::object});
}

TEST_CASE("roundtrip NoticeSeverity", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::NoticeSeverity{acp::schema::NoticeSeverityKnown::info});
    check_roundtrip(acp::schema::NoticeSeverity{acp::schema::NoticeSeverityKnown::warning});
    check_roundtrip(acp::schema::NoticeSeverity{acp::schema::NoticeSeverityKnown::error});
    check_roundtrip(acp::schema::NoticeSeverity::from_wire("x_future"));
}

TEST_CASE("roundtrip PermissionOptionKind", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::PermissionOptionKind{acp::schema::PermissionOptionKind::allow_once});
    check_roundtrip(acp::schema::PermissionOptionKind{acp::schema::PermissionOptionKind::allow_always});
    check_roundtrip(acp::schema::PermissionOptionKind{acp::schema::PermissionOptionKind::reject_once});
    check_roundtrip(acp::schema::PermissionOptionKind{acp::schema::PermissionOptionKind::reject_always});
}

TEST_CASE("roundtrip PlanEntryPriority", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::PlanEntryPriority{acp::schema::PlanEntryPriority::high});
    check_roundtrip(acp::schema::PlanEntryPriority{acp::schema::PlanEntryPriority::medium});
    check_roundtrip(acp::schema::PlanEntryPriority{acp::schema::PlanEntryPriority::low});
}

TEST_CASE("roundtrip PlanEntryStatus", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::PlanEntryStatus{acp::schema::PlanEntryStatus::pending});
    check_roundtrip(acp::schema::PlanEntryStatus{acp::schema::PlanEntryStatus::in_progress});
    check_roundtrip(acp::schema::PlanEntryStatus{acp::schema::PlanEntryStatus::completed});
}

TEST_CASE("roundtrip Role", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::Role{acp::schema::Role::assistant});
    check_roundtrip(acp::schema::Role{acp::schema::Role::user});
}

TEST_CASE("roundtrip SessionConfigOptionCategory", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::SessionConfigOptionCategory{acp::schema::SessionConfigOptionCategoryKnown::mode});
    check_roundtrip(acp::schema::SessionConfigOptionCategory{acp::schema::SessionConfigOptionCategoryKnown::model});
    check_roundtrip(acp::schema::SessionConfigOptionCategory{acp::schema::SessionConfigOptionCategoryKnown::model_config});
    check_roundtrip(acp::schema::SessionConfigOptionCategory{acp::schema::SessionConfigOptionCategoryKnown::speed});
    check_roundtrip(acp::schema::SessionConfigOptionCategory{acp::schema::SessionConfigOptionCategoryKnown::thought_level});
    check_roundtrip(acp::schema::SessionConfigOptionCategory::from_wire("x_future"));
}

TEST_CASE("roundtrip StopReason", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::StopReason{acp::schema::StopReason::end_turn});
    check_roundtrip(acp::schema::StopReason{acp::schema::StopReason::max_tokens});
    check_roundtrip(acp::schema::StopReason{acp::schema::StopReason::max_turn_requests});
    check_roundtrip(acp::schema::StopReason{acp::schema::StopReason::refusal});
    check_roundtrip(acp::schema::StopReason{acp::schema::StopReason::cancelled});
}

TEST_CASE("roundtrip StringFormat", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::StringFormat{acp::schema::StringFormat::email});
    check_roundtrip(acp::schema::StringFormat{acp::schema::StringFormat::uri});
    check_roundtrip(acp::schema::StringFormat{acp::schema::StringFormat::date});
    check_roundtrip(acp::schema::StringFormat{acp::schema::StringFormat::date_time});
}

TEST_CASE("roundtrip SystemPromptMode", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::SystemPromptMode{acp::schema::SystemPromptModeKnown::append});
    check_roundtrip(acp::schema::SystemPromptMode{acp::schema::SystemPromptModeKnown::override});
    check_roundtrip(acp::schema::SystemPromptMode::from_wire("x_future"));
}

TEST_CASE("roundtrip ToolCallStatus", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::ToolCallStatus{acp::schema::ToolCallStatus::pending});
    check_roundtrip(acp::schema::ToolCallStatus{acp::schema::ToolCallStatus::in_progress});
    check_roundtrip(acp::schema::ToolCallStatus{acp::schema::ToolCallStatus::completed});
    check_roundtrip(acp::schema::ToolCallStatus{acp::schema::ToolCallStatus::failed});
}

TEST_CASE("roundtrip ToolKind", "[schema][roundtrip]") {
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::read});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::edit});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::delete_});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::move});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::search});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::execute});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::think});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::fetch});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::switch_mode});
    check_roundtrip(acp::schema::ToolKind{acp::schema::ToolKind::other});
}
