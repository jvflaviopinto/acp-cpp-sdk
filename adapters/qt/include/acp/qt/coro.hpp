#pragma once

// co_await sobre a API de callbacks (REQ-QT-8, ADR-0017). Instalado com ACP_QT_WITH_QCORO.
//
// O awaitable funciona em qualquer tipo de corrotina C++20, inclusive QCoro::Task: a corrotina
// suspende, a operação roda, e ela retoma quando o callback chega pelo executor da conexão, na
// thread do objeto Qt.
//
//     auto session = co_await acp::qt::await_result<acp::client::Session>(
//         [&](auto done) { connection.new_session(request, std::move(done)); });

#include "acp/core/callback.hpp"
#include "acp/core/result.hpp"

#include <coroutine>
#include <optional>
#include <utility>

namespace acp::qt {

/// Suspende até `start` entregar o valor ao callback que recebe.
template <class T>
class CallbackAwaitable {
public:
    using Done = core::Callback<void(T)>;
    using Start = core::Callback<void(Done)>;

    explicit CallbackAwaitable(Start start) noexcept : start_(std::move(start)) {}

    [[nodiscard]] bool await_ready() const noexcept { return false; }

    void await_suspend(std::coroutine_handle<> handle) {
        start_([this, handle](T value) mutable {
            result_.emplace(std::move(value));
            handle.resume();
        });
    }

    T await_resume() { return std::move(*result_); }

private:
    Start start_;
    std::optional<T> result_;
};

/// Awaitable de uma operação que conclui com `core::Result<T>`.
template <class T>
[[nodiscard]] CallbackAwaitable<core::Result<T>>
await_result(typename CallbackAwaitable<core::Result<T>>::Start start) {
    return CallbackAwaitable<core::Result<T>>{std::move(start)};
}

} // namespace acp::qt
