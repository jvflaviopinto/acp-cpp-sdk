// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#pragma once

#include "acp/core/extensible_enum.hpp"

#include <optional>
#include <string_view>

namespace acp::schema {

/// Lifecycle state of a context compaction.
enum class CompactionStatusKnown { in_progress, completed, failed, cancelled };

/// `CompactionStatus` com alternativa aberta: valores desconhecidos são preservados.
using CompactionStatus = core::ExtensibleEnum<CompactionStatusKnown>;

/// Type discriminator for elicitation schemas.
enum class ElicitationSchemaType { object };

/// Severity hint for a session notice.
enum class NoticeSeverityKnown { info, warning, error };

/// `NoticeSeverity` com alternativa aberta: valores desconhecidos são preservados.
using NoticeSeverity = core::ExtensibleEnum<NoticeSeverityKnown>;

/// The type of permission option being presented to the user.
enum class PermissionOptionKind { allow_once, allow_always, reject_once, reject_always };

/// Priority levels for plan entries.
enum class PlanEntryPriority { high, medium, low };

/// Status of a plan entry in the execution flow.
enum class PlanEntryStatus { pending, in_progress, completed };

/// The sender or recipient of messages and data in a conversation.
enum class Role { assistant, user };

/// Semantic category for a session configuration option.
enum class SessionConfigOptionCategoryKnown { mode, model, model_config, speed, thought_level };

/// `SessionConfigOptionCategory` com alternativa aberta: valores desconhecidos são preservados.
using SessionConfigOptionCategory = core::ExtensibleEnum<SessionConfigOptionCategoryKnown>;

/// Reasons why an agent stops processing a prompt turn.
enum class StopReason { end_turn, max_tokens, max_turn_requests, refusal, cancelled };

/// String format types for string properties in elicitation schemas.
enum class StringFormat { email, uri, date, date_time };

/// How the Agent combines a client-provided system prompt with its own instructions.
enum class SystemPromptModeKnown { append, override };

/// `SystemPromptMode` com alternativa aberta: valores desconhecidos são preservados.
using SystemPromptMode = core::ExtensibleEnum<SystemPromptModeKnown>;

/// Execution status of a tool call.
enum class ToolCallStatus { pending, in_progress, completed, failed };

/// Categories of tools that can be invoked.
enum class ToolKind { read, edit, delete_, move, search, execute, think, fetch, switch_mode, other };

} // namespace acp::schema

