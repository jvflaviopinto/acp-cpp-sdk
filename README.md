# acp-cpp

SDK C++23 para o [Agent Client Protocol](https://agentclientprotocol.com) (ACP) v1, para escrever
clientes (editores, orquestradores de agentes) e agentes.

- **Núcleo JSON-RPC sem I/O** (`acp::rpc`): bidirecional, sem threads nem relógio, com conclusão
  única e diferida de toda chamada, cancelamento `$/cancel_request` nos dois sentidos, limites
  configuráveis e tolerância a linhas que não são JSON. Não conhece ACP.
- **Camada ACP tipada** (`acp::protocol`): os 203 tipos e 25 métodos do schema v1 gerados do
  schema oficial, cliente e agente com negociação, capabilities derivadas dos handlers,
  roteamento de sessões, um turno ativo por sessão, cancelamento do v1 e um reducer puro de
  estado de sessão.
- **Adaptadores opcionais**: Qt 6 (`acp::qt`: `QProcess`, fachada com sinais, `SessionModel`) e
  Asio (`acp::asio`: strand, streams, completion tokens com `use_awaitable`).
- **API sem biblioteca JSON nos headers públicos** e sem exceções como canal de erro: tudo
  devolve `acp::core::Result<T>` (`std::expected`).

> **Estado:** versão 0.x. A API pode mudar entre versões menores, sempre com nota no
> [CHANGELOG](CHANGELOG.md). A especificação do projeto é a [RFC-0001](docs/rfc/0001-acp-cpp.md).

## Requisitos

- C++23: GCC 13, Clang 19, Apple Clang 16 (Xcode 16) ou MSVC 19.38 ([ADR-0016](docs/adr/0016-compiladores-minimos.md)).
- CMake 3.25 e Ninja.
- [vcpkg](https://vcpkg.io) em `VCPKG_ROOT` (nlohmann/json; Catch2 para testes; Asio ou Boost
  para o adaptador Asio). Qt 6.5+ para o adaptador Qt.

## Compilar e testar

```sh
cmake --preset dev && cmake --build --preset dev
ctest --preset dev --output-on-failure
```

Presets: `dev`, `asan` (ASan + UBSan), `tsan`, `release` e `fuzz` (Clang com libFuzzer). Opções:

| Opção | Padrão | Efeito |
| --- | --- | --- |
| `ACP_BUILD_TESTS` | `OFF` | Testes no `ctest` (ligado nos presets de desenvolvimento) |
| `ACP_BUILD_EXAMPLES` | `OFF` | Exemplos |
| `ACP_BUILD_QT` | `OFF` | Adaptador `acp::qt` |
| `ACP_BUILD_ASIO` | `OFF` | Adaptador `acp::asio` (feature vcpkg `asio`) |
| `ACP_ASIO_USE_BOOST` | `OFF` | Boost.Asio e `ProcessTransport` (feature vcpkg `boost`) |
| `ACP_QT_WITH_QCORO` | `OFF` | `co_await` no adaptador Qt ([ADR-0017](docs/adr/0017-awaitables-proprios.md)) |
| `ACP_WARNINGS_AS_ERRORS` | `OFF` | Avisos como erro (ligado no CI) |

## Usar num projeto

```cmake
find_package(acp CONFIG REQUIRED COMPONENTS protocol)   # rpc, protocol, qt, asio
target_link_libraries(app PRIVATE acp::protocol)
```

## Cliente

O cliente abre uma conexão, cria uma sessão e envia prompts. Os updates do agente passam pelo
reducer e chegam prontos em `SessionState`. Todos os callbacks rodam pelo executor da conexão,
nunca dentro da chamada que os registrou.

```cpp file=examples/readme/client_quickstart.cpp
// Cliente: conecta, abre uma sessão e envia um prompt.
#include <acp/acp.hpp>

#include <cstdio>
#include <memory>
#include <optional>
#include <utility>

int main() {
    auto transport = std::make_unique<acp::transport::StdioTransport>();
    auto& stdio = *transport;

    acp::client::Handlers handlers;
    handlers.request_permission = [](acp::schema::RequestPermissionRequest,
                                     acp::client::PermissionResponder responder) {
        responder.cancel(); // política do host: nada é autorizado aqui
    };
    acp::client::Options options;
    options.executor = stdio.executor();
    acp::client::Connector connector{std::move(transport), std::move(handlers), std::move(options)};

    std::optional<acp::client::Connection> connection;
    std::optional<acp::client::Session> session;
    connector.initialize({.name = "my-client", .version = "1.0"}, [&](auto result) {
        if (!result) {
            return;
        }
        connection.emplace(std::move(*result));
        acp::schema::NewSessionRequest request{};
        request.cwd = "/tmp";
        connection->new_session(request, [&](auto opened) {
            if (!opened) {
                return;
            }
            session.emplace(std::move(*opened));
            session->on_update(
                [](const acp::schema::SessionUpdate&, const acp::client::SessionState& state) {
                    std::fprintf(stderr, "timeline: %zu entradas\n", state.timeline.size());
                });
            session->prompt({acp::text("Olá!")}, [&](auto response) {
                if (response) {
                    std::fprintf(stderr, "fim do turno\n");
                }
                connection->close();
            });
        });
    });
    return stdio.run_blocking().has_value() ? 0 : 1;
}
```

`PromptHandle::cancel()` implementa o cancelamento do v1: envia `session/cancel`, responde
`cancelled` às permissões pendentes e marca as tool calls não finalizadas no estado local; o
turno termina pela resposta do agente.

## Agente

```cpp file=examples/readme/agent_quickstart.cpp
// Agente: responde cada prompt com um chunk de texto.
#include <acp/acp.hpp>

#include <memory>
#include <utility>

int main() {
    auto transport = std::make_unique<acp::transport::StdioTransport>();
    auto& stdio = *transport;

    acp::agent::Handlers handlers;
    handlers.new_session = [](acp::schema::NewSessionRequest,
                              acp::agent::Reply<acp::schema::NewSessionResponse> reply) {
        reply.resolve({.session_id = acp::schema::SessionId{"s-1"}});
    };
    handlers.prompt = [](acp::schema::PromptRequest, acp::agent::PromptContext context) {
        acp::schema::AgentMessageChunk chunk{};
        chunk.content = acp::text("Recebido.");
        (void)context.update(chunk);
        context.finish(acp::schema::StopReason::end_turn);
    };

    acp::agent::Options options;
    options.executor = stdio.executor();
    options.agent_info = {.name = "my-agent", .version = "1.0"};
    acp::agent::Connector agent{std::move(transport), std::move(handlers), std::move(options)};
    agent.start();
    return stdio.run_blocking().has_value() ? 0 : 1;
}
```

O SDK responde `initialize` com as capabilities calculadas dos handlers registrados, recusa
requisições antes dele (`-32600`) e responde `-32002` para sessões desconhecidas. Se o turno for
cancelado, rejeitar ou abandonar o `PromptContext` responde `stopReason: cancelled`.

## Qt

```cpp
auto* client = new acp::qt::AgentClient(this);
connect(client, &acp::qt::AgentClient::permissionRequested, this,
        [](acp::qt::PermissionRequest* request) { request->select(request->optionIds().front()); });
client->start(acp::qt::ProcessOptions{.program = "my-agent"});
```

`ProcessTransport` encerra o processo sem bloquear (stdin fechado, `terminate()` e `kill()` por
temporizador). `SessionModel` expõe a linha do tempo da sessão a QML e Qt Widgets, com sinais
coalescidos a cada 33 ms.

## Asio

```cpp
auto connection = co_await acp::asio::async_initialize(strand, connector, info, asio::use_awaitable);
auto session = co_await acp::asio::async_new_session(strand, *connection, request, asio::use_awaitable);
auto response = co_await acp::asio::async_prompt(strand, *session, {acp::text("oi")},
                                                 asio::bind_cancellation_slot(slot, asio::use_awaitable));
```

## Exemplos

- [`examples/echo_agent`](examples/echo_agent): agente de eco por stdio, usado nos testes, no
  adaptador Qt e no `acp-tck`.
- [`examples/minimal_client`](examples/minimal_client): cliente mínimo.

## Documentação

- [RFC-0001](docs/rfc/0001-acp-cpp.md): requisitos, arquitetura e plano.
- [Decisões (ADR)](docs/adr/README.md) e [matriz de requisitos](docs/requirements.md).
- Toda API pública tem comentários `///` com posse, contexto de chamada e erros.

## Contribuir

O fluxo de trabalho (trunk-based, Conventional Commits, SemVer e publicação de versões) está em
[CONTRIBUTING.md](CONTRIBUTING.md). As mudanças de cada versão estão no [CHANGELOG.md](CHANGELOG.md).

## Licença

[Apache-2.0](LICENSE).
