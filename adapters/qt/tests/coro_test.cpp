// REQ-QT-8: co_await sobre callbacks, retomando pelo laço de eventos do Qt.

#include "acp/qt/coro.hpp"

#include "acp/qt/executor.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QCoreApplication>
#include <QObject>
#include <coroutine>
#include <exception>
#include <optional>

namespace {

// Tarefa mínima que começa já e não devolve nada; basta para exercitar o awaitable.
struct Detached {
    struct promise_type {
        Detached get_return_object() noexcept { return {}; }
        std::suspend_never initial_suspend() noexcept { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { std::terminate(); }
    };
};

Detached wait_value(acp::core::Executor& executor, std::optional<int>& out) {
    auto result = co_await acp::qt::await_result<int>(
        [&executor](acp::core::Callback<void(acp::core::Result<int>)> done) {
            executor([done = std::move(done)]() mutable { done(42); });
        });
    out = result.value();
}

} // namespace

TEST_CASE("co_await resumes through the Qt event loop", "[qt][coro]") {
    QObject context;
    auto executor = acp::qt::make_executor(&context);
    std::optional<int> value;
    wait_value(executor, value);
    CHECK_FALSE(value.has_value());
    QCoreApplication::processEvents();
    CHECK(value == 42);
}
