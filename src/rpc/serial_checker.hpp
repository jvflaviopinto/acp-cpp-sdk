#pragma once

// REQ-LIFE-2: em debug, detecta entrada concorrente no contexto serializado e aborta. Reentrada
// na mesma thread (um handler chamando o Peer) é permitida. Em release, não custa nada.

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <thread>

namespace acp::rpc::detail {

class SerialChecker {
public:
#if defined(NDEBUG) && !defined(ACP_SERIAL_CHECKER)
    class Guard {
    public:
        explicit Guard(SerialChecker& /*checker*/) noexcept {}
    };
#else
    class Guard {
    public:
        explicit Guard(SerialChecker& checker) noexcept : checker_(checker) {
            const auto self = std::this_thread::get_id();
            auto expected = std::thread::id{};
            if (!checker_.owner_.compare_exchange_strong(expected, self) && expected != self) {
                std::fputs("acp-cpp: entrada concorrente no contexto serializado de uma conexão "
                           "(REQ-LIFE-1). Encaminhe as chamadas pelo Executor.\n",
                           stderr);
                std::abort();
            }
            ++checker_.depth_;
        }
        Guard(const Guard&) = delete;
        Guard(Guard&&) = delete;
        Guard& operator=(const Guard&) = delete;
        Guard& operator=(Guard&&) = delete;
        ~Guard() {
            if (--checker_.depth_ == 0) {
                checker_.owner_.store(std::thread::id{});
            }
        }

    private:
        SerialChecker& checker_;
    };

private:
    std::atomic<std::thread::id> owner_{};
    int depth_ = 0;
#endif
};

} // namespace acp::rpc::detail
