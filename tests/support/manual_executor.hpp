#pragma once

#include "acp/core/callback.hpp"
#include "acp/transport/memory_transport.hpp"

#include <cstddef>
#include <deque>
#include <utility>

namespace acp::test {

/// Executor FIFO que só roda tarefas quando o teste manda. Deve viver mais que os objetos que
/// recebem `executor()`.
class ManualExecutor {
public:
    /// Executor que enfileira aqui.
    [[nodiscard]] core::Executor executor() {
        return [this](core::Callback<void()> task) { tasks_.push_back(std::move(task)); };
    }

    /// Roda a próxima tarefa. Devolve falso se a fila estiver vazia.
    bool run_one() {
        if (tasks_.empty()) {
            return false;
        }
        auto task = std::move(tasks_.front());
        tasks_.pop_front();
        task();
        return true;
    }

    /// Roda tarefas, inclusive as enfileiradas durante a execução, até a fila esvaziar.
    std::size_t run_all() {
        std::size_t count = 0;
        while (run_one()) {
            ++count;
        }
        return count;
    }

    [[nodiscard]] std::size_t pending() const noexcept { return tasks_.size(); }

private:
    std::deque<core::Callback<void()>> tasks_;
};

/// Alterna entrega de bytes e execução de tarefas até nada mais acontecer. Devolve o número de
/// rodadas com atividade; um limite alto evita laço infinito em teste quebrado.
inline std::size_t drive(transport::MemoryLink& link, ManualExecutor& executor,
                         std::size_t max_rounds = 100000) {
    std::size_t rounds = 0;
    while (rounds < max_rounds) {
        const std::size_t activity = link.pump() + executor.run_all();
        if (activity == 0) {
            break;
        }
        ++rounds;
    }
    return rounds;
}

} // namespace acp::test
