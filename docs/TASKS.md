# Tarefas

Espelho da seção 13 da [RFC-0001](rfc/0001-acp-cpp.md). Marque a caixa no PR que fecha a tarefa.

## M0 Fundação

- [x] **T0.1** Esqueleto CMake: targets `acp::rpc` e `acp::protocol` vazios, presets, opções e avisos. Pronto quando: `cmake --preset dev` e o build passam.
- [x] **T0.2** `vcpkg.json`, Catch2 e um teste trivial no `ctest` _(depende de T0.1)_. Pronto quando: `ctest --preset dev` verde.
- [x] **T0.3** CI com a matriz de compiladores, `asan`, `tsan`, formatação e análise estática _(depende de T0.2)_. Pronto quando: Pipeline verde; mínimos de compilador confirmados, inclusive Apple Clang.
- [x] **T0.4** `CLAUDE.md`, `.clang-format`, `.clang-tidy`, `docs/rfc`, `docs/adr` e `docs/TASKS.md` _(depende de T0.1)_. Pronto quando: Arquivos presentes e verificação de formato no CI.
- [x] **T0.5** Instalação, exportação e projeto externo mínimo em `tests/package` _(depende de T0.1)_. Pronto quando: Projeto externo configura com `find_package(acp)`.

## M1 Tipos e framing

- [ ] **T1.1** `Result`, `Error` e `ErrorKind` _(depende de T0.2)_. Pronto quando: Testes unitários; REQ-CORE-1.
- [ ] **T1.2** `Callback` com fallback `UniqueFunction`, e `Executor` _(depende de T0.2)_. Pronto quando: Testes passam com o fallback forçado por macro; REQ-CORE-2.
- [ ] **T1.3** `RawJson` e `src/core/json_impl.hpp`, com limite de profundidade _(depende de T1.1)_. Pronto quando: REQ-CORE-3; `check_includes.py` verde.
- [ ] **T1.4** `StrongId`, `ExtensibleEnum` e `Limits` _(depende de T1.1)_. Pronto quando: REQ-CORE-4 a 6.
- [ ] **T1.5** `LineFramer` _(depende de T1.1)_. Pronto quando: AT-3.
- [ ] **T1.6** `Transport`, `MemoryTransport` com `pump()`, executor de teste e scripted\_peer _(depende de T1.2)_. Pronto quando: REQ-TRN-1, 2 e 10.
- [ ] **T1.7** Alvo de fuzz do framer _(depende de T1.5)_. Pronto quando: 60 s sem falha.

## M2 Peer

- [ ] **T2.1** `RequestId`, envelopes e codec de envelope _(depende de T1.3)_. Pronto quando: AT-4.
- [ ] **T2.2** `Peer`: tabela de pendentes, `call`, `notify` e conclusão única diferida _(depende de T2.1, T1.6)_. Pronto quando: AT-5.
- [ ] **T2.3** `Peer`: despacho de entrada, `Responder` e respostas automáticas _(depende de T2.2)_. Pronto quando: AT-7; tabela da seção 6.3 coberta.
- [ ] **T2.4** Ciclo de vida: `close`, destruição em callback, ordem de despacho e `SerialChecker` _(depende de T2.3)_. Pronto quando: AT-6 e AT-8 sob ASan.
- [ ] **T2.5** `$/cancel_request` nos dois sentidos e `CallHandle` _(depende de T2.3)_. Pronto quando: REQ-RPC-8 e 9.
- [ ] **T2.6** Limites e `StrayLinePolicy` _(depende de T2.3)_. Pronto quando: AT-9.
- [ ] **T2.7** `Tracer` e API não tipada de extensão _(depende de T2.3)_. Pronto quando: REQ-RPC-10 e 11.
- [ ] **T2.8** `StdioTransport` e `run_blocking` _(depende de T2.4)_. Pronto quando: Processo de eco responde por pipe em teste de integração.
- [ ] **T2.9** Alvo de fuzz do codec de envelope _(depende de T2.1)_. Pronto quando: 60 s sem falha.

## M3 Schema

