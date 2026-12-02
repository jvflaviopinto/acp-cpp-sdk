// REQ-QT-8: o callback que chega depois de a corrotina ser destruída é ignorado.

#include "acp/qt/coro.hpp"

#include <catch2/catch_test_macros.hpp>

#include <coroutine>
#include <exception>
#include <optional>
#include <utility>

namespace {

// Tarefa dona do próprio quadro: destruí-la com a corrotina suspensa imita uma QCoro::Task
// descartada antes de a operação concluir.
struct Owned {
    struct promise_type {
        Owned get_return_object() noexcept {
            return Owned{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_never initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { std::terminate(); }
    };

    explicit Owned(std::coroutine_handle<promise_type> h) noexcept : handle(h) {}
    Owned(const Owned&) = delete;
    Owned& operator=(const Owned&) = delete;
    Owned(Owned&& other) noexcept : handle(std::exchange(other.handle, {})) {}
    Owned& operator=(Owned&&) = delete;
    ~Owned() {
        if (handle) {
            handle.destroy();
        }
    }

    std::coroutine_handle<promise_type> handle;
};

using Done = acp::core::Callback<void(acp::core::Result<int>)>;

Owned wait_value(std::optional<Done>& pending, bool& resumed) {
    // Fora do co_await: listas com chaves dentro dele derrubam o GCC 15.
    acp::qt::CallbackAwaitable<acp::core::Result<int>>::Start start = [&pending](Done done) {
        pending.emplace(std::move(done));
    };
    auto result = co_await acp::qt::await_result<int>(std::move(start));
    resumed = result.has_value();
}

} // namespace

TEST_CASE("co_await callback after the coroutine is destroyed is ignored", "[qt][coro]") {
    std::optional<Done> pending;
    bool resumed = false;
    {
        auto task = wait_value(pending, resumed);
        REQUIRE(pending.has_value());
        REQUIRE_FALSE(task.handle.done());
    } // o quadro some com a operação ainda pendente
    (*pending)(42);
    CHECK_FALSE(resumed);
}

TEST_CASE("co_await callback resumes a live coroutine", "[qt][coro]") {
    std::optional<Done> pending;
    bool resumed = false;
    auto task = wait_value(pending, resumed);
    REQUIRE(pending.has_value());
    (*pending)(42);
    CHECK(resumed);
    CHECK(task.handle.done());
}
