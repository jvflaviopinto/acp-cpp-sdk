// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#pragma once

#include "acp/core/raw_json.hpp"
#include "acp/schema/enums.hpp"
#include "acp/schema/ids.hpp"

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace acp::schema {

/// Logout capabilities supported by the agent.
struct LogoutCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const LogoutCapabilities&, const LogoutCapabilities&) = default;
};

/// Authentication-related capabilities supported by the agent.
struct AgentAuthCapabilities {
    /// Whether the agent supports the logout method.
    std::optional<LogoutCapabilities> logout;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AgentAuthCapabilities&, const AgentAuthCapabilities&) = default;
};

/// MCP capabilities supported by the agent
struct McpCapabilities {
    /// Agent supports `http` MCP servers.
    std::optional<bool> http;
    /// Agent supports `sse` MCP servers.
    std::optional<bool> sse;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const McpCapabilities&, const McpCapabilities&) = default;
};

/// Prompt capabilities supported by the agent in `session/prompt` requests.
struct PromptCapabilities {
    /// Agent supports `image` content blocks.
    std::optional<bool> image;
    /// Agent supports `audio` content blocks.
    std::optional<bool> audio;
    /// Agent supports embedded context in `session/prompt` requests.
    std::optional<bool> embedded_context;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PromptCapabilities&, const PromptCapabilities&) = default;
};

/// Capabilities for additional session directories support.
struct SessionAdditionalDirectoriesCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionAdditionalDirectoriesCapabilities&, const SessionAdditionalDirectoriesCapabilities&) = default;
};

/// Capabilities for the `session/close` method.
struct SessionCloseCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionCloseCapabilities&, const SessionCloseCapabilities&) = default;
};

/// Capabilities for the `session/delete` method.
struct SessionDeleteCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionDeleteCapabilities&, const SessionDeleteCapabilities&) = default;
};

/// Capabilities for the `session/list` method.
struct SessionListCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionListCapabilities&, const SessionListCapabilities&) = default;
};

/// Capabilities for the `session/resume` method.
struct SessionResumeCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionResumeCapabilities&, const SessionResumeCapabilities&) = default;
};

/// Capabilities for the `override` system prompt mode.
struct SessionSystemPromptOverrideCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionSystemPromptOverrideCapabilities&, const SessionSystemPromptOverrideCapabilities&) = default;
};

/// System prompt delivery modes the agent supports in addition to `append`.
struct SessionSystemPromptModeCapabilities {
    /// Whether the agent supports `override` mode.
    std::optional<SessionSystemPromptOverrideCapabilities> override;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionSystemPromptModeCapabilities&, const SessionSystemPromptModeCapabilities&) = default;
};

/// Capabilities for client-provided system prompts.
struct SessionSystemPromptCapabilities {
    /// Delivery modes the agent supports in addition to `append`.
    std::optional<SessionSystemPromptModeCapabilities> mode;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionSystemPromptCapabilities&, const SessionSystemPromptCapabilities&) = default;
};

/// Session capabilities supported by the agent.
struct SessionCapabilities {
    /// Whether the agent supports `session/list`.
    std::optional<SessionListCapabilities> list;
    /// Whether the agent supports `session/delete`.
    std::optional<SessionDeleteCapabilities> delete_session;
    /// Whether the agent supports `additionalDirectories` on supported session lifecycle requests.
    std::optional<SessionAdditionalDirectoriesCapabilities> additional_directories;
    /// Whether the agent supports `systemPrompt` on session lifecycle requests.
    std::optional<SessionSystemPromptCapabilities> system_prompt;
    /// Whether the agent supports `session/resume`.
    std::optional<SessionResumeCapabilities> resume;
    /// Whether the agent supports `session/close`.
    std::optional<SessionCloseCapabilities> close;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionCapabilities&, const SessionCapabilities&) = default;
};

/// Capabilities supported by the agent.
struct AgentCapabilities {
    /// Whether the agent supports `session/load`.
    std::optional<bool> load_session;
    /// Prompt capabilities supported by the agent.
    std::optional<PromptCapabilities> prompt_capabilities;
    /// MCP capabilities supported by the agent.
    std::optional<McpCapabilities> mcp_capabilities;
    /// Session lifecycle and prompt capabilities advertised by the agent.
    std::optional<SessionCapabilities> session_capabilities;
    /// Authentication-related capabilities supported by the agent.
    std::optional<AgentAuthCapabilities> auth;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AgentCapabilities&, const AgentCapabilities&) = default;
};

/// Optional annotations for the client. The client can use annotations to inform how objects are used or displayed
struct Annotations {
    /// Intended recipients for this content, such as the user or assistant.
    std::optional<std::vector<Role>> audience;
    /// Timestamp indicating when the underlying resource was last modified.
    std::optional<std::string> last_modified;
    /// Relative importance of this content when clients choose what to surface.
    std::optional<double> priority;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const Annotations&, const Annotations&) = default;
};

/// Audio provided to or from an LLM.
struct AudioContent {
    /// Optional annotations that help clients decide how to display or route this content.
    std::optional<Annotations> annotations;
    /// Base64-encoded media payload.
    std::string data{};
    /// MIME type describing the encoded media payload.
    std::string mime_type{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AudioContent&, const AudioContent&) = default;
};

/// Alternativa desconhecida de `ContentBlock`: o valor do discriminador e o objeto original.
struct ContentBlockUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const ContentBlockUnknown&, const ContentBlockUnknown&) = default;
};

/// Binary resource contents.
struct BlobResourceContents {
    /// Base64-encoded bytes for a binary resource payload.
    std::string blob{};
    /// MIME type describing the encoded media payload.
    std::optional<std::string> mime_type;
    /// URI associated with this resource or media payload.
    std::string uri{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const BlobResourceContents&, const BlobResourceContents&) = default;
};

/// Text-based resource contents.
struct TextResourceContents {
    /// MIME type describing the encoded media payload.
    std::optional<std::string> mime_type;
    /// Text payload carried by this content block.
    std::string text{};
    /// URI associated with this resource or media payload.
    std::string uri{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const TextResourceContents&, const TextResourceContents&) = default;
};

/// Resource content that can be embedded in a message.
using EmbeddedResourceResource = std::variant<TextResourceContents, BlobResourceContents>;

/// The contents of a resource, embedded into a prompt or tool call result.
struct EmbeddedResource {
    /// Optional annotations that help clients decide how to display or route this content.
    std::optional<Annotations> annotations;
    /// Embedded resource payload, either text or binary data.
    EmbeddedResourceResource resource{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const EmbeddedResource&, const EmbeddedResource&) = default;
};

/// An image provided to or from an LLM.
struct ImageContent {
    /// Optional annotations that help clients decide how to display or route this content.
    std::optional<Annotations> annotations;
    /// Base64-encoded media payload.
    std::string data{};
    /// MIME type describing the encoded media payload.
    std::string mime_type{};
    /// URI associated with this resource or media payload.
    std::optional<std::string> uri;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ImageContent&, const ImageContent&) = default;
};

/// A resource that the server is capable of reading, included in a prompt or tool call result.
struct ResourceLink {
    /// Optional annotations that help clients decide how to display or route this content.
    std::optional<Annotations> annotations;
    /// Optional human-readable details shown with this protocol object.
    std::optional<std::string> description;
    /// MIME type describing the encoded media payload.
    std::optional<std::string> mime_type;
    /// Human-readable name shown for this protocol object.
    std::string name{};
    /// Optional size of the linked resource in bytes, if known.
    std::optional<std::int64_t> size;
    /// Optional display title for end-user UI.
    std::optional<std::string> title;
    /// URI associated with this resource or media payload.
    std::string uri{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ResourceLink&, const ResourceLink&) = default;
};

/// Text provided to or from an LLM.
struct TextContent {
    /// Optional annotations that help clients decide how to display or route this content.
    std::optional<Annotations> annotations;
    /// Text payload carried by this content block.
    std::string text{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const TextContent&, const TextContent&) = default;
};

