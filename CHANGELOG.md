# Changelog

Todas as mudanças relevantes deste projeto são registradas neste arquivo.

O formato segue o [Keep a Changelog 1.1.0](https://keepachangelog.com/pt-BR/1.1.0/), e o projeto
adota o [Versionamento Semântico 2.0.0](https://semver.org/lang/pt-BR/spec/v2.0.0.html).

## [Unreleased]

### Fixed

- `acp::asio::BasicStreamTransport` e `acp::asio::ProcessTransport` mantêm vivo o frame em escrita
  até a conclusão: `close()` durante uma escrita não libera mais o buffer que o Asio ainda lê.
- As operações com completion token de `acp::asio` ligam o slot de cancelamento já na iniciação,
  sem perder um cancelamento emitido antes de a operação começar no `strand`, e mantêm trabalho
  pendente no executor do handler até a conclusão. Iniciadas no próprio `strand`, começam na hora.
- `acp::qt::ProcessTransport`: depois de `close()`, sinais já enfileirados não tocam mais no
  `QProcess`; um slot de `stderrLine` pode destruir o transporte; no Windows, o agente já nasce no
  Job Object (`PROC_THREAD_ATTRIBUTE_JOB_LIST`), sem a janela em que um neto escapava.
- `acp::qt::make_executor` é seguro de qualquer thread enquanto o contexto é destruído na thread
  dele: o envio e o fim do contexto são serializados por mutex, não por `QPointer`.
- `acp::qt::CallbackAwaitable` ignora o callback que chega depois de a corrotina ser destruída, em
  vez de escrever no quadro liberado e retomá-lo.
- `acp::qt::AgentClient` reiniciado com `start()` não emite `failed()` nem `closed()` da conexão
  anterior; `PermissionRequest` responde `cancelled`, se faltava, e se apaga depois de
  `cancelled()`.
- `acp::transport::StdioTransport::run_blocking()` não toca mais no transporte depois que uma
  tarefa destrói o `Peer` que o possui (REQ-LIFE-6), e uma leitura interrompida por sinal (`EINTR`)
  é refeita em vez de virar falha de leitura.
- Com `PeerOptions::trace_content`, os eventos de entrada do `Tracer` (requisição, notificação,
  resposta e mensagem inválida) trazem a mensagem em `TraceEvent::content`, como os de saída.
- `on_cancel` registrado depois de o cancelamento chegar não deixa mais uma exceção escapar pelo
  executor; ela vai ao `Tracer` como `callback_exception`.
- As chamadas de `acp::agent::Connection` feitas depois de o agente acabar concluem com `closed`
  pelo executor, em vez de descartar o callback.
- `acp::client::Session::on_update` pode trocar ou apagar o próprio callback de dentro dele.
- `acp::client::PromptHandle::cancel()` não dispara `on_cancel` de uma permissão já respondida.

## [0.2.0] - 2026-12-01

### Added

- `acp::rpc::Responder::dismiss()` conclui uma requisição recebida sem enviar resposta, para
  protocolos que proíbem responder depois de um cancelamento, como o MCP (ADR-0018).
- `acp::qt::ProcessOptions::configure` recebe o `QProcess` antes de `start()`, para ajustes que o
  SDK não cobre.

### Changed

- `acp::qt::ProcessTransport` encerra a árvore inteira do agente (`kill_process_tree`, ligado por
  padrão): grupo de processos com `setsid` no Unix e Job Object no Windows. Agentes iniciados por
  `npx` ou `cmd /c` não deixam mais filhos vivos depois do `kill()`.

## [0.1.0] - 2026-12-01

### Added

- Fluxo de contribuição: trunk-based development simplificado, Conventional Commits, changelog
  e publicação de versões por tag e GitHub Release.
- Esqueleto CMake com os alvos `acp::rpc` e `acp::protocol`, presets `dev`, `asan`, `tsan`,
  `release` e `fuzz`, e as opções `ACP_*` da seção 9 da RFC.
- `acp::core::library_version()` devolve a versão SemVer da biblioteca linkada.
- `vcpkg.json` com as features `tests`, `qt` e `asio`, e testes Catch2 v3 registrados no `ctest`
  pelos presets `dev`, `asan` e `tsan`.
- Instalação com pacote CMake por componentes: `find_package(acp CONFIG COMPONENTS rpc protocol)`
  entrega `acp::rpc` e `acp::protocol`.
- `acp::core`: `Result`/`Error`/`ErrorKind`, `Callback` (com fallback `UniqueFunction`) e
  `Executor`, `RawJson` com limite de profundidade, `StrongId`, `ExtensibleEnum` e `Limits`.
- `acp::transport`: interfaces `Transport`/`TransportEvents`, `LineFramer` linear com limite de
  frame, e `MemoryTransport` para testes determinísticos.
- Dependência privada de nlohmann/json 3.11+, isolada em `src/core/json_impl.hpp`.
- `acp::rpc::Peer`: JSON-RPC 2.0 bidirecional com chamadas tipadas por `Method`/`Notification`
  e `Codec<T>`, conclusão única diferida pelo executor, `Responder`, `CallHandle` com
  `$/cancel_request` nos dois sentidos, respostas automáticas da seção 6.3, limites,
  `StrayLinePolicy`, `Tracer` e API não tipada para métodos de extensão.
- `acp::transport::StdioTransport` com `run_blocking()` para agentes simples.
- `acp::schema`: tipos, codecs e descritores dos 25 métodos do ACP v1 gerados de `schema/v1`
  (commit `927e318`, crate 1.22.0) por `tools/codegen/generate.py`, com as anotações
  `x-deserialize-*` e alternativas `Unknown` em `SessionUpdate`, `ContentBlock` e `ToolCallContent`.
- `acp::client`: `Connector`/`Connection`/`Session`/`PromptHandle` com negociação de versão,
  capabilities derivadas dos handlers, gates de capability, roteamento de updates por sessão, um
  turno ativo por sessão, `PermissionResponder` e o cancelamento do v1; `SessionState` e reducer
  puro.
- `acp::agent`: `Connector`, `Handlers`, `Reply` e `PromptContext`, com guarda antes de
  `initialize`, `-32002` para sessão desconhecida e resposta `cancelled` depois do cancelamento.
- Helpers de conteúdo (`acp::text`, `acp::image`, ...), `<acp/acp.hpp>` e os exemplos
  `minimal_client` e `echo_agent`.
- `acp::qt`: executor Qt, `ProcessTransport` com encerramento sem bloqueio, fachada `AgentClient`
  com `PermissionRequest`, `SessionModel` com coalescência de sinais e `co_await` opcional
  (`ACP_QT_WITH_QCORO`).
- `acp::asio`: executor por strand, `BasicStreamTransport`, operações com completion tokens
  (`async_initialize`, `async_new_session`, `async_prompt`, `async_call`) e cancelamento pelo slot
  do Asio; `ProcessTransport` com Boost.Process v2 (`ACP_ASIO_USE_BOOST`).
- Pacote CMake com os componentes `qt` e `asio` e suas dependências.

[Unreleased]: https://github.com/jvflaviopinto/acp-cpp-sdk/compare/v0.2.0...HEAD
[0.2.0]: https://github.com/jvflaviopinto/acp-cpp-sdk/compare/v0.1.0...v0.2.0
[0.1.0]: https://github.com/jvflaviopinto/acp-cpp-sdk/releases/tag/v0.1.0
