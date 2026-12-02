// AT-18: fluxo completo com o echo_agent por QProcess e encerramento sem bloquear.

#include "acp/qt/agent_client.hpp"

#include "acp/content.hpp"
#include "acp/qt/session_model.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QPointer>
#include <QSignalSpy>
#include <QTest>
#include <optional>
#include <utility>

namespace schema = acp::schema;
using acp::core::Result;

#if defined(ACP_ECHO_AGENT)

namespace {

acp::qt::ProcessOptions echo_agent() {
    acp::qt::ProcessOptions options;
    options.program = QString::fromUtf8(ACP_ECHO_AGENT);
    options.grace = std::chrono::milliseconds{500};
    return options;
}

struct Running {
    acp::qt::AgentClient client;
    std::optional<acp::client::Session> session;

    void open() {
        QSignalSpy ready{&client, &acp::qt::AgentClient::initialized};
        QSignalSpy failed{&client, &acp::qt::AgentClient::failed};
        client.start(echo_agent());
        REQUIRE(QTest::qWaitFor([&] { return ready.count() + failed.count() > 0; }, 10000));
        REQUIRE(ready.count() == 1);
        REQUIRE(client.isInitialized());
        schema::NewSessionRequest request{};
        request.cwd = "/";
        client.newSession(request, &client, [this](Result<acp::client::Session> result) {
            REQUIRE(result.has_value());
            session.emplace(std::move(*result));
        });
        REQUIRE(QTest::qWaitFor([&] { return session.has_value(); }, 10000));
    }
};

} // namespace

TEST_CASE("qt agent client talks to echo_agent over QProcess", "[qt][process]") {
    Running r;
    r.open();
    CHECK(r.client.connection()->agent_info()->name == "acp-cpp-echo-agent");

    acp::qt::SessionModel model;
    model.attach(*r.session);
    std::optional<schema::StopReason> stop;
    r.session->prompt({acp::text("hello qt")}, [&](Result<schema::PromptResponse> response) {
        REQUIRE(response.has_value());
        stop = response->stop_reason;
    });
    REQUIRE(QTest::qWaitFor([&] { return stop.has_value(); }, 10000));
    CHECK(stop == schema::StopReason::end_turn);
    model.flush();
    REQUIRE(model.rowCount() == 1);
    CHECK(model.data(model.index(0), acp::qt::SessionModel::TextRole).toString() == "hello qt");
}

TEST_CASE("qt agent client exposes permission requests as objects", "[qt][process]") {
    Running r;
    r.open();
    QObject::connect(&r.client, &acp::qt::AgentClient::permissionRequested,
                     [](acp::qt::PermissionRequest* request) {
                         CHECK(request->title() == "Echo something");
                         CHECK(request->optionIds().size() == 2);
                         request->select(request->optionIds().front());
                     });
    std::optional<schema::StopReason> stop;
    r.session->prompt({acp::text("/permission")}, [&](Result<schema::PromptResponse> response) {
        stop = response->stop_reason;
    });
    REQUIRE(QTest::qWaitFor([&] { return stop.has_value(); }, 10000));
    CHECK(stop == schema::StopReason::end_turn);
}

TEST_CASE("qt cancelled permission request deletes itself", "[qt][process]") {
    Running r;
    r.open();
    QPointer<acp::qt::PermissionRequest> held;
    int cancelled = 0;
    QObject::connect(&r.client, &acp::qt::AgentClient::permissionRequested,
                     [&](acp::qt::PermissionRequest* request) {
                         held = request;
                         QObject::connect(request, &acp::qt::PermissionRequest::cancelled,
                                          [&cancelled] { ++cancelled; });
                     });
    std::optional<schema::StopReason> stop;
    auto turn =
        r.session->prompt({acp::text("/permission")}, [&](Result<schema::PromptResponse> response) {
            stop = response ? response->stop_reason : schema::StopReason::cancelled;
        });
    REQUIRE(QTest::qWaitFor([&] { return !held.isNull(); }, 10000));
    turn.cancel(); // o turno conclui a permissão com cancelled e avisa a interface
    REQUIRE(QTest::qWaitFor([&] { return held.isNull(); }, 10000));
    CHECK(cancelled == 1);
    CHECK(QTest::qWaitFor([&] { return stop.has_value(); }, 10000));
}

TEST_CASE("qt restart ignores callbacks of the previous connection", "[qt][process]") {
    acp::qt::AgentClient client;
    QSignalSpy ready{&client, &acp::qt::AgentClient::initialized};
    QSignalSpy failed{&client, &acp::qt::AgentClient::failed};
    QSignalSpy closed{&client, &acp::qt::AgentClient::closed};
    client.start(echo_agent());
    client.start(echo_agent()); // antes de o primeiro initialize concluir
    REQUIRE(QTest::qWaitFor([&] { return ready.count() == 1; }, 10000));
    client.start(echo_agent()); // depois de inicializado
    REQUIRE(QTest::qWaitFor([&] { return ready.count() == 2; }, 10000));
    QTest::qWait(300);
    CHECK(failed.count() == 0);
    CHECK(closed.count() == 0);
    CHECK(client.isInitialized());
}

TEST_CASE("qt close does not block and the process exits", "[qt][process]") {
    auto r = std::make_unique<Running>();
    r->open();
    QSignalSpy closed{&r->client, &acp::qt::AgentClient::closed};
    QElapsedTimer timer;
    timer.start();
    r->client.close();
    r.reset(); // destruir também não bloqueia
    CHECK(timer.elapsed() < 500);
    // O processo recebe EOF no stdin e termina; o QProcess se apaga sozinho.
    QTest::qWait(1500);
}

#endif

TEST_CASE("qt agent client reports a program that fails to start", "[qt][process]") {
    acp::qt::AgentClient client;
    QSignalSpy failed{&client, &acp::qt::AgentClient::failed};
    acp::qt::ProcessOptions options;
    options.program = QStringLiteral("acp-cpp-this-program-does-not-exist");
    client.start(std::move(options));
    REQUIRE(QTest::qWaitFor([&] { return failed.count() == 1; }, 10000));
    CHECK_FALSE(client.isInitialized());
}