/// Content blocks represent displayable information in the Agent Client Protocol.
using ContentBlock = std::variant<TextContent, ImageContent, AudioContent, ResourceLink, EmbeddedResource, ContentBlockUnknown>;

/// A streamed item of content
struct ContentChunk {
    /// A single item of content
    ContentBlock content{};
    /// A unique identifier for the message this chunk belongs to.
    std::optional<MessageId> message_id;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ContentChunk&, const ContentChunk&) = default;
};

/// Alternativa `agent_message_chunk` de `SessionUpdate`.
struct AgentMessageChunk : ContentChunk {

    friend bool operator==(const AgentMessageChunk&, const AgentMessageChunk&) = default;
};

/// Alternativa `agent_thought_chunk` de `SessionUpdate`.
struct AgentThoughtChunk : ContentChunk {

    friend bool operator==(const AgentThoughtChunk&, const AgentThoughtChunk&) = default;
};

/// Authentication capabilities supported by the client.
struct AuthCapabilities {
    /// Whether the client supports `terminal` authentication methods.
    std::optional<bool> terminal;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AuthCapabilities&, const AuthCapabilities&) = default;
};

/// Agent handles authentication itself through `authenticate`.
struct AuthMethodAgent {
    /// Unique identifier for this authentication method.
    AuthMethodId id{};
    /// Human-readable name of the authentication method.
    std::string name{};
    /// Optional human-readable description of this authentication method.
    std::optional<std::string> description;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AuthMethodAgent&, const AuthMethodAgent&) = default;
};

/// Terminal-based authentication method.
struct AuthMethodTerminal {
    /// Unique identifier for this authentication method.
    AuthMethodId id{};
    /// Human-readable name of the authentication method.
    std::string name{};
    /// Optional human-readable description of this authentication method.
    std::optional<std::string> description;
    /// Additional arguments to append to the configured agent invocation for terminal auth.
    std::optional<std::vector<std::string>> args;
    /// Additional environment variables to set on the configured agent invocation for terminal auth.
    /// These values override same-named variables in the base launch configuration.
    std::optional<std::map<std::string, std::string>> env;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AuthMethodTerminal&, const AuthMethodTerminal&) = default;
};

/// Describes an available authentication method.
using AuthMethod = std::variant<AuthMethodTerminal, AuthMethodAgent>;

/// Request parameters for the authenticate method.
struct AuthenticateRequest {
    /// The ID of the authentication method to use.
    /// Must be one of the methods advertised in the initialize response.
    AuthMethodId method_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AuthenticateRequest&, const AuthenticateRequest&) = default;
};

/// Response to the `authenticate` method.
struct AuthenticateResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AuthenticateResponse&, const AuthenticateResponse&) = default;
};

/// All text that was typed after the command name is provided as input.
struct UnstructuredCommandInput {
    /// A hint to display when the input hasn't been provided yet
    std::string hint{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const UnstructuredCommandInput&, const UnstructuredCommandInput&) = default;
};

/// The input specification for a command.
using AvailableCommandInput = std::variant<UnstructuredCommandInput>;

/// Information about a command.
struct AvailableCommand {
    /// Command name (e.g., `create_plan`, `research_codebase`).
    std::string name{};
    /// Human-readable description of what the command does.
    std::string description{};
    /// Input for the command if required
    std::optional<AvailableCommandInput> input;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AvailableCommand&, const AvailableCommand&) = default;
};

/// Available commands are ready or have changed
struct AvailableCommandsUpdate {
    /// Commands the agent can execute
    std::vector<AvailableCommand> available_commands{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const AvailableCommandsUpdate&, const AvailableCommandsUpdate&) = default;
};

/// Capabilities for boolean session configuration options.
struct BooleanConfigOptionCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const BooleanConfigOptionCapabilities&, const BooleanConfigOptionCapabilities&) = default;
};

/// Schema for boolean properties in an elicitation form.
struct BooleanPropertySchema {
    /// Optional title for the property.
    std::optional<std::string> title;
    /// Human-readable description.
    std::optional<std::string> description;
    /// Default value.
    std::optional<bool> default_value;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const BooleanPropertySchema&, const BooleanPropertySchema&) = default;
};

/// Notification to cancel ongoing operations for a session.
struct CancelNotification {
    /// The ID of the session to cancel operations for.
    SessionId session_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CancelNotification&, const CancelNotification&) = default;
};

/// JSON RPC Request Id
using RequestId = std::variant<std::nullptr_t, std::int64_t, std::string>;

/// Notification to cancel an ongoing request.
struct CancelRequestNotification {
    /// The ID of the request to cancel.
    RequestId request_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CancelRequestNotification&, const CancelRequestNotification&) = default;
};

/// Client support for ID-addressed context compaction updates.
struct CompactionCapabilities {

    friend bool operator==(const CompactionCapabilities&, const CompactionCapabilities&) = default;
};

/// Client support for presenting live notices to the user.
struct NoticeCapabilities {

    friend bool operator==(const NoticeCapabilities&, const NoticeCapabilities&) = default;
};

/// Session configuration option capabilities supported by the client.
struct SessionConfigOptionsCapabilities {
    /// Whether the client supports boolean session configuration options.
    std::optional<BooleanConfigOptionCapabilities> boolean;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionConfigOptionsCapabilities&, const SessionConfigOptionsCapabilities&) = default;
};

/// Session-related capabilities supported by the client.
struct ClientSessionCapabilities {
    /// Support for ID-addressed context compaction updates. Omitted or `null`
    /// means unsupported. `{}` advertises the complete compaction contract.
    std::optional<CompactionCapabilities> compaction;
    /// Config option capabilities supported by the client.
    std::optional<SessionConfigOptionsCapabilities> config_options;
    /// Support for live user-facing `notice` session updates.
    std::optional<NoticeCapabilities> notices;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ClientSessionCapabilities&, const ClientSessionCapabilities&) = default;
};

/// Form-based elicitation capabilities.
struct ElicitationFormCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ElicitationFormCapabilities&, const ElicitationFormCapabilities&) = default;
};

/// URL-based elicitation capabilities.
struct ElicitationUrlCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ElicitationUrlCapabilities&, const ElicitationUrlCapabilities&) = default;
};

/// Elicitation capabilities supported by the client.
struct ElicitationCapabilities {
    /// Whether the client supports form-based elicitation.
    std::optional<ElicitationFormCapabilities> form;
    /// Whether the client supports URL-based elicitation.
    std::optional<ElicitationUrlCapabilities> url;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ElicitationCapabilities&, const ElicitationCapabilities&) = default;
};

/// File system capabilities that a client may support.
struct FileSystemCapabilities {
    /// Whether the Client supports `fs/read_text_file` requests.
    std::optional<bool> read_text_file;
    /// Whether the Client supports `fs/write_text_file` requests.
    std::optional<bool> write_text_file;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const FileSystemCapabilities&, const FileSystemCapabilities&) = default;
};

/// Capabilities for receiving `plan_update` and `plan_removed` session updates.
struct PlanCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PlanCapabilities&, const PlanCapabilities&) = default;
};

/// Capability marker for exposing reusable child sessions as restricted ACP sessions.
struct SubagentCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SubagentCapabilities&, const SubagentCapabilities&) = default;
};

/// Capabilities supported by the client.
struct ClientCapabilities {
    /// File system capabilities supported by the client.
    /// Determines which file operations the agent can request.
    std::optional<FileSystemCapabilities> fs;
    /// Whether the Client support all `terminal/*` methods.
    std::optional<bool> terminal;
    /// Session-related capabilities supported by the client.
    std::optional<ClientSessionCapabilities> session;
    /// Whether the client understands exposed subagent sessions.
    std::optional<SubagentCapabilities> subagents;
    /// Whether the Client supports `plan_update` and `plan_removed` session updates.
    std::optional<PlanCapabilities> plan;
    /// Authentication capabilities supported by the client.
    /// Determines which authentication method types the agent may include
    /// in its `InitializeResponse`.
    std::optional<AuthCapabilities> auth;
    /// Elicitation capabilities supported by the client.
    /// Determines which elicitation modes the agent may use.
    std::optional<ElicitationCapabilities> elicitation;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ClientCapabilities&, const ClientCapabilities&) = default;
};

