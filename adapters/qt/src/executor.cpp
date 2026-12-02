#include "acp/qt/executor.hpp"

#include <QMetaObject>
#include <memory>
#include <mutex>

namespace acp::qt {

namespace {

// Alvo do executor visível de qualquer thread. `destroyed` zera o ponteiro sob o mesmo mutex
// que protege o envio: ou a tarefa é postada antes de o objeto começar a morrer (e o destrutor
// do QObject a descarta), ou ela vê o ponteiro nulo. Um QPointer lido de outra thread não dá
// essa garantia.
struct Target {
    std::mutex mutex;
    QObject* object = nullptr;
};

} // namespace

core::Executor make_executor(QObject* context) {
    auto target = std::make_shared<Target>();
    if (context != nullptr) {
        target->object = context;
        // Sem objeto de contexto: roda direto na thread que destrói `context`.
        QObject::connect(context, &QObject::destroyed, [target] {
            const std::scoped_lock lock{target->mutex};
            target->object = nullptr;
        });
    }
    return [target](core::Callback<void()> task) {
        // O functor do Qt precisa ser copiável; a tarefa move-only vai num shared_ptr.
        auto shared = std::make_shared<core::Callback<void()>>(std::move(task));
        const std::scoped_lock lock{target->mutex};
        if (target->object == nullptr) {
            return;
        }
        QMetaObject::invokeMethod(target->object, [shared] { (*shared)(); }, Qt::QueuedConnection);
    };
}

} // namespace acp::qt
