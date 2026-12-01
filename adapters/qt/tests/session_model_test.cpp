// REQ-QT-7 / AT-18: SessionModel com coalescência, validado por QAbstractItemModelTester.

#include "acp/qt/session_model.hpp"

#include "acp/client/reducer.hpp"
#include "acp/content.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QAbstractItemModelTester>
#include <QCoreApplication>
#include <QSignalSpy>
#include <QStringList>
#include <QTest>
#include <chrono>

namespace schema = acp::schema;
using acp::client::SessionState;

namespace {

// O tester reporta por qWarning; um qFatal abriria a janela de abort no Windows e travaria o teste.
QStringList& tester_messages() {
    static QStringList messages;
    return messages;
}

void record_message(QtMsgType type, const QMessageLogContext& /*context*/, const QString& text) {
    // Sem QtGui, o tester avisa ao sondar DecorationRole (QPixmap); não é falha do modelo.
    if (type != QtDebugMsg && type != QtInfoMsg
        && !text.startsWith(QStringLiteral("Trying to construct an instance of an invalid type"))) {
        tester_messages() << text;
    }
}

schema::SessionUpdate chunk(const char* text) {
    schema::AgentMessageChunk update{};
    update.content = acp::text(text);
    return update;
}

} // namespace

TEST_CASE("session model coalesces model signals", "[qt][model]") {
    tester_messages().clear();
    const auto previous = qInstallMessageHandler(record_message);
    acp::qt::SessionModel model;
    QAbstractItemModelTester tester{&model,
                                    QAbstractItemModelTester::FailureReportingMode::Warning};
    QSignalSpy inserted{&model, &QAbstractItemModel::rowsInserted};
    int changed = 0;
    QObject::connect(&model, &QAbstractItemModel::dataChanged, [&changed] { ++changed; });
    model.setCoalesceInterval(std::chrono::milliseconds{20});

    SessionState state;
    state = acp::client::apply(state, chunk("Hel"));
    model.setState(state);
    state = acp::client::apply(state, chunk("lo"));
    model.setState(state);
    CHECK(model.rowCount() == 0); // sinais ainda não saíram
    CHECK(model.state().timeline.size() == 1);

    REQUIRE(QTest::qWaitFor([&] { return inserted.count() == 1; }, 1000));
    CHECK(model.rowCount() == 1);
    CHECK(model.data(model.index(0), acp::qt::SessionModel::TextRole).toString() == "Hello");
    CHECK(model.data(model.index(0), acp::qt::SessionModel::KindRole).toString() == "message");

    state = acp::client::apply(state, chunk("!"));
    schema::ToolCall call{};
    call.tool_call_id = schema::ToolCallId{"t1"};
    call.title = "Search";
    state = acp::client::apply(state, schema::SessionUpdate{call});
    model.setState(state);
    model.flush();
    CHECK(inserted.count() == 2);
    CHECK(changed == 1);
    CHECK(model.rowCount() == 2);
    CHECK(model.data(model.index(0), acp::qt::SessionModel::TextRole).toString() == "Hello!");
    CHECK(model.data(model.index(1), acp::qt::SessionModel::ToolStatusRole).toString()
          == "pending");

    state = acp::client::apply(state, acp::client::LocalEvent{acp::client::TurnStarted{1}});
    state = acp::client::apply(state, acp::client::LocalEvent{acp::client::CancelRequested{1}});
    model.setState(state);
    model.flush();
    CHECK(model.data(model.index(1), acp::qt::SessionModel::CancelledRole).toBool());
    CHECK(model.roleNames().value(acp::qt::SessionModel::TextRole) == "text");
    qInstallMessageHandler(previous);
    for (const auto& message : tester_messages()) {
        UNSCOPED_INFO(message.toStdString());
    }
    CHECK(tester_messages().isEmpty());
}