/// Request parameters for closing an active session.
struct CloseSessionRequest {
    /// The ID of the session to close.
    SessionId session_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CloseSessionRequest&, const CloseSessionRequest&) = default;
};

/// Response from closing a session.
struct CloseSessionResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CloseSessionResponse&, const CloseSessionResponse&) = default;
};

/// A content block appended to a compaction's summary. A first-seen ID creates
/// an in-progress compaction. Chunks append in receive order.
/// Agents MUST only send this update when the Client advertised
/// the `session.compaction` Client capability.
struct CompactionSummaryChunk {
    /// ID of the compaction whose summary receives this content.
    CompactionId compaction_id{};
    /// One content block to append.
    ContentBlock content{};
    /// Metadata scoped to this chunk. Omission and `null` both mean absent.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CompactionSummaryChunk&, const CompactionSummaryChunk&) = default;
};

/// A context compaction upsert. The first notification fixes the compaction's
/// timeline position. Later updates with the same ID patch that entity in place.
/// Agents MUST only send this update when the Client advertised
/// the `session.compaction` Client capability.
struct CompactionUpdate {
    /// The Agent-owned ID of this compaction, unique within the session.
    CompactionId compaction_id{};
    /// Current lifecycle status.
    CompactionStatus status{};
    /// Complete replacement user-displayable summary content for the compaction.
    std::optional<std::vector<ContentBlock>> summary;
    /// Human-readable error details for the compaction.
    std::optional<std::string> error;
    /// Extensible metadata patch for this compaction.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CompactionUpdate&, const CompactionUpdate&) = default;
};

/// Notification sent by the agent when a URL-based elicitation is complete.
struct CompleteElicitationNotification {
    /// The ID of the elicitation that completed.
    ElicitationId elicitation_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CompleteElicitationNotification&, const CompleteElicitationNotification&) = default;
};

/// A boolean on/off toggle session configuration option payload.
struct SessionConfigBoolean {
    /// The current value of the boolean option.
    bool current_value{};

    friend bool operator==(const SessionConfigBoolean&, const SessionConfigBoolean&) = default;
};

/// A possible value for a session configuration option.
struct SessionConfigSelectOption {
    /// Unique identifier for this option value.
    SessionConfigValueId value{};
    /// Human-readable label for this option value.
    std::string name{};
    /// Optional description for this option value.
    std::optional<std::string> description;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionConfigSelectOption&, const SessionConfigSelectOption&) = default;
};

/// A group of possible values for a session configuration option.
struct SessionConfigSelectGroup {
    /// Unique identifier for this group.
    SessionConfigGroupId group{};
    /// Human-readable label for this group.
    std::string name{};
    /// The set of option values in this group.
    std::vector<SessionConfigSelectOption> options{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionConfigSelectGroup&, const SessionConfigSelectGroup&) = default;
};

/// Possible values for a session configuration option.
using SessionConfigSelectOptions = std::variant<std::vector<SessionConfigSelectOption>, std::vector<SessionConfigSelectGroup>>;

/// A single-value selector (dropdown) session configuration option payload.
struct SessionConfigSelect {
    /// The currently selected value.
    SessionConfigValueId current_value{};
    /// The set of selectable options.
    SessionConfigSelectOptions options{};

    friend bool operator==(const SessionConfigSelect&, const SessionConfigSelect&) = default;
};

/// União embutida em `SessionConfigOption`.
using SessionConfigOptionKind = std::variant<SessionConfigSelect, SessionConfigBoolean>;

/// A session configuration option selector and its current state.
struct SessionConfigOption {
    /// Unique identifier for the configuration option.
    SessionConfigId id{};
    /// Human-readable label for the option.
    std::string name{};
    /// Optional description for the Client to display to the user.
    std::optional<std::string> description;
    /// Optional semantic category for this option (UX only).
    std::optional<SessionConfigOptionCategory> category;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;
    /// União embutida: seus campos ficam no mesmo objeto JSON.
    std::optional<SessionConfigOptionKind> kind;

    friend bool operator==(const SessionConfigOption&, const SessionConfigOption&) = default;
};

/// Session configuration options have been updated.
struct ConfigOptionUpdate {
    /// The full set of configuration options and their current values.
    std::vector<SessionConfigOption> config_options{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ConfigOptionUpdate&, const ConfigOptionUpdate&) = default;
};

/// Standard content block (text, images, resources).
struct Content {
    /// The actual content block.
    ContentBlock content{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const Content&, const Content&) = default;
};

/// Cost information for a session.
struct Cost {
    /// Total cumulative cost for session.
    double amount{};
    /// Unit of `amount`: an ISO 4217 currency code (e.g., "USD", "EUR") for money, or another
    /// unit such as "credits".
    std::string currency{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const Cost&, const Cost&) = default;
};

/// Alternativa desconhecida de `CreateElicitationRequest`: o valor do discriminador e o objeto original.
struct CreateElicitationRequestUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const CreateElicitationRequestUnknown&, const CreateElicitationRequestUnknown&) = default;
};

/// Request-scoped elicitation, tied to a specific JSON-RPC request outside of a session
/// (e.g., during auth/configuration phases before any session is started).
struct ElicitationRequestScope {
    /// The request this elicitation is tied to.
    RequestId request_id{};

    friend bool operator==(const ElicitationRequestScope&, const ElicitationRequestScope&) = default;
};

/// Session-scoped elicitation, optionally tied to a specific tool call.
struct ElicitationSessionScope {
    /// The session this elicitation is tied to.
    SessionId session_id{};
    /// Optional tool call within the session.
    std::optional<ToolCallId> tool_call_id;

    friend bool operator==(const ElicitationSessionScope&, const ElicitationSessionScope&) = default;
};

/// União embutida em `ElicitationFormMode`.
using ElicitationFormModeScope = std::variant<ElicitationSessionScope, ElicitationRequestScope>;

/// Alternativa desconhecida de `ElicitationPropertySchema`: o valor do discriminador e o objeto original.
struct ElicitationPropertySchemaUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const ElicitationPropertySchemaUnknown&, const ElicitationPropertySchemaUnknown&) = default;
};

/// Schema for integer properties in an elicitation form.
struct IntegerPropertySchema {
    /// Optional title for the property.
    std::optional<std::string> title;
    /// Human-readable description.
    std::optional<std::string> description;
    /// Minimum value (inclusive).
    std::optional<std::int64_t> minimum;
    /// Maximum value (inclusive).
    std::optional<std::int64_t> maximum;
    /// Default value.
    std::optional<std::int64_t> default_value;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const IntegerPropertySchema&, const IntegerPropertySchema&) = default;
};

/// Alternativa desconhecida de `MultiSelectItems`: o valor do discriminador e o objeto original.
struct MultiSelectItemsUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const MultiSelectItemsUnknown&, const MultiSelectItemsUnknown&) = default;
};

/// String item schema for multi-select enum properties.
struct StringMultiSelectItems {
    /// Allowed enum values.
    std::vector<std::string> enum_values{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const StringMultiSelectItems&, const StringMultiSelectItems&) = default;
};

/// A titled enum option with a const value, human-readable title, and optional description.
struct EnumOption {
    /// The constant value for this option.
    std::string const_value{};
    /// Human-readable title for this option.
    std::string title{};
    /// Human-readable description.
    std::optional<std::string> description;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const EnumOption&, const EnumOption&) = default;
};

/// Items definition for titled multi-select enum properties.
struct TitledMultiSelectItems {
    /// Titled enum options.
    std::vector<EnumOption> any_of{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const TitledMultiSelectItems&, const TitledMultiSelectItems&) = default;
};

