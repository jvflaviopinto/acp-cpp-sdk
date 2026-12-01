#pragma once

#include "acp/core/callback.hpp"

#include <QObject>
#include <QPointer>
#include <memory>
#include <utility>

namespace acp::qt {

/// Executor que enfileira tarefas no laço de eventos da thread de `context`, com
/// `QMetaObject::invokeMethod(..., Qt::QueuedConnection)` (REQ-QT-2). FIFO.
///
/// Pode ser chamado de qualquer thread. Tarefas enfileiradas depois que `context` é destruído são
/// descartadas: o contexto deve ser dono da conexão que usa o executor.
[[nodiscard]] core::Executor make_executor(QObject* context);

/// Envolve `fn` para que ele não rode depois de `context` ser destruído (REQ-QT-6). Só a fachada
/// Qt usa esta exceção à conclusão única (REQ-LIFE-4).
template <class... Args>
[[nodiscard]] core::Callback<void(Args...)> guarded(QObject* context,
                                                    core::Callback<void(Args...)> fn) {
    return [guard = QPointer<QObject>(context), fn = std::move(fn)](Args... args) mutable {
        if (!guard.isNull()) {
            fn(std::forward<Args>(args)...);
        }
    };
}

} // namespace acp::qt
