// GERADO - NAO EDITAR. Fonte: schema/v1 no commit 927e31867b31; gerador: tools/codegen.
#pragma once

#include "acp/rpc/method.hpp"
#include "acp/schema/codecs.hpp"
#include "acp/schema/types.hpp"

// Descritores dos métodos do ACP v1 (padrão P3). Nenhum nome de método aparece fora
// deste arquivo. `agent` agrupa os métodos que o agente trata (cliente -> agente);
// `client`, os que o cliente trata; `protocol`, os de ambos.

namespace acp::schema::methods::agent {

inline constexpr rpc::Method<AuthenticateRequest, AuthenticateResponse> authenticate{"authenticate"};
inline constexpr rpc::Method<InitializeRequest, InitializeResponse> initialize{"initialize"};
inline constexpr rpc::Method<LogoutRequest, LogoutResponse> logout{"logout"};
inline constexpr rpc::Notification<CancelNotification> session_cancel{"session/cancel"};
inline constexpr rpc::Method<CloseSessionRequest, CloseSessionResponse> session_close{"session/close"};
inline constexpr rpc::Method<DeleteSessionRequest, DeleteSessionResponse> session_delete{"session/delete"};
inline constexpr rpc::Method<ListSessionsRequest, ListSessionsResponse> session_list{"session/list"};
inline constexpr rpc::Method<LoadSessionRequest, LoadSessionResponse> session_load{"session/load"};
inline constexpr rpc::Method<NewSessionRequest, NewSessionResponse> session_new{"session/new"};
inline constexpr rpc::Method<PromptRequest, PromptResponse> session_prompt{"session/prompt"};
inline constexpr rpc::Method<ResumeSessionRequest, ResumeSessionResponse> session_resume{"session/resume"};
inline constexpr rpc::Method<SetSessionConfigOptionRequest, SetSessionConfigOptionResponse> session_set_config_option{"session/set_config_option"};
inline constexpr rpc::Method<SetSessionModeRequest, SetSessionModeResponse> session_set_mode{"session/set_mode"};

} // namespace acp::schema::methods::agent

namespace acp::schema::methods::client {

inline constexpr rpc::Notification<CompleteElicitationNotification> elicitation_complete{"elicitation/complete"};
inline constexpr rpc::Method<CreateElicitationRequest, CreateElicitationResponse> elicitation_create{"elicitation/create"};
inline constexpr rpc::Method<ReadTextFileRequest, ReadTextFileResponse> fs_read_text_file{"fs/read_text_file"};
inline constexpr rpc::Method<WriteTextFileRequest, WriteTextFileResponse> fs_write_text_file{"fs/write_text_file"};
inline constexpr rpc::Method<RequestPermissionRequest, RequestPermissionResponse> session_request_permission{"session/request_permission"};
inline constexpr rpc::Notification<SessionNotification> session_update{"session/update"};
inline constexpr rpc::Method<CreateTerminalRequest, CreateTerminalResponse> terminal_create{"terminal/create"};
inline constexpr rpc::Method<KillTerminalRequest, KillTerminalResponse> terminal_kill{"terminal/kill"};
inline constexpr rpc::Method<TerminalOutputRequest, TerminalOutputResponse> terminal_output{"terminal/output"};
inline constexpr rpc::Method<ReleaseTerminalRequest, ReleaseTerminalResponse> terminal_release{"terminal/release"};
inline constexpr rpc::Method<WaitForTerminalExitRequest, WaitForTerminalExitResponse> terminal_wait_for_exit{"terminal/wait_for_exit"};

} // namespace acp::schema::methods::client

namespace acp::schema::methods::protocol {

inline constexpr rpc::Notification<CancelRequestNotification> cancel_request{"$/cancel_request"};

} // namespace acp::schema::methods::protocol