/// Items for a multi-select (array) property schema.
using MultiSelectItems = std::variant<StringMultiSelectItems, TitledMultiSelectItems, MultiSelectItemsUnknown>;

/// Schema for multi-select (array) properties in an elicitation form.
struct MultiSelectPropertySchema {
    /// Optional title for the property.
    std::optional<std::string> title;
    /// Human-readable description.
    std::optional<std::string> description;
    /// Minimum number of items to select.
    std::optional<std::uint64_t> min_items;
    /// Maximum number of items to select.
    std::optional<std::uint64_t> max_items;
    /// The items definition describing allowed values.
    MultiSelectItems items{};
    /// Default selected values.
    std::optional<std::vector<std::string>> default_value;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const MultiSelectPropertySchema&, const MultiSelectPropertySchema&) = default;
};

/// Schema for number (floating-point) properties in an elicitation form.
struct NumberPropertySchema {
    /// Optional title for the property.
    std::optional<std::string> title;
    /// Human-readable description.
    std::optional<std::string> description;
    /// Minimum value (inclusive).
    std::optional<double> minimum;
    /// Maximum value (inclusive).
    std::optional<double> maximum;
    /// Default value.
    std::optional<double> default_value;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const NumberPropertySchema&, const NumberPropertySchema&) = default;
};

/// Schema for string properties in an elicitation form.
struct StringPropertySchema {
    /// Optional title for the property.
    std::optional<std::string> title;
    /// Human-readable description.
    std::optional<std::string> description;
    /// Minimum string length.
    std::optional<std::uint32_t> min_length;
    /// Maximum string length.
    std::optional<std::uint32_t> max_length;
    /// Pattern the string must match.
    std::optional<std::string> pattern;
    /// String format.
    std::optional<StringFormat> format;
    /// Default value.
    std::optional<std::string> default_value;
    /// Enum values for untitled single-select enums.
    /// Optional. Omitted and `null` are equivalent and mean no untitled single-select choices are
    /// declared by `enum`.
    std::optional<std::vector<std::string>> enum_values;
    /// Titled enum options for titled single-select enums.
    /// Optional. Omitted and `null` are equivalent and mean no titled single-select choices are
    /// declared by `oneOf`.
    std::optional<std::vector<EnumOption>> one_of;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const StringPropertySchema&, const StringPropertySchema&) = default;
};

/// Property schema for elicitation form fields.
using ElicitationPropertySchema = std::variant<StringPropertySchema, NumberPropertySchema, IntegerPropertySchema, BooleanPropertySchema, MultiSelectPropertySchema, ElicitationPropertySchemaUnknown>;

/// Type-safe elicitation schema for requesting structured user input.
struct ElicitationSchema {
    /// Type discriminator. Always `"object"`.
    std::optional<ElicitationSchemaType> type;
    /// Optional title for the schema.
    std::optional<std::string> title;
    /// Property definitions (MUST be primitive types).
    std::optional<std::map<std::string, ElicitationPropertySchema>> properties;
    /// List of required property names.
    std::optional<std::vector<std::string>> required;
    /// Optional description of what this schema represents.
    std::optional<std::string> description;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ElicitationSchema&, const ElicitationSchema&) = default;
};

/// Form-based elicitation mode where the client renders a form from the provided schema.
struct ElicitationFormMode {
    /// A JSON Schema describing the form fields to present to the user.
    ElicitationSchema requested_schema{};
    /// União embutida: seus campos ficam no mesmo objeto JSON.
    ElicitationFormModeScope scope{};

    friend bool operator==(const ElicitationFormMode&, const ElicitationFormMode&) = default;
};

/// União embutida em `ElicitationUrlMode`.
using ElicitationUrlModeScope = ElicitationFormModeScope;

/// URL-based elicitation mode where the client directs the user to a URL.
struct ElicitationUrlMode {
    /// The unique identifier for this elicitation.
    ElicitationId elicitation_id{};
    /// The URL to direct the user to.
    std::string url{};
    /// União embutida: seus campos ficam no mesmo objeto JSON.
    ElicitationUrlModeScope scope{};

    friend bool operator==(const ElicitationUrlMode&, const ElicitationUrlMode&) = default;
};

/// União embutida em `CreateElicitationRequest`.
using CreateElicitationRequestMode = std::variant<ElicitationFormMode, ElicitationUrlMode, CreateElicitationRequestUnknown>;

/// Request from the agent to elicit structured user input.
struct CreateElicitationRequest {
    /// A human-readable message describing what input is needed.
    std::string message{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;
    /// União embutida: seus campos ficam no mesmo objeto JSON.
    std::optional<CreateElicitationRequestMode> mode;

    friend bool operator==(const CreateElicitationRequest&, const CreateElicitationRequest&) = default;
};

/// Alternativa `cancel` de `CreateElicitationResponse`.
struct CreateElicitationResponseCancel {

    friend bool operator==(const CreateElicitationResponseCancel&, const CreateElicitationResponseCancel&) = default;
};

/// Alternativa `decline` de `CreateElicitationResponse`.
struct CreateElicitationResponseDecline {

    friend bool operator==(const CreateElicitationResponseDecline&, const CreateElicitationResponseDecline&) = default;
};

/// Alternativa desconhecida de `CreateElicitationResponse`: o valor do discriminador e o objeto original.
struct CreateElicitationResponseUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const CreateElicitationResponseUnknown&, const CreateElicitationResponseUnknown&) = default;
};

/// Allowed wire representations for `ElicitationContentValue`.
using ElicitationContentValue = std::variant<std::string, std::int64_t, double, bool, std::vector<std::string>>;

/// The user accepted the elicitation and provided content.
struct ElicitationAcceptAction {
    /// The user-provided content, if any, as an object matching the requested schema.
    std::optional<std::map<std::string, ElicitationContentValue>> content;

    friend bool operator==(const ElicitationAcceptAction&, const ElicitationAcceptAction&) = default;
};

/// União embutida em `CreateElicitationResponse`.
using CreateElicitationResponseAction = std::variant<ElicitationAcceptAction, CreateElicitationResponseDecline, CreateElicitationResponseCancel, CreateElicitationResponseUnknown>;

/// Response from the client to an elicitation request.
struct CreateElicitationResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;
    /// União embutida: seus campos ficam no mesmo objeto JSON.
    std::optional<CreateElicitationResponseAction> action;

    friend bool operator==(const CreateElicitationResponse&, const CreateElicitationResponse&) = default;
};

/// An environment variable to set when launching an MCP server.
struct EnvVariable {
    /// The name of the environment variable.
    std::string name{};
    /// The value to set for the environment variable.
    std::string value{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const EnvVariable&, const EnvVariable&) = default;
};

/// Request to create a new terminal and execute a command.
struct CreateTerminalRequest {
    /// The session ID for this request.
    SessionId session_id{};
    /// The command to execute.
    std::string command{};
    /// Array of command arguments.
    std::optional<std::vector<std::string>> args;
    /// Environment variables for the command.
    std::optional<std::vector<EnvVariable>> env;
    /// Working directory for the command. Must be an absolute path.
    std::optional<std::string> cwd;
    /// Maximum number of output bytes to retain.
    std::optional<std::uint64_t> output_byte_limit;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CreateTerminalRequest&, const CreateTerminalRequest&) = default;
};

/// Response containing the ID of the created terminal.
struct CreateTerminalResponse {
    /// The unique identifier for the created terminal.
    TerminalId terminal_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CreateTerminalResponse&, const CreateTerminalResponse&) = default;
};

/// The current mode of the session has changed
struct CurrentModeUpdate {
    /// The ID of the current mode
    SessionModeId current_mode_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const CurrentModeUpdate&, const CurrentModeUpdate&) = default;
};

/// Request parameters for deleting an existing session from `session/list`.
struct DeleteSessionRequest {
    /// The ID of the session to delete.
    SessionId session_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const DeleteSessionRequest&, const DeleteSessionRequest&) = default;
};

