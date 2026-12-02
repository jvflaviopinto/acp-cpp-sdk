#pragma once

// Estado compartilhado do Peer (padrão P4): a fachada segura o shared_ptr; tarefas e handles
// guardam weak_ptr; o despacho segura uma referência local enquanto roda código do usuário.

#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"
#include "acp/rpc/call_handle.hpp"
#include "acp/rpc/peer.hpp"
#include "acp/rpc/request_id.hpp"
#include "acp/rpc/responder.hpp"
#include "acp/transport/line_framer.hpp"
#include "acp/transport/transport.hpp"

#include "rpc/envelope.hpp"
#include "rpc/serial_checker.hpp"

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>

namespace acp::rpc::detail {

class PeerState final : public transport::TransportEvents,
                        public std::enable_shared_from_this<PeerState> {
public:
    using RawRequestFallback =
        core::Callback<void(std::string, core::RawJson, Responder<core::RawJson>)>;
    using RawNotificationFallback = core::Callback<void(std::string, core::RawJson)>;

    PeerState(std::unique_ptr<transport::Transport> transport, PeerOptions options);
    PeerState(const PeerState&) = delete;
    PeerState(PeerState&&) = delete;
    PeerState& operator=(const PeerState&) = delete;
    PeerState& operator=(PeerState&&) = delete;
    // Virtual só para satisfazer a análise; PeerState é final e nunca é apagado pela base.
    virtual ~PeerState();

    // TransportEvents
    void on_bytes(std::span<const std::byte> chunk) override;
    void on_eof() override;
    void on_error(core::Error error) override;

    void start();
    CallHandle call(std::string_view method, EncodeFn encode, ResultFn done);
    core::Result<void> notify(std::string_view method, EncodeFn encode);
    void set_request_handler(std::string_view method, RequestFn handler);
    void set_notification_handler(std::string_view method, NotificationFn handler);
    void set_request_fallback(RawRequestFallback handler);
    void set_notification_fallback(RawNotificationFallback handler);
    void set_on_closed(core::Callback<void(core::Error)> handler);
    void close(core::Error reason) noexcept;
    [[nodiscard]] bool is_open() const noexcept { return started_ && !closed_; }
    [[nodiscard]] bool closed() const noexcept { return closed_; }

    // CallHandle
    void cancel_call(std::int64_t id);
    void abandon_call(std::int64_t id);
    [[nodiscard]] bool call_pending(std::int64_t id) const noexcept;

    // ResponderCore
    [[nodiscard]] bool responder_active(const RequestId& id, std::uint64_t generation) const;
    void respond_result(const RequestId& id, std::uint64_t generation, EncodeFn encode);
    void respond_error(const RequestId& id, std::uint64_t generation, RpcError error);
    /// Tira a requisição da tabela sem escrever (`Responder::dismiss`).
    void dismiss_request(const RequestId& id, std::uint64_t generation);
    [[nodiscard]] bool cancel_requested(const RequestId& id, std::uint64_t generation) const;
    void set_on_cancel(const RequestId& id, std::uint64_t generation, core::Callback<void()> fn);

    void post(core::Callback<void()> task);
    SerialChecker& serial() noexcept { return serial_; }

private:
    struct Pending {
        std::string method;
        ResultFn done;
        bool cancel_sent = false;
    };
    struct Inflight {
        std::uint64_t generation = 0;
        std::string method;
        bool cancel_requested = false;
        core::Callback<void()> on_cancel;
    };

    void dispatch(const std::string& frame);
    // `frame` é a mensagem crua: tamanho e, com `trace_content`, conteúdo do Tracer.
    void handle_request(Envelope& env, const RequestId& request_id, std::string_view frame);
    void handle_notification(Envelope& env, std::string_view frame);
    void handle_response(Envelope& env, std::string_view frame);
    void handle_invalid(Envelope& env, std::string_view frame);
    void handle_cancel_request(const Json& params);
    void handle_eof();

    void post_failure(ResultFn done, core::Error error);
    void reply_error(const RequestId* id, std::int64_t code, const std::optional<Json>& data = {});
    void send_best_effort(std::string frame, TraceKind kind, std::string_view method,
                          const std::optional<RequestId>& id);
    core::Result<void> write_frame(std::string frame, TraceKind kind, std::string_view method,
                                   const std::optional<RequestId>& id);
    void trace(TraceDirection direction, TraceKind kind, std::string_view method,
               const std::optional<RequestId>& id, std::size_t bytes, std::string_view detail,
               std::string_view content = {}) noexcept;
    void trace_warnings(const DecodeContext& context, std::string_view method,
                        const std::optional<RequestId>& id) noexcept;

    std::unique_ptr<transport::Transport> transport_;
    PeerOptions options_;
    transport::LineFramer framer_;
    SerialChecker serial_;
    bool started_ = false;
    bool closed_ = false;
    std::int64_t next_id_ = 1;
    std::uint64_t next_generation_ = 1;
    std::uint64_t sequence_ = 0;
    std::size_t stray_lines_ = 0;
    std::map<std::int64_t, Pending> pending_;
    std::unordered_map<RequestId, Inflight> inflight_;
    std::unordered_map<std::string, std::shared_ptr<RequestFn>> request_handlers_;
    std::unordered_map<std::string, std::shared_ptr<NotificationFn>> notification_handlers_;
    std::shared_ptr<RawRequestFallback> request_fallback_;
    std::shared_ptr<RawNotificationFallback> notification_fallback_;
    core::Callback<void(core::Error)> on_closed_;
};

} // namespace acp::rpc::detail
