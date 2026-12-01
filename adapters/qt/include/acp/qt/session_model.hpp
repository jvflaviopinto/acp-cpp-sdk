#pragma once

#include "acp/client/session.hpp"
#include "acp/client/session_state.hpp"

#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QTimer>
#include <QVariant>
#include <chrono>

namespace acp::qt {

/// `QAbstractListModel` sobre a linha do tempo de um `client::SessionState` (REQ-QT-7).
///
/// Cada update é aplicado ao estado na hora (`state()`), mas os sinais de modelo saem no máximo a
/// cada `coalesceInterval()` (33 ms por padrão). O modelo só reflete o estado produzido pelo
/// reducer; não tem regra de protocolo própria.
class SessionModel final : public QAbstractListModel {
    Q_OBJECT

public:
    enum Role {
        KindRole = Qt::UserRole + 1, ///< "message" ou "tool_call"
        MessageRoleRole,             ///< "user", "agent", "agent_thought", "session"
        TextRole,                    ///< texto das mensagens ou título da tool call
        ToolCallIdRole,
        ToolStatusRole, ///< "pending", "in_progress", "completed", "failed"
        CancelledRole,  ///< tool call cancelada localmente
        EntryIndexRole  ///< índice estável na linha do tempo
    };
    Q_ENUM(Role)

    explicit SessionModel(QObject* parent = nullptr);

    /// Passa a refletir `session` e registra o `on_update` dela. A sessão deve viver mais que o
    /// modelo; destruir o modelo antes é seguro.
    void attach(client::Session& session);

    /// Substitui o estado observado; os sinais saem no próximo ciclo de coalescência.
    void setState(const client::SessionState& state);

    /// Emite já os sinais pendentes.
    void flush();

    void setCoalesceInterval(std::chrono::milliseconds interval);
    [[nodiscard]] std::chrono::milliseconds coalesceInterval() const noexcept;

    /// Estado mais recente, mesmo que os sinais ainda não tenham saído.
    [[nodiscard]] const client::SessionState& state() const noexcept { return latest_; }

    [[nodiscard]] int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

private:
    client::SessionState latest_;
    client::SessionState shown_;
    QTimer timer_;
};

} // namespace acp::qt