/// Response from deleting a session.
struct DeleteSessionResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const DeleteSessionResponse&, const DeleteSessionResponse&) = default;
};

/// A diff representing file modifications.
struct Diff {
    /// The absolute file path being modified.
    std::string path{};
    /// The original content (omitted or `null` for new files).
    std::optional<std::string> old_text;
    /// The new content after modification.
    std::string new_text{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const Diff&, const Diff&) = default;
};

/// JSON-RPC error object.
struct Error {
    /// A number indicating the error type that occurred.
    /// This MUST be an integer as defined in the JSON-RPC specification.
    ErrorCode code{};
    /// A string providing a short description of the error.
    /// The message SHOULD be limited to a concise single sentence.
    std::string message{};
    /// Optional primitive or structured value that contains additional information about the error.
    /// This may include debugging information or context-specific details.
    std::optional<core::RawJson> data;

    friend bool operator==(const Error&, const Error&) = default;
};

/// Details of a failure that ended a child's foreground work.
struct ErrorStopReason {
    /// The failure, as a JSON-RPC error object.
    std::optional<Error> error;

    friend bool operator==(const ErrorStopReason&, const ErrorStopReason&) = default;
};

/// An HTTP header to set when making requests to the MCP server.
struct HttpHeader {
    /// The name of the HTTP header.
    std::string name{};
    /// The value to set for the HTTP header.
    std::string value{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const HttpHeader&, const HttpHeader&) = default;
};

/// Alternativa `cancelled` de `IdleStateUpdate`.
struct IdleStateUpdateCancelled {

    friend bool operator==(const IdleStateUpdateCancelled&, const IdleStateUpdateCancelled&) = default;
};

/// Alternativa `end_turn` de `IdleStateUpdate`.
struct IdleStateUpdateEndTurn {

    friend bool operator==(const IdleStateUpdateEndTurn&, const IdleStateUpdateEndTurn&) = default;
};

/// Alternativa `max_tokens` de `IdleStateUpdate`.
struct IdleStateUpdateMaxTokens {

    friend bool operator==(const IdleStateUpdateMaxTokens&, const IdleStateUpdateMaxTokens&) = default;
};

/// Alternativa `max_turn_requests` de `IdleStateUpdate`.
struct IdleStateUpdateMaxTurnRequests {

    friend bool operator==(const IdleStateUpdateMaxTurnRequests&, const IdleStateUpdateMaxTurnRequests&) = default;
};

/// Alternativa `none` de `IdleStateUpdate`.
struct IdleStateUpdateNone {

    friend bool operator==(const IdleStateUpdateNone&, const IdleStateUpdateNone&) = default;
};

/// Alternativa `refusal` de `IdleStateUpdate`.
struct IdleStateUpdateRefusal {

    friend bool operator==(const IdleStateUpdateRefusal&, const IdleStateUpdateRefusal&) = default;
};

/// Alternativa desconhecida de `IdleStateUpdate`: o valor do discriminador e o objeto original.
struct IdleStateUpdateUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const IdleStateUpdateUnknown&, const IdleStateUpdateUnknown&) = default;
};

/// União embutida em `IdleStateUpdate`.
using IdleStateUpdateStopReason = std::variant<IdleStateUpdateEndTurn, IdleStateUpdateMaxTokens, IdleStateUpdateMaxTurnRequests, IdleStateUpdateRefusal, IdleStateUpdateCancelled, ErrorStopReason, IdleStateUpdateNone, IdleStateUpdateUnknown>;

/// Foreground work is not in progress. The parent can give the child more work.
struct IdleStateUpdate {
    /// The _meta property is reserved by ACP for additional metadata.
    /// Implementations MUST NOT make assumptions about values at these keys.
    /// Optional. Omitted and `null` mean no metadata for this state snapshot.
    std::optional<core::RawJson> meta;
    /// União embutida: seus campos ficam no mesmo objeto JSON.
    IdleStateUpdateStopReason stop_reason{};

    friend bool operator==(const IdleStateUpdate&, const IdleStateUpdate&) = default;
};

/// Metadata about the implementation of the client or agent.
/// Describes the name and version of an ACP implementation, with an optional
/// title for UI representation.
struct Implementation {
    /// Intended for programmatic or logical use, but can be used as a display
    /// name fallback if title isn't present.
    std::string name{};
    /// Intended for UI and end-user contexts and optimized to be human-readable
    /// and easily understood.
    std::optional<std::string> title;
    /// Version of the implementation. Can be displayed to the user or used
    /// for debugging or metrics purposes. (e.g. "1.0.0").
    std::string version{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const Implementation&, const Implementation&) = default;
};

/// Request parameters for the initialize method.
struct InitializeRequest {
    /// The latest protocol version supported by the client.
    ProtocolVersion protocol_version{};
    /// Capabilities supported by the client.
    std::optional<ClientCapabilities> client_capabilities;
    /// Information about the Client name and version sent to the Agent.
    std::optional<Implementation> client_info;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const InitializeRequest&, const InitializeRequest&) = default;
};

/// Response to the `initialize` method.
struct InitializeResponse {
    /// The protocol version the client specified if supported by the agent,
    /// or the latest protocol version supported by the agent.
    ProtocolVersion protocol_version{};
    /// Capabilities supported by the agent.
    std::optional<AgentCapabilities> agent_capabilities;
    /// Authentication methods supported by the agent.
    std::optional<std::vector<AuthMethod>> auth_methods;
    /// Information about the Agent name and version sent to the Client.
    std::optional<Implementation> agent_info;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const InitializeResponse&, const InitializeResponse&) = default;
};

/// Request to kill a terminal without releasing it.
struct KillTerminalRequest {
    /// The session ID for this request.
    SessionId session_id{};
    /// The ID of the terminal to kill.
    TerminalId terminal_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const KillTerminalRequest&, const KillTerminalRequest&) = default;
};

/// Response to `terminal/kill` method
struct KillTerminalResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const KillTerminalResponse&, const KillTerminalResponse&) = default;
};

/// Request parameters for listing existing sessions.
struct ListSessionsRequest {
    /// Filter sessions by working directory. Must be an absolute path.
    std::optional<std::string> cwd;
    /// Opaque cursor token from a previous response's nextCursor field for cursor-based pagination
    std::optional<std::string> cursor;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ListSessionsRequest&, const ListSessionsRequest&) = default;
};

/// Information about a session returned by session/list
struct SessionInfo {
    /// Unique identifier for the session
    SessionId session_id{};
    /// The working directory for this session. Must be an absolute path.
    std::string cwd{};
    /// Additional workspace roots reported for this session. Each path MUST be absolute.
    std::optional<std::vector<std::string>> additional_directories;
    /// Human-readable title for the session
    std::optional<std::string> title;
    /// ISO 8601 timestamp of last activity
    std::optional<std::string> updated_at;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionInfo&, const SessionInfo&) = default;
};

/// Response from listing sessions.
struct ListSessionsResponse {
    /// Array of session information objects
    std::vector<SessionInfo> sessions{};
    /// Opaque cursor token. If present, pass this in the next request's cursor parameter
    /// to fetch the next page. If absent, there are no more results.
    std::optional<std::string> next_cursor;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ListSessionsResponse&, const ListSessionsResponse&) = default;
};

/// HTTP transport configuration for MCP.
struct McpServerHttp {
    /// Human-readable name identifying this MCP server.
    std::string name{};
    /// URL to the MCP server.
    std::string url{};
    /// HTTP headers to set when making requests to the MCP server.
    std::vector<HttpHeader> headers{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const McpServerHttp&, const McpServerHttp&) = default;
};

/// SSE transport configuration for MCP.
struct McpServerSse {
    /// Human-readable name identifying this MCP server.
    std::string name{};
    /// URL to the MCP server.
    std::string url{};
    /// HTTP headers to set when making requests to the MCP server.
    std::vector<HttpHeader> headers{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const McpServerSse&, const McpServerSse&) = default;
};

