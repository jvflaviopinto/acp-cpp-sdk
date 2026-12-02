// Auxiliar do teste de árvore de processos: imita um lançador como o npx.
//   tree_helper parent  inicia "tree_helper child", escreve o PID do filho e espera para sempre
//   tree_helper child   espera para sempre, sem ler o stdin
//   tree_helper stderr  escreve duas linhas no stderr de uma vez e espera para sempre
//   tree_helper jobcount escreve, ao iniciar, quantos processos o job dele tem e os limites do
//                        job ("-1 0" sem job) e espera para sempre

#include <QCoreApplication>
#include <QProcess>
#include <chrono>
#include <cstdio>
#include <string_view>
#include <thread>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

[[noreturn]] void wait_forever() {
    for (;;) {
        std::this_thread::sleep_for(std::chrono::seconds{1});
    }
}

// "<processos no job> <LimitFlags>" do job imediato do processo, ou "-1 0" sem job.
void print_job() {
#ifdef _WIN32
    JOBOBJECT_BASIC_ACCOUNTING_INFORMATION accounting{};
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
    if (QueryInformationJobObject(nullptr, JobObjectBasicAccountingInformation, &accounting,
                                  sizeof(accounting), nullptr)
            != 0
        && QueryInformationJobObject(nullptr, JobObjectExtendedLimitInformation, &limits,
                                     sizeof(limits), nullptr)
               != 0) {
        std::printf("%lu %lu\n", static_cast<unsigned long>(accounting.TotalProcesses),
                    static_cast<unsigned long>(limits.BasicLimitInformation.LimitFlags));
        return;
    }
#endif
    std::printf("-1 0\n");
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 1 && std::string_view{argv[1]} == "jobcount") {
        // Primeira coisa do processo: um job atribuído só depois da criação ainda não chegou.
        print_job();
        std::fflush(stdout);
        wait_forever();
    }
    if (argc > 1 && std::string_view{argv[1]} == "stderr") {
        std::fputs("first line\nsecond line\n", stderr);
        std::fflush(stderr);
        wait_forever();
    }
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
