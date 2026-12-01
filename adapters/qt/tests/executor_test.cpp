// REQ-QT-2 e REQ-QT-6: executor FIFO no laço de eventos e callbacks guardados por contexto.

#include "acp/qt/executor.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QCoreApplication>
#include <QObject>
#include <QTest>
#include <memory>
#include <vector>

TEST_CASE("qt executor runs tasks later and in order", "[qt][executor]") {
    QObject context;
    auto executor = acp::qt::make_executor(&context);
    std::vector<int> order;
    executor([&] { order.push_back(1); });
    executor([&] { order.push_back(2); });
    CHECK(order.empty()); // nunca dentro da chamada
    QCoreApplication::processEvents();
    CHECK(order == std::vector<int>{1, 2});
}

TEST_CASE("qt executor drops tasks after the context dies", "[qt][executor]") {
    auto context = std::make_unique<QObject>();
    auto executor = acp::qt::make_executor(context.get());
    int ran = 0;
    executor([&] { ++ran; });
    context.reset();
    QCoreApplication::processEvents();
    executor([&] { ++ran; });
    QCoreApplication::processEvents();
    CHECK(ran == 0);
}

TEST_CASE("guarded callbacks do not run after the context is destroyed", "[qt][executor]") {
    auto context = std::make_unique<QObject>();
    int ran = 0;
    auto fn = acp::qt::guarded<int>(context.get(), [&](int value) { ran += value; });
    fn(1);
    context.reset();
    fn(10);
    CHECK(ran == 1);
}