/// Stdio transport configuration for MCP.
struct McpServerStdio {
    /// Human-readable name identifying this MCP server.
    std::string name{};
    /// Absolute path to the MCP server executable.
    std::string command{};
    /// Command-line arguments to pass to the MCP server.
    std::vector<std::string> args{};
    /// Environment variables to set when launching the MCP server.
    std::vector<EnvVariable> env{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const McpServerStdio&, const McpServerStdio&) = default;
};

/// Configuration for connecting to an MCP (Model Context Protocol) server.
using McpServer = std::variant<McpServerHttp, McpServerSse, McpServerStdio>;

/// Client-provided system-level instructions for a session.
struct SystemPrompt {
    /// How the Agent combines `content` with its own instructions.
    SystemPromptMode mode{};
    /// The system prompt content.
    std::vector<ContentBlock> content{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SystemPrompt&, const SystemPrompt&) = default;
};

/// Request parameters for loading an existing session.
struct LoadSessionRequest {
    /// List of MCP servers to connect to for this session.
    std::vector<McpServer> mcp_servers{};
    /// The working directory for this session. Must be an absolute path.
    std::string cwd{};
    /// Additional workspace roots to activate for this session. Each path MUST be absolute.
    std::optional<std::vector<std::string>> additional_directories;
    /// The ID of the session to load.
    SessionId session_id{};
    /// System-level instructions for the loaded session.
    std::optional<SystemPrompt> system_prompt;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const LoadSessionRequest&, const LoadSessionRequest&) = default;
};

/// A mode the agent can operate in.
struct SessionMode {
    /// Stable identifier used to refer to this protocol object in later messages.
    SessionModeId id{};
    /// Human-readable name shown for this protocol object.
    std::string name{};
    /// Optional human-readable details shown with this protocol object.
    std::optional<std::string> description;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionMode&, const SessionMode&) = default;
};

/// The set of modes and the one currently active.
struct SessionModeState {
    /// The current mode the Agent is in.
    SessionModeId current_mode_id{};
    /// The set of modes that the Agent can operate in
    std::vector<SessionMode> available_modes{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionModeState&, const SessionModeState&) = default;
};

/// Response from loading an existing session.
struct LoadSessionResponse {
    /// Initial mode state if supported by the Agent
    std::optional<SessionModeState> modes;
    /// Initial session configuration options if supported by the Agent.
    std::optional<std::vector<SessionConfigOption>> config_options;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const LoadSessionResponse&, const LoadSessionResponse&) = default;
};

/// Request parameters for the logout method.
struct LogoutRequest {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const LogoutRequest&, const LogoutRequest&) = default;
};

/// Response to the `logout` method.
struct LogoutResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const LogoutResponse&, const LogoutResponse&) = default;
};

/// Request parameters for creating a new session.
struct NewSessionRequest {
    /// The working directory for this session. Must be an absolute path.
    std::string cwd{};
    /// Additional workspace roots for this session. Each path MUST be absolute.
    std::optional<std::vector<std::string>> additional_directories;
    /// List of MCP (Model Context Protocol) servers the agent should connect to.
    std::vector<McpServer> mcp_servers{};
    /// System-level instructions for the new session.
    std::optional<SystemPrompt> system_prompt;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const NewSessionRequest&, const NewSessionRequest&) = default;
};

/// Response from creating a new session.
struct NewSessionResponse {
    /// Unique identifier for the created session.
    SessionId session_id{};
    /// Initial mode state if supported by the Agent
    std::optional<SessionModeState> modes;
    /// Initial session configuration options if supported by the Agent.
    std::optional<std::vector<SessionConfigOption>> config_options;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const NewSessionResponse&, const NewSessionResponse&) = default;
};

/// Fire-and-forget information for the user.
struct Notice {
    /// Presentation severity hint.
    NoticeSeverity severity{};
    /// Required non-empty plain-text title that can stand alone.
    std::string title{};
    /// Optional plain-text detail or guidance.
    std::optional<std::string> description;
    /// Metadata scoped to this notice.
    std::optional<core::RawJson> meta;

    friend bool operator==(const Notice&, const Notice&) = default;
};

/// An option presented to the user when requesting permission.
struct PermissionOption {
    /// Unique identifier for this permission option.
    PermissionOptionId option_id{};
    /// Human-readable label to display to the user.
    std::string name{};
    /// Hint about the nature of this permission option.
    PermissionOptionKind kind{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PermissionOption&, const PermissionOption&) = default;
};

/// A single entry in the execution plan.
struct PlanEntry {
    /// Human-readable description of what this task aims to accomplish.
    std::string content{};
    /// The relative importance of this task.
    /// Used to indicate which tasks are most critical to the overall goal.
    PlanEntryPriority priority{};
    /// Current execution status of this task.
    PlanEntryStatus status{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PlanEntry&, const PlanEntry&) = default;
};

/// A checklist sent with the `plan` session update.
struct Plan {
    /// The list of tasks to be accomplished.
    std::vector<PlanEntry> entries{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const Plan&, const Plan&) = default;
};

/// A plan represented as structured entries.
struct PlanItems {
    /// The plan ID to update.
    PlanId plan_id{};
    /// The list of tasks to be accomplished.
    std::vector<PlanEntry> entries{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PlanItems&, const PlanItems&) = default;
};

/// A plan represented as Markdown.
struct PlanMarkdown {
    /// The plan ID to update.
    PlanId plan_id{};
    /// The complete plan as Markdown, not just the text that changed.
    std::string content{};
    /// The absolute path of the file that holds this plan.
    std::optional<std::string> path;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PlanMarkdown&, const PlanMarkdown&) = default;
};

/// Removal notice for a plan identified by ID.
struct PlanRemoved {
    /// The plan ID to remove. Clients MUST ignore a removal for an unknown ID.
    PlanId plan_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PlanRemoved&, const PlanRemoved&) = default;
};

/// Updated content for a plan.
using PlanUpdateContent = std::variant<PlanItems, PlanMarkdown>;

/// A content update for a plan identified by ID.
struct PlanUpdate {
    /// Replaces the whole plan with this `planId`, even if its `type` changes.
    PlanUpdateContent plan{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PlanUpdate&, const PlanUpdate&) = default;
};

/// Request parameters for sending a user prompt to the agent.
struct PromptRequest {
    /// The ID of the session to send this user message to
    SessionId session_id{};
    /// The blocks of content that compose the user's message.
    std::vector<ContentBlock> prompt{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PromptRequest&, const PromptRequest&) = default;
};

/// Response from processing a user prompt.
struct PromptResponse {
    /// Indicates why the agent stopped processing the turn.
    StopReason stop_reason{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const PromptResponse&, const PromptResponse&) = default;
};

/// Request to read content from a text file.
struct ReadTextFileRequest {
    /// The session ID for this request.
    SessionId session_id{};
    /// Absolute path to the file to read.
    std::string path{};
    /// Line number to start reading from (1-based).
    std::optional<std::uint32_t> line;
    /// Maximum number of lines to read.
    std::optional<std::uint32_t> limit;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ReadTextFileRequest&, const ReadTextFileRequest&) = default;
};

/// Response containing the contents of a text file.
struct ReadTextFileResponse {
    /// Content payload returned by this response.
    std::string content{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ReadTextFileResponse&, const ReadTextFileResponse&) = default;
};

/// Request to release a terminal and free its resources.
struct ReleaseTerminalRequest {
    /// The session ID for this request.
    SessionId session_id{};
    /// The ID of the terminal to release.
    TerminalId terminal_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ReleaseTerminalRequest&, const ReleaseTerminalRequest&) = default;
};

/// Response to terminal/release method
struct ReleaseTerminalResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ReleaseTerminalResponse&, const ReleaseTerminalResponse&) = default;
};

/// Alternativa `cancelled` de `RequestPermissionOutcome`.
struct RequestPermissionOutcomeCancelled {

