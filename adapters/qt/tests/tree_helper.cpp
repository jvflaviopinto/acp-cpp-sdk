// Auxiliar do teste de árvore de processos: imita um lançador como o npx.
//   tree_helper parent  inicia "tree_helper child", escreve o PID do filho e espera para sempre
//   tree_helper child   espera para sempre, sem ler o stdin

#include <QCoreApplication>
#include <QProcess>
#include <chrono>
#include <cstdio>
#include <string_view>
#include <thread>

int main(int argc, char** argv) {
    if (argc > 1 && std::string_view{argv[1]} == "child") {
        for (;;) {
            std::this_thread::sleep_for(std::chrono::seconds{1});
        }
    }
    QCoreApplication app(argc, argv);
    // O filho fica solto de propósito: se o pai morrer à força, ele sobrevive, como o agente
    // iniciado pelo npx.
    auto* child = new QProcess;
    child->setProgram(QCoreApplication::applicationFilePath());
    child->setArguments({QStringLiteral("child")});
    child->setStandardInputFile(QProcess::nullDevice());
    child->setStandardOutputFile(QProcess::nullDevice());
    child->start();
    if (!child->waitForStarted()) {
        return 1;
    }
    std::printf("%lld\n", static_cast<long long>(child->processId()));
    std::fflush(stdout);
    return QCoreApplication::exec(); // ignora o EOF no stdin
}
