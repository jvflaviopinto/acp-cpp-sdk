// REQ-QT-4: o encerramento atinge a árvore inteira do agente, não só o processo iniciado.

#include "acp/qt/process_transport.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QProcess>
#include <QTest>
#include <chrono>
#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <utility>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <sys/types.h>

#include <QFile>
#include <csignal>
#endif

#if defined(ACP_TREE_HELPER)

namespace {

struct Events final : acp::transport::TransportEvents {
    std::string data;
    bool eof = false;
    void on_bytes(std::span<const std::byte> chunk) override {
        data.append(reinterpret_cast<const char*>(chunk.data()), chunk.size());
    }
    void on_eof() override { eof = true; }
    void on_error(acp::core::Error /*error*/) override {}
};

bool alive(long long pid) {
#ifdef Q_OS_WIN
    HANDLE handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, static_cast<DWORD>(pid));
    if (handle == nullptr) {
        return false;
    }
    DWORD code = 0;
    const bool running = GetExitCodeProcess(handle, &code) != 0 && code == STILL_ACTIVE;
    CloseHandle(handle);
    return running;
#else
    if (::kill(static_cast<pid_t>(pid), 0) != 0) {
        return false;
    }
    // Zumbi ainda não recolhido pelo init conta como morto.
    QFile stat(QStringLiteral("/proc/%1/stat").arg(pid));
    if (stat.open(QIODevice::ReadOnly)) {
        const QByteArray line = stat.readAll();
        const auto paren = line.lastIndexOf(')');
        if (paren >= 0 && paren + 2 < line.size() && line[paren + 2] == 'Z') {
            return false;
        }
    }
    return true;
#endif
}

long long start_tree(acp::qt::ProcessTransport& transport, Events& events) {
    transport.start(events);
    REQUIRE(QTest::qWaitFor([&] { return events.data.find('\n') != std::string::npos; }, 10000));
    return std::stoll(events.data);
}

acp::qt::ProcessOptions helper() {
    acp::qt::ProcessOptions options;
    options.program = QString::fromUtf8(ACP_TREE_HELPER);
    options.arguments = {QStringLiteral("parent")};
    options.grace = std::chrono::milliseconds{200};
    return options;
}

} // namespace

TEST_CASE("qt close ends the child of a launcher", "[qt][process][tree]") {
    Events events;
    auto transport = std::make_unique<acp::qt::ProcessTransport>(helper());
    const auto child = start_tree(*transport, events);
    REQUIRE(alive(child));
    transport->close();
    transport.reset();
    // stdin fechado é ignorado; terminate e kill chegam ao grupo depois de dois prazos.
    CHECK(QTest::qWaitFor([&] { return !alive(child); }, 10000));
}

TEST_CASE("qt without kill_process_tree only ends the launched process", "[qt][process][tree]") {
    Events events;
    auto options = helper();
    options.kill_process_tree = false;
    auto transport = std::make_unique<acp::qt::ProcessTransport>(std::move(options));
    const auto child = start_tree(*transport, events);
    transport->close();
    transport.reset();
    QTest::qWait(1500);
    CHECK(alive(child)); // o comportamento antigo: o filho sobrevive
#ifdef Q_OS_WIN
    if (HANDLE handle = OpenProcess(PROCESS_TERMINATE, FALSE, static_cast<DWORD>(child))) {
        TerminateProcess(handle, 1);
        CloseHandle(handle);
    }
#else
    ::kill(static_cast<pid_t>(child), SIGKILL);
#endif
}

TEST_CASE("qt configure runs before the process starts", "[qt][process][tree]") {
    Events events;
    auto options = helper();
    bool called = false;
    options.configure = [&called](QProcess& process) {
        called = true;
        CHECK(process.state() == QProcess::NotRunning);
        CHECK(process.arguments() == QStringList{QStringLiteral("parent")});
    };
    auto transport = std::make_unique<acp::qt::ProcessTransport>(std::move(options));
    CHECK(called);
    const auto child = start_tree(*transport, events);
    transport->close();
    transport.reset();
    CHECK(QTest::qWaitFor([&] { return !alive(child); }, 10000));
}

#endif