    friend bool operator==(const RequestPermissionOutcomeCancelled&, const RequestPermissionOutcomeCancelled&) = default;
};

/// The user selected one of the provided options.
struct SelectedPermissionOutcome {
    /// The ID of the option the user selected.
    PermissionOptionId option_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SelectedPermissionOutcome&, const SelectedPermissionOutcome&) = default;
};

/// The outcome of a permission request.
using RequestPermissionOutcome = std::variant<RequestPermissionOutcomeCancelled, SelectedPermissionOutcome>;

/// A display-only reference to another session that this tool call operates on,
/// such as a subagent it created, delegated to, or is waiting on.
struct SessionReference {
    /// The referenced session.
    SessionId session_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionReference&, const SessionReference&) = default;
};

/// Embed a terminal created with `terminal/create` by its id.
struct Terminal {
    /// Identifier of the terminal instance to embed in the content stream.
    TerminalId terminal_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const Terminal&, const Terminal&) = default;
};

/// Alternativa desconhecida de `ToolCallContent`: o valor do discriminador e o objeto original.
struct ToolCallContentUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const ToolCallContentUnknown&, const ToolCallContentUnknown&) = default;
};

/// Content produced by a tool call.
using ToolCallContent = std::variant<Content, Diff, Terminal, SessionReference, ToolCallContentUnknown>;

/// A file location being accessed or modified by a tool.
struct ToolCallLocation {
    /// The absolute file path being accessed or modified.
    std::string path{};
    /// Optional 1-based line number within the file.
    std::optional<std::uint32_t> line;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ToolCallLocation&, const ToolCallLocation&) = default;
};

/// An update to an existing tool call.
struct ToolCallUpdate {
    /// The ID of the tool call being updated.
    ToolCallId tool_call_id{};
    /// Update the tool kind.
    std::optional<ToolKind> kind;
    /// Update the execution status.
    std::optional<ToolCallStatus> status;
    /// Update the human-readable title.
    std::optional<std::string> title;
    /// Update the programmatic name of the tool being invoked.
    std::optional<std::string> name;
    /// Replace the content collection.
    std::optional<std::vector<ToolCallContent>> content;
    /// Replace the locations collection.
    std::optional<std::vector<ToolCallLocation>> locations;
    /// Update the raw input.
    std::optional<core::RawJson> raw_input;
    /// Update the raw output.
    std::optional<core::RawJson> raw_output;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ToolCallUpdate&, const ToolCallUpdate&) = default;
};

/// Request for user permission to execute a tool call.
struct RequestPermissionRequest {
    /// The session ID for this request.
    SessionId session_id{};
    /// Details about the tool call requiring permission.
    ToolCallUpdate tool_call{};
    /// Available permission options for the user to choose from.
    std::vector<PermissionOption> options{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const RequestPermissionRequest&, const RequestPermissionRequest&) = default;
};

/// Response to a permission request.
struct RequestPermissionResponse {
    /// The user's decision on the permission request.
    RequestPermissionOutcome outcome{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const RequestPermissionResponse&, const RequestPermissionResponse&) = default;
};

/// Foreground work is blocked on user action.
struct RequiresActionStateUpdate {
    /// The _meta property is reserved by ACP for additional metadata.
    /// Implementations MUST NOT make assumptions about values at these keys.
    /// Optional. Omitted and `null` mean no metadata for this state snapshot.
    std::optional<core::RawJson> meta;

    friend bool operator==(const RequiresActionStateUpdate&, const RequiresActionStateUpdate&) = default;
};

/// Request parameters for resuming an existing session.
struct ResumeSessionRequest {
    /// The ID of the session to resume.
    SessionId session_id{};
    /// The working directory for this session. Must be an absolute path.
    std::string cwd{};
    /// Additional workspace roots to activate for this session. Each path MUST be absolute.
    std::optional<std::vector<std::string>> additional_directories;
    /// List of MCP servers to connect to for this session.
    std::optional<std::vector<McpServer>> mcp_servers;
    /// System-level instructions for the resumed session.
    std::optional<SystemPrompt> system_prompt;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ResumeSessionRequest&, const ResumeSessionRequest&) = default;
};

/// Response from resuming an existing session.
struct ResumeSessionResponse {
    /// Initial mode state if supported by the Agent
    std::optional<SessionModeState> modes;
    /// Initial session configuration options if supported by the Agent.
    std::optional<std::vector<SessionConfigOption>> config_options;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ResumeSessionResponse&, const ResumeSessionResponse&) = default;
};

/// Foreground work is in progress.
struct RunningStateUpdate {
    /// The _meta property is reserved by ACP for additional metadata.
    /// Implementations MUST NOT make assumptions about values at these keys.
    /// Optional. Omitted and `null` mean no metadata for this state snapshot.
    std::optional<core::RawJson> meta;

    friend bool operator==(const RunningStateUpdate&, const RunningStateUpdate&) = default;
};

/// Capability to cancel work in a subagent session without ending that session.
struct SessionCancelCapabilities {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionCancelCapabilities&, const SessionCancelCapabilities&) = default;
};

/// Update to session metadata. All fields are optional to support partial updates.
struct SessionInfoUpdate {
    /// Human-readable title for the session. Set to null to clear.
    std::optional<std::string> title;
    /// ISO 8601 timestamp of last activity. Set to null to clear.
    std::optional<std::string> updated_at;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionInfoUpdate&, const SessionInfoUpdate&) = default;
};

/// An upsert for an inter-session message.
struct SessionMessage {
    /// Identifier of this message within the enclosing session's transcript.
    MessageId message_id{};
    /// The sending session.
    std::optional<SessionId> sender_session_id;
    /// The receiving session.
    std::optional<SessionId> recipient_session_id;
    /// On an incoming view, the `messageId` of the same message's outgoing view in the
    /// sender's transcript.
    std::optional<MessageId> sender_message_id;
    /// On an outgoing view, the `messageId` of the same message's incoming view in the
    /// recipient's transcript.
    std::optional<MessageId> recipient_message_id;
    /// Omitted leaves content unchanged. `null` or `[]` clears it.
    /// A non-empty array replaces all content.
    std::optional<std::vector<ContentBlock>> content;
    /// Omitted leaves metadata unchanged. `null` removes it.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionMessage&, const SessionMessage&) = default;
};

/// A streamed content block of an inter-session message.
struct SessionMessageChunk {
    /// Identifier of this message within the enclosing session's transcript.
    MessageId message_id{};
    /// A single content block appended to the message.
    ContentBlock content{};
    /// Optional and nullable chunk-scoped metadata. Omitted or `null` means none.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionMessageChunk&, const SessionMessageChunk&) = default;
};

/// Alternativa desconhecida de `SessionUpdate`: o valor do discriminador e o objeto original.
struct SessionUpdateUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const SessionUpdateUnknown&, const SessionUpdateUnknown&) = default;
};

/// Alternativa desconhecida de `StateUpdate`: o valor do discriminador e o objeto original.
struct StateUpdateUnknown {
    /// Valor do discriminador.
    std::string tag;
    /// Objeto recebido, inteiro.
    core::RawJson raw;

    friend bool operator==(const StateUpdateUnknown&, const StateUpdateUnknown&) = default;
};

/// The Agent cannot currently determine foreground activity.
struct UnknownStateUpdate {
    /// The _meta property is reserved by ACP for additional metadata.
    /// Implementations MUST NOT make assumptions about values at these keys.
    /// Optional. Omitted and `null` mean no metadata for this state snapshot.
    std::optional<core::RawJson> meta;

    friend bool operator==(const UnknownStateUpdate&, const UnknownStateUpdate&) = default;
};

/// Current foreground-work state of a reusable child session.
using StateUpdate = std::variant<RunningStateUpdate, IdleStateUpdate, RequiresActionStateUpdate, UnknownStateUpdate, StateUpdateUnknown>;

