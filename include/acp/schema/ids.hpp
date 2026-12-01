// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#pragma once

#include "acp/core/raw_json.hpp"
#include "acp/core/strong_id.hpp"

#include <cstdint>

namespace acp::schema {

/// Typed identifier used for auth method values on the wire.
using AuthMethodId = core::StrongId<struct AuthMethodIdTag>;

/// Unique identifier for a context compaction within a session.
using CompactionId = core::StrongId<struct CompactionIdTag>;

/// Unique identifier for an elicitation.
using ElicitationId = core::StrongId<struct ElicitationIdTag>;

/// Unique identifier for a message within a session.
using MessageId = core::StrongId<struct MessageIdTag>;

/// Unique identifier for a permission option.
using PermissionOptionId = core::StrongId<struct PermissionOptionIdTag>;

/// Unique identifier for a plan within a session.
using PlanId = core::StrongId<struct PlanIdTag>;

/// Unique identifier for a session configuration option value group.
using SessionConfigGroupId = core::StrongId<struct SessionConfigGroupIdTag>;

/// Unique identifier for a session configuration option.
using SessionConfigId = core::StrongId<struct SessionConfigIdTag>;

/// Unique identifier for a session configuration option value.
using SessionConfigValueId = core::StrongId<struct SessionConfigValueIdTag>;

/// A unique identifier for a conversation session between a client and agent.
using SessionId = core::StrongId<struct SessionIdTag>;

/// Unique identifier for a Session Mode.
using SessionModeId = core::StrongId<struct SessionModeIdTag>;

/// Typed identifier used for terminal values on the wire.
using TerminalId = core::StrongId<struct TerminalIdTag>;

/// Unique identifier for a tool call within a session.
using ToolCallId = core::StrongId<struct ToolCallIdTag>;

/// Predefined error codes for common JSON-RPC and ACP-specific errors.
using ErrorCode = std::int32_t;

/// Protocol version identifier.
using ProtocolVersion = std::uint16_t;

/// Allows either side to send an arbitrary notification that is not part of the ACP spec.
/// Extension notifications provide a way to send one-way messages for custom functionality
/// while maintaining protocol compatibility.
using ExtNotification = core::RawJson;

/// Allows for sending an arbitrary request that is not part of the ACP spec.
/// Extension methods provide a way to add custom functionality while maintaining
/// protocol compatibility.
using ExtRequest = core::RawJson;

/// Allows for sending an arbitrary response to an extension request that is not part of the ACP spec.
/// Extension methods provide a way to add custom functionality while maintaining
/// protocol compatibility.
using ExtResponse = core::RawJson;

} // namespace acp::schema
