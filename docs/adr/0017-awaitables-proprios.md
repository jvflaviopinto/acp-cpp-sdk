# ADR-0017: O adaptador Qt usa awaitables próprios, sem depender de QCoro

- Status: aceita
- Data: 2026-12-01

## Contexto
Questão Q7 da RFC-0001: o adaptador Qt depende de QCoro ou ganha awaitables próprios? REQ-QT-8
pede `co_await` opcional, pela opção `ACP_QT_WITH_QCORO`. QCoro traz um tipo de tarefa e
integrações com QtNetwork e QtDBus que o SDK não usa, e é mais uma dependência a empacotar.

## Decisão
O adaptador oferece `acp::qt::CallbackAwaitable` e `acp::qt::await_result<T>` em
`<acp/qt/coro.hpp>`: um awaitable C++20 sobre a API de callbacks, que retoma a corrotina quando o
callback chega pelo executor da conexão. Ele funciona com qualquer tipo de corrotina, inclusive
`QCoro::Task`. A opção `ACP_QT_WITH_QCORO` mantém o nome da RFC e passa a instalar esse header e
compilar seu teste; ela não exige QCoro instalado.

## Consequências
Quem usa QCoro escreve `co_await acp::qt::await_result<...>(...)` dentro de um `QCoro::Task` sem
nenhuma ponte. O SDK não fornece tipo de tarefa próprio (ADR-0003 continua valendo). Sem a opção,
a API do adaptador é só de callbacks e sinais.

## Alternativas rejeitadas
Depender de QCoro; criar um tipo `Task` próprio no adaptador.