/// Client-initiated session mutations permitted for a specific subagent session.
struct SubagentSessionCapabilities {
    /// Permits the client to cancel this child's current work without ending
    /// the session. Omitted or `null` means unsupported. An object (including
    /// `{}`) means supported.
    std::optional<SessionCancelCapabilities> cancel;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SubagentSessionCapabilities&, const SubagentSessionCapabilities&) = default;
};

/// Notification that the enclosing parent session created and owns a child session.
struct SubagentUpdate {
    /// The opaque session ID identifying the child in all ACP messages.
    SessionId session_id{};
    /// The parent's human-readable display title for this child. It need not be unique.
    std::optional<std::string> title;
    /// The parent's human-readable description of the child's role or purpose.
    std::optional<std::string> description;
    /// Client-initiated session mutations permitted for this subagent session.
    std::optional<SubagentSessionCapabilities> capabilities;
    /// Current state snapshot for the child session.
    std::optional<StateUpdate> state;
    /// The child's working directory. Must be an absolute path.
    std::optional<std::string> cwd;
    /// Additional workspace roots for the child. Each path MUST be absolute.
    std::optional<std::vector<std::string>> additional_directories;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SubagentUpdate&, const SubagentUpdate&) = default;
};

/// Represents a tool call that the language model has requested.
struct ToolCall {
    /// Unique identifier for this tool call within the session.
    ToolCallId tool_call_id{};
    /// Human-readable title describing what the tool is doing.
    std::string title{};
    /// Programmatic name of the tool being invoked.
    std::optional<std::string> name;
    /// The category of tool being invoked.
    /// Helps clients choose appropriate icons and UI treatment.
    std::optional<ToolKind> kind;
    /// Current execution status of the tool call.
    std::optional<ToolCallStatus> status;
    /// Content produced by the tool call.
    std::optional<std::vector<ToolCallContent>> content;
    /// File locations affected by this tool call.
    /// Enables "follow-along" features in clients.
    std::optional<std::vector<ToolCallLocation>> locations;
    /// Raw input parameters sent to the tool.
    std::optional<core::RawJson> raw_input;
    /// Raw output returned by the tool.
    std::optional<core::RawJson> raw_output;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const ToolCall&, const ToolCall&) = default;
};

/// Context window and cost update for a session.
struct UsageUpdate {
    /// Tokens currently in context.
    std::uint64_t used{};
    /// Total context window size in tokens.
    std::uint64_t size{};
    /// Cumulative session cost (optional).
    std::optional<Cost> cost;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const UsageUpdate&, const UsageUpdate&) = default;
};

/// Alternativa `user_message_chunk` de `SessionUpdate`.
struct UserMessageChunk : ContentChunk {

    friend bool operator==(const UserMessageChunk&, const UserMessageChunk&) = default;
};

/// Different types of updates that can be sent during session processing.
using SessionUpdate = std::variant<UserMessageChunk, AgentMessageChunk, AgentThoughtChunk, ToolCall, ToolCallUpdate, Plan, PlanUpdate, PlanRemoved, AvailableCommandsUpdate, CurrentModeUpdate, ConfigOptionUpdate, SessionInfoUpdate, UsageUpdate, Notice, CompactionUpdate, CompactionSummaryChunk, SubagentUpdate, SessionMessage, SessionMessageChunk, SessionUpdateUnknown>;

/// Notification containing a session update from the agent.
struct SessionNotification {
    /// The ID of the session this update pertains to.
    SessionId session_id{};
    /// The actual update content.
    SessionUpdate update{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SessionNotification&, const SessionNotification&) = default;
};

/// Alternativa `boolean` de `SetSessionConfigOptionRequest`.
struct SetSessionConfigOptionRequestBoolean {
    /// The boolean value.
    bool value{};

    friend bool operator==(const SetSessionConfigOptionRequestBoolean&, const SetSessionConfigOptionRequestBoolean&) = default;
};

/// Alternativa `value_id` de `SetSessionConfigOptionRequest`.
struct SetSessionConfigOptionRequestValueId {
    /// The value ID.
    SessionConfigValueId value{};

    friend bool operator==(const SetSessionConfigOptionRequestValueId&, const SetSessionConfigOptionRequestValueId&) = default;
};

/// União embutida em `SetSessionConfigOptionRequest`.
using SetSessionConfigOptionRequestValue = std::variant<SetSessionConfigOptionRequestBoolean, SetSessionConfigOptionRequestValueId>;

/// Request parameters for setting a session configuration option.
struct SetSessionConfigOptionRequest {
    /// The ID of the session to set the configuration option for.
    SessionId session_id{};
    /// The ID of the configuration option to set.
    SessionConfigId config_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;
    /// União embutida: seus campos ficam no mesmo objeto JSON.
    SetSessionConfigOptionRequestValue value{};

    friend bool operator==(const SetSessionConfigOptionRequest&, const SetSessionConfigOptionRequest&) = default;
};

/// Response to `session/set_config_option` method.
struct SetSessionConfigOptionResponse {
    /// The full set of configuration options and their current values.
    std::vector<SessionConfigOption> config_options{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SetSessionConfigOptionResponse&, const SetSessionConfigOptionResponse&) = default;
};

/// Request parameters for setting a session mode.
struct SetSessionModeRequest {
    /// The ID of the session to set the mode for.
    SessionId session_id{};
    /// The ID of the mode to set.
    SessionModeId mode_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SetSessionModeRequest&, const SetSessionModeRequest&) = default;
};

/// Response to `session/set_mode` method.
struct SetSessionModeResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const SetSessionModeResponse&, const SetSessionModeResponse&) = default;
};

/// Exit status of a terminal command.
struct TerminalExitStatus {
    /// The process exit code (may be null if terminated by signal).
    std::optional<std::uint32_t> exit_code;
    /// The signal that terminated the process (may be null if exited normally).
    std::optional<std::string> signal;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const TerminalExitStatus&, const TerminalExitStatus&) = default;
};

/// Request to get the current output and status of a terminal.
struct TerminalOutputRequest {
    /// The session ID for this request.
    SessionId session_id{};
    /// The ID of the terminal to get output from.
    TerminalId terminal_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const TerminalOutputRequest&, const TerminalOutputRequest&) = default;
};

/// Response containing the terminal output and exit status.
struct TerminalOutputResponse {
    /// The terminal output captured so far.
    std::string output{};
    /// Whether the output was truncated due to byte limits.
    bool truncated{};
    /// Exit status if the command has completed.
    std::optional<TerminalExitStatus> exit_status;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const TerminalOutputResponse&, const TerminalOutputResponse&) = default;
};

/// Request to wait for a terminal command to exit.
struct WaitForTerminalExitRequest {
    /// The session ID for this request.
    SessionId session_id{};
    /// The ID of the terminal to wait for.
    TerminalId terminal_id{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const WaitForTerminalExitRequest&, const WaitForTerminalExitRequest&) = default;
};

/// Response containing the exit status of a terminal command.
struct WaitForTerminalExitResponse {
    /// The process exit code (may be null if terminated by signal).
    std::optional<std::uint32_t> exit_code;
    /// The signal that terminated the process (may be null if exited normally).
    std::optional<std::string> signal;
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const WaitForTerminalExitResponse&, const WaitForTerminalExitResponse&) = default;
};

/// Request to write content to a text file.
struct WriteTextFileRequest {
    /// The session ID for this request.
    SessionId session_id{};
    /// Absolute path to the file to write.
    std::string path{};
    /// The text content to write to the file.
    std::string content{};
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const WriteTextFileRequest&, const WriteTextFileRequest&) = default;
};

/// Response to `fs/write_text_file`
struct WriteTextFileResponse {
    /// The _meta property is reserved by ACP to allow clients and agents to attach additional
    /// metadata to their interactions. Implementations MUST NOT make assumptions about values at
    /// these keys.
    std::optional<core::RawJson> meta;

    friend bool operator==(const WriteTextFileResponse&, const WriteTextFileResponse&) = default;
};

} // namespace acp::schema