template <>
struct acp::core::EnumTraits<acp::schema::CompactionStatusKnown> {
    static std::optional<acp::schema::CompactionStatusKnown> from_wire(std::string_view text) noexcept {
        if (text == "in_progress") {
            return acp::schema::CompactionStatusKnown::in_progress;
        }
        if (text == "completed") {
            return acp::schema::CompactionStatusKnown::completed;
        }
        if (text == "failed") {
            return acp::schema::CompactionStatusKnown::failed;
        }
        if (text == "cancelled") {
            return acp::schema::CompactionStatusKnown::cancelled;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::CompactionStatusKnown value) noexcept {
        switch (value) {
        case acp::schema::CompactionStatusKnown::in_progress:
            return "in_progress";
        case acp::schema::CompactionStatusKnown::completed:
            return "completed";
        case acp::schema::CompactionStatusKnown::failed:
            return "failed";
        case acp::schema::CompactionStatusKnown::cancelled:
            return "cancelled";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::ElicitationSchemaType> {
    static std::optional<acp::schema::ElicitationSchemaType> from_wire(std::string_view text) noexcept {
        if (text == "object") {
            return acp::schema::ElicitationSchemaType::object;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::ElicitationSchemaType value) noexcept {
        switch (value) {
        case acp::schema::ElicitationSchemaType::object:
            return "object";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::NoticeSeverityKnown> {
    static std::optional<acp::schema::NoticeSeverityKnown> from_wire(std::string_view text) noexcept {
        if (text == "info") {
            return acp::schema::NoticeSeverityKnown::info;
        }
        if (text == "warning") {
            return acp::schema::NoticeSeverityKnown::warning;
        }
        if (text == "error") {
            return acp::schema::NoticeSeverityKnown::error;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::NoticeSeverityKnown value) noexcept {
        switch (value) {
        case acp::schema::NoticeSeverityKnown::info:
            return "info";
        case acp::schema::NoticeSeverityKnown::warning:
            return "warning";
        case acp::schema::NoticeSeverityKnown::error:
            return "error";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::PermissionOptionKind> {
    static std::optional<acp::schema::PermissionOptionKind> from_wire(std::string_view text) noexcept {
        if (text == "allow_once") {
            return acp::schema::PermissionOptionKind::allow_once;
        }
        if (text == "allow_always") {
            return acp::schema::PermissionOptionKind::allow_always;
        }
        if (text == "reject_once") {
            return acp::schema::PermissionOptionKind::reject_once;
        }
        if (text == "reject_always") {
            return acp::schema::PermissionOptionKind::reject_always;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::PermissionOptionKind value) noexcept {
        switch (value) {
        case acp::schema::PermissionOptionKind::allow_once:
            return "allow_once";
        case acp::schema::PermissionOptionKind::allow_always:
            return "allow_always";
        case acp::schema::PermissionOptionKind::reject_once:
            return "reject_once";
        case acp::schema::PermissionOptionKind::reject_always:
            return "reject_always";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::PlanEntryPriority> {
    static std::optional<acp::schema::PlanEntryPriority> from_wire(std::string_view text) noexcept {
        if (text == "high") {
            return acp::schema::PlanEntryPriority::high;
        }
        if (text == "medium") {
            return acp::schema::PlanEntryPriority::medium;
        }
        if (text == "low") {
            return acp::schema::PlanEntryPriority::low;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::PlanEntryPriority value) noexcept {
        switch (value) {
        case acp::schema::PlanEntryPriority::high:
            return "high";
        case acp::schema::PlanEntryPriority::medium:
            return "medium";
        case acp::schema::PlanEntryPriority::low:
            return "low";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::PlanEntryStatus> {
    static std::optional<acp::schema::PlanEntryStatus> from_wire(std::string_view text) noexcept {
        if (text == "pending") {
            return acp::schema::PlanEntryStatus::pending;
        }
        if (text == "in_progress") {
            return acp::schema::PlanEntryStatus::in_progress;
        }
        if (text == "completed") {
            return acp::schema::PlanEntryStatus::completed;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::PlanEntryStatus value) noexcept {
        switch (value) {
        case acp::schema::PlanEntryStatus::pending:
            return "pending";
        case acp::schema::PlanEntryStatus::in_progress:
            return "in_progress";
        case acp::schema::PlanEntryStatus::completed:
            return "completed";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::Role> {
    static std::optional<acp::schema::Role> from_wire(std::string_view text) noexcept {
        if (text == "assistant") {
            return acp::schema::Role::assistant;
        }
        if (text == "user") {
            return acp::schema::Role::user;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::Role value) noexcept {
        switch (value) {
        case acp::schema::Role::assistant:
            return "assistant";
        case acp::schema::Role::user:
            return "user";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::SessionConfigOptionCategoryKnown> {
    static std::optional<acp::schema::SessionConfigOptionCategoryKnown> from_wire(std::string_view text) noexcept {
        if (text == "mode") {
            return acp::schema::SessionConfigOptionCategoryKnown::mode;
        }
        if (text == "model") {
            return acp::schema::SessionConfigOptionCategoryKnown::model;
        }
        if (text == "model_config") {
            return acp::schema::SessionConfigOptionCategoryKnown::model_config;
        }
        if (text == "speed") {
            return acp::schema::SessionConfigOptionCategoryKnown::speed;
        }
        if (text == "thought_level") {
            return acp::schema::SessionConfigOptionCategoryKnown::thought_level;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::SessionConfigOptionCategoryKnown value) noexcept {
        switch (value) {
        case acp::schema::SessionConfigOptionCategoryKnown::mode:
            return "mode";
        case acp::schema::SessionConfigOptionCategoryKnown::model:
            return "model";
        case acp::schema::SessionConfigOptionCategoryKnown::model_config:
            return "model_config";
        case acp::schema::SessionConfigOptionCategoryKnown::speed:
            return "speed";
        case acp::schema::SessionConfigOptionCategoryKnown::thought_level:
            return "thought_level";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::StopReason> {
    static std::optional<acp::schema::StopReason> from_wire(std::string_view text) noexcept {
        if (text == "end_turn") {
            return acp::schema::StopReason::end_turn;
        }
        if (text == "max_tokens") {
            return acp::schema::StopReason::max_tokens;
        }
        if (text == "max_turn_requests") {
            return acp::schema::StopReason::max_turn_requests;
        }
        if (text == "refusal") {
            return acp::schema::StopReason::refusal;
        }
        if (text == "cancelled") {
            return acp::schema::StopReason::cancelled;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::StopReason value) noexcept {
        switch (value) {
        case acp::schema::StopReason::end_turn:
            return "end_turn";
        case acp::schema::StopReason::max_tokens:
            return "max_tokens";
        case acp::schema::StopReason::max_turn_requests:
            return "max_turn_requests";
        case acp::schema::StopReason::refusal:
            return "refusal";
        case acp::schema::StopReason::cancelled:
            return "cancelled";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::StringFormat> {
    static std::optional<acp::schema::StringFormat> from_wire(std::string_view text) noexcept {
        if (text == "email") {
            return acp::schema::StringFormat::email;
        }
        if (text == "uri") {
            return acp::schema::StringFormat::uri;
        }
        if (text == "date") {
            return acp::schema::StringFormat::date;
        }
        if (text == "date-time") {
            return acp::schema::StringFormat::date_time;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::StringFormat value) noexcept {
        switch (value) {
        case acp::schema::StringFormat::email:
            return "email";
        case acp::schema::StringFormat::uri:
            return "uri";
        case acp::schema::StringFormat::date:
            return "date";
        case acp::schema::StringFormat::date_time:
            return "date-time";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::SystemPromptModeKnown> {
    static std::optional<acp::schema::SystemPromptModeKnown> from_wire(std::string_view text) noexcept {
        if (text == "append") {
            return acp::schema::SystemPromptModeKnown::append;
        }
        if (text == "override") {
            return acp::schema::SystemPromptModeKnown::override;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::SystemPromptModeKnown value) noexcept {
        switch (value) {
        case acp::schema::SystemPromptModeKnown::append:
            return "append";
        case acp::schema::SystemPromptModeKnown::override:
            return "override";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::ToolCallStatus> {
    static std::optional<acp::schema::ToolCallStatus> from_wire(std::string_view text) noexcept {
        if (text == "pending") {
            return acp::schema::ToolCallStatus::pending;
        }
        if (text == "in_progress") {
            return acp::schema::ToolCallStatus::in_progress;
        }
        if (text == "completed") {
            return acp::schema::ToolCallStatus::completed;
        }
        if (text == "failed") {
            return acp::schema::ToolCallStatus::failed;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::ToolCallStatus value) noexcept {
        switch (value) {
        case acp::schema::ToolCallStatus::pending:
            return "pending";
        case acp::schema::ToolCallStatus::in_progress:
            return "in_progress";
        case acp::schema::ToolCallStatus::completed:
            return "completed";
        case acp::schema::ToolCallStatus::failed:
            return "failed";
        }
        return {};
    }
};

template <>
struct acp::core::EnumTraits<acp::schema::ToolKind> {
    static std::optional<acp::schema::ToolKind> from_wire(std::string_view text) noexcept {
        if (text == "read") {
            return acp::schema::ToolKind::read;
        }
        if (text == "edit") {
            return acp::schema::ToolKind::edit;
        }
        if (text == "delete") {
            return acp::schema::ToolKind::delete_;
        }
        if (text == "move") {
            return acp::schema::ToolKind::move;
        }
        if (text == "search") {
            return acp::schema::ToolKind::search;
        }
        if (text == "execute") {
            return acp::schema::ToolKind::execute;
        }
        if (text == "think") {
            return acp::schema::ToolKind::think;
        }
        if (text == "fetch") {
            return acp::schema::ToolKind::fetch;
        }
        if (text == "switch_mode") {
            return acp::schema::ToolKind::switch_mode;
        }
        if (text == "other") {
            return acp::schema::ToolKind::other;
        }
        return std::nullopt;
    }
    static std::string_view to_wire(acp::schema::ToolKind value) noexcept {
        switch (value) {
        case acp::schema::ToolKind::read:
            return "read";
        case acp::schema::ToolKind::edit:
            return "edit";
        case acp::schema::ToolKind::delete_:
            return "delete";
        case acp::schema::ToolKind::move:
            return "move";
        case acp::schema::ToolKind::search:
            return "search";
        case acp::schema::ToolKind::execute:
            return "execute";
        case acp::schema::ToolKind::think:
            return "think";
        case acp::schema::ToolKind::fetch:
            return "fetch";
        case acp::schema::ToolKind::switch_mode:
            return "switch_mode";
        case acp::schema::ToolKind::other:
            return "other";
        }
        return {};
    }
};