- [ ] **T3.1** Copiar `schema/v1`, escrever `lock.json` e o verificador de hash _(depende de T0.4)_. Pronto quando: REQ-SCH-1.
- [ ] **T3.2** Gerador: modelo intermediário, com referências resolvidas e `allOf` achatado _(depende de T3.1)_. Pronto quando: Os 203 tipos classificados, nenhum sem regra.
- [ ] **T3.3** Emissão de structs, enums, `StrongId` e opcionais _(depende de T3.2)_. Pronto quando: Headers gerados compilam.
- [ ] **T3.4** Emissão de uniões discriminadas, `Unknown` e `ExtensibleEnum` _(depende de T3.3)_. Pronto quando: As 19 variantes de `SessionUpdate` presentes.
- [ ] **T3.5** Codecs gerados e anotações `x-deserialize-*` _(depende de T3.4, T1.3)_. Pronto quando: REQ-SCH-4 a 6.
- [ ] **T3.6** `methods.hpp` a partir de `meta.json` e `x-method` _(depende de T3.3)_. Pronto quando: 25 descritores, com direção e tipo corretos.
- [ ] **T3.7** Testes de round-trip gerados e fixtures escritas à mão _(depende de T3.5)_. Pronto quando: AT-10.
- [ ] **T3.8** Job `generate.py --check` _(depende de T3.5)_. Pronto quando: REQ-SCH-9.
- [ ] **T3.9** Alvo de fuzz do decoder de schema _(depende de T3.5)_. Pronto quando: 60 s sem falha.

## M4 Cliente

- [ ] **T4.1** `Connector` e `initialize`: negociação e capabilities por registro _(depende de T3.6, T2.4)_. Pronto quando: AT-13, parte de versão e capabilities.
- [ ] **T4.2** `Connection`: autenticação, ciclo de sessões e gates _(depende de T4.1)_. Pronto quando: AT-13, parte de gates de capability.
- [ ] **T4.3** `Session`, roteamento de updates e `PromptHandle` com um turno ativo _(depende de T4.2)_. Pronto quando: REQ-ACP-4, 5 e 7.
- [ ] **T4.4** `PermissionResponder` e cancelamento do v1 _(depende de T4.3)_. Pronto quando: REQ-ACP-6, 8 e 9 contra `scripted_peer`.
- [ ] **T4.5** Handlers de arquivo, terminal e elicitation _(depende de T4.1)_. Pronto quando: Repasse tipado testado; REQ-ACP-10.
- [ ] **T4.6** `SessionState` e reducer _(depende de T3.5)_. Pronto quando: AT-14.
- [ ] **T4.7** Helpers de conteúdo, `acp.hpp` e exemplo `minimal_client` _(depende de T4.3)_. Pronto quando: Exemplo compila e conversa com `scripted_peer`.

## M5 Agente

- [ ] **T5.1** `agent::Connector`, `Handlers` e guarda antes de `initialize` _(depende de T3.6, T2.4)_. Pronto quando: REQ-ACP-12 e 15; AT-13 completo.
- [ ] **T5.2** `PromptContext`: updates, pedido de permissão e cancelamento _(depende de T5.1)_. Pronto quando: REQ-ACP-13 e 14.
- [ ] **T5.3** Exemplo `echo_agent` e loopback completo _(depende de T5.2, T4.4)_. Pronto quando: AT-11 e AT-12.
- [ ] **T5.4** `scripted_peer`: sessões gravadas de um agente real, sanitizadas _(depende de T5.3)_. Pronto quando: AT-17.
- [ ] **T5.5** Job do `acp-tck` contra `echo_agent` _(depende de T5.3)_. Pronto quando: AT-16, com relatório anexado.

## M6 Qt

- [ ] **T6.1** Executor Qt e `ProcessTransport` _(depende de T2.4)_. Pronto quando: REQ-QT-2 a 4.
- [ ] **T6.2** Fachada `AgentClient` com sinais e objeto de contexto _(depende de T6.1, T4.4)_. Pronto quando: REQ-QT-5 e 6.
- [ ] **T6.3** `SessionModel` com coalescência _(depende de T6.2, T4.6)_. Pronto quando: AT-18.
- [ ] **T6.4** Exemplo `qt_chat` e opção de QCoro _(depende de T6.3)_. Pronto quando: Exemplo conversa com `echo_agent`.

## M7 Asio

- [ ] **T7.1** Executor por strand e `StreamTransport` _(depende de T2.4)_. Pronto quando: REQ-ASIO-2 e 4.
- [ ] **T7.2** Completion tokens para conexão e sessão _(depende de T7.1, T4.4)_. Pronto quando: AT-19.
- [ ] **T7.3** `ProcessTransport` com Boost.Process v2 _(depende de T7.1)_. Pronto quando: REQ-ASIO-5.

## M8 Versão 0.1

- [ ] **T8.1** Pacote por componentes e testes de pacote completos _(depende de M5)_. Pronto quando: AT-1 e AT-2.
- [ ] **T8.2** README, documentação da API pública e revisão dos exemplos _(depende de M5)_. Pronto quando: Exemplos do README compilam no CI.
- [ ] **T8.3** Fuzz prolongado e TSan nos adaptadores _(depende de M6, M7)_. Pronto quando: AT-15 e AT-20.
- [ ] **T8.4** Fechar a matriz de requisitos e testes, e marcar a versão _(depende de T8.1 a T8.3)_. Pronto quando: Todo REQ tem AT verde; tag `v0.1.0`.
