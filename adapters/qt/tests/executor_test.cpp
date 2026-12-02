// REQ-QT-2 e REQ-QT-6: executor FIFO no laço de eventos e callbacks guardados por contexto.

#include "acp/qt/executor.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QCoreApplication>
#include <QObject>
#include <QTest>
#include <atomic>
#include <memory>
#include <thread>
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

TEST_CASE("qt executor is safe while the context dies on its thread", "[qt][executor]") {
    for (int round = 0; round < 20; ++round) {
        auto* context = new QObject;
        auto executor = acp::qt::make_executor(context);
        std::atomic<bool> stop{false};
        std::atomic<int> posted{0};
        std::thread producer{[&] {
            while (!stop.load()) {
                executor([] {});
                posted.fetch_add(1);
            }
        }};
        while (posted.load() < 50) {
            std::this_thread::yield();
        }
        delete context; // na thread dona, enquanto a outra thread enfileira
        stop = true;
        producer.join();
        QCoreApplication::processEvents();
    }
    SUCCEED();
}
