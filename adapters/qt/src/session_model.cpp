#include "acp/qt/session_model.hpp"

#include "acp/core/extensible_enum.hpp"
#include "acp/qt/executor.hpp"

#include <QPointer>
#include <QString>
#include <variant>

namespace acp::qt {

namespace {

QString role_name(client::MessageRole role) {
    switch (role) {
    case client::MessageRole::user:
        return QStringLiteral("user");
    case client::MessageRole::agent:
        return QStringLiteral("agent");
    case client::MessageRole::agent_thought:
        return QStringLiteral("agent_thought");
    case client::MessageRole::session:
        return QStringLiteral("session");
    }
    return {};
}

QString text_of(const client::MessageEntry& message) {
    QString out;
    for (const auto& block : message.content) {
        if (const auto* text = std::get_if<schema::TextContent>(&block)) {
            out += QString::fromStdString(text->text);
        }
    }
    return out;
}

} // namespace

SessionModel::SessionModel(QObject* parent) : QAbstractListModel(parent) {
    timer_.setSingleShot(true);
    timer_.setInterval(33);
    connect(&timer_, &QTimer::timeout, this, &SessionModel::flush);
}

void SessionModel::attach(client::Session& session) {
    setState(session.state());
    session.on_update([self = QPointer<SessionModel>(this)](const schema::SessionUpdate& /*update*/,
                                                            const client::SessionState& state) {
        if (!self.isNull()) {
            self->setState(state);
        }
    });
}

void SessionModel::setState(const client::SessionState& state) {
    latest_ = state;
    if (!timer_.isActive()) {
        timer_.start();
    }
}

void SessionModel::flush() {
    timer_.stop();
    const auto old_rows = static_cast<int>(shown_.timeline.size());
    const auto new_rows = static_cast<int>(latest_.timeline.size());
    // A linha do tempo só cresce e altera entradas existentes (REQ-ACP-21).
    int changed_first = -1;
    int changed_last = -1;
    for (int row = 0; row < old_rows && row < new_rows; ++row) {
        const auto r = static_cast<std::size_t>(row);
        if (!(shown_.timeline[r] == latest_.timeline[r])) {
            if (changed_first < 0) {
                changed_first = row;
            }
            changed_last = row;
        }
    }
    if (new_rows < old_rows) {
        // Nunca acontece com o reducer; um estado novo de outra sessão reinicia o modelo.
        beginResetModel();
        shown_ = latest_;
        endResetModel();
        return;
    }
    // Primeiro as linhas existentes mudam, depois as novas entram: quem observa o modelo vê cada
    // passo consistente.
    if (changed_first >= 0) {
        auto existing = latest_;
        existing.timeline.resize(static_cast<std::size_t>(old_rows));
        shown_ = std::move(existing);
        emit dataChanged(index(changed_first), index(changed_last));
    }
    if (new_rows > old_rows) {
        beginInsertRows(QModelIndex(), old_rows, new_rows - 1);
        shown_ = latest_;
        endInsertRows();
    } else {
        shown_ = latest_;
    }
}

void SessionModel::setCoalesceInterval(std::chrono::milliseconds interval) {
    timer_.setInterval(static_cast<int>(interval.count()));
}

std::chrono::milliseconds SessionModel::coalesceInterval() const noexcept {
    return std::chrono::milliseconds{timer_.interval()};
}

int SessionModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : static_cast<int>(shown_.timeline.size());
}

QVariant SessionModel::data(const QModelIndex& index, int role) const {
    if (!checkIndex(index, CheckIndexOption::IndexIsValid | CheckIndexOption::ParentIsInvalid)) {
        return {};
    }
    const auto& entry = shown_.timeline[static_cast<std::size_t>(index.row())];
    if (role == EntryIndexRole) {
        return QVariant::fromValue(static_cast<qulonglong>(entry.index));
    }
    if (const auto* message = std::get_if<client::MessageEntry>(&entry.item)) {
        switch (role) {
        case Qt::DisplayRole:
        case TextRole:
            return text_of(*message);
        case KindRole:
            return QStringLiteral("message");
        case MessageRoleRole:
            return role_name(message->role);
        default:
            return {};
        }
    }
    const auto& call = std::get<client::ToolCallEntry>(entry.item);
    switch (role) {
    case Qt::DisplayRole:
    case TextRole:
        return QString::fromStdString(call.title);
    case KindRole:
        return QStringLiteral("tool_call");
    case ToolCallIdRole:
        return QString::fromStdString(call.id.value());
    case ToolStatusRole:
        return QString::fromUtf8(core::EnumTraits<schema::ToolCallStatus>::to_wire(call.status));
    case CancelledRole:
        return call.cancelled_locally;
    default:
        return {};
    }
}

QHash<int, QByteArray> SessionModel::roleNames() const {
    return {{KindRole, "kind"},
            {MessageRoleRole, "messageRole"},
            {TextRole, "text"},
            {ToolCallIdRole, "toolCallId"},
            {ToolStatusRole, "toolStatus"},
            {CancelledRole, "cancelled"},
            {EntryIndexRole, "entryIndex"},
            {Qt::DisplayRole, "display"}};
}

} // namespace acp::qt
