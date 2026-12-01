#include "acp/qt/executor.hpp"

#include <QMetaObject>

namespace acp::qt {

core::Executor make_executor(QObject* context) {
    return [guard = QPointer<QObject>(context)](core::Callback<void()> task) {
        QObject* target = guard.data();
        if (target == nullptr) {
            return;
        }
        // O functor do Qt precisa ser copiável; a tarefa move-only vai num shared_ptr.
        auto shared = std::make_shared<core::Callback<void()>>(std::move(task));
        QMetaObject::invokeMethod(target, [shared] { (*shared)(); }, Qt::QueuedConnection);
    };
}

} // namespace acp::qt
