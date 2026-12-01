# Matriz de requisitos e testes

T8.4: cada requisito da [RFC-0001](rfc/0001-acp-cpp.md) e o que o verifica. "CI" indica uma
verificação de pipeline; os demais são testes no `ctest`. Testes de aceite (AT) na seção 10.

## Testes de aceite

| AT | Onde | Job de CI |
| --- | --- | --- |
| AT-1 | `tests/package/rpc_only` | `package` |
| AT-2 | `tests/package/protocol` (falha se a lib JSON estiver no include) | `package` |
| AT-3 | `tests/unit/transport/line_framer_test.cpp` | `build`, `asan`, `tsan` |
| AT-4 | `tests/unit/rpc/envelope_test.cpp` | idem |
| AT-5 | `tests/unit/rpc/peer_call_test.cpp` | idem |
| AT-6 | `tests/unit/rpc/peer_lifecycle_test.cpp` (sob ASan no job `asan`) | `asan` |
| AT-7 | `tests/unit/rpc/peer_dispatch_test.cpp` | `build` |
| AT-8 | `tests/unit/rpc/peer_lifecycle_test.cpp` ("notification received before a response") | `build` |
| AT-9 | `tests/unit/rpc/peer_limits_test.cpp`, `peer_dispatch_test.cpp` (stray lines) | `build` |
| AT-10 | `tests/unit/schema/roundtrip_test.cpp` (gerado), `tolerance_test.cpp` (à mão) | `build` |
| AT-11 | `tests/integration/loopback_test.cpp` | `build` |
| AT-12 | `tests/integration/loopback_test.cpp`, `tests/unit/client/client_test.cpp`, `tests/unit/agent/agent_test.cpp` | `build` |
| AT-13 | `tests/unit/client/client_test.cpp`, `tests/unit/agent/agent_test.cpp` | `build` |
| AT-14 | `tests/unit/client/reducer_test.cpp` | `build` |
| AT-15 | `tests/fuzz/*` (60 s por PR; 10 min por noite em `fuzz.yml`) | `fuzz` |
| AT-16 | `acp-tck` v0.5.0 contra `echo_agent`, relatório anexado | `tck` (não bloqueia) |
| AT-17 | `tests/conformance/scripted_session_test.cpp` com `fixtures/agent_session.jsonl` | `build` |
| AT-18 | `adapters/qt/tests/*` (QProcess, encerramento, `QAbstractItemModelTester`) | `qt` |
| AT-19 | `adapters/asio/tests/asio_test.cpp` | `asio` |
| AT-20 | `tsan` com o adaptador Asio; a suíte Qt roda sem TSan (Qt dos binários oficiais não é instrumentado) | `tsan` |

## Requisitos

| Requisito | Verificação |
| --- | --- |
| REQ-CORE-1 | `[[nodiscard]]` em toda API com `Result`; `result_test.cpp`; clang-tidy |
| REQ-CORE-2 | `callback_test.cpp` compilado duas vezes (`acp_unit_core_fallback` com `ACP_FORCE_UNIQUE_FUNCTION`) |
| REQ-CORE-3 | `raw_json_test.cpp` |
| REQ-CORE-4 | `strong_id_test.cpp` |
| REQ-CORE-5 | `extensible_enum_test.cpp`, `tolerance_test.cpp` (enum aberto) |
| REQ-CORE-6 | `limits_test.cpp`, AT-9 |
| REQ-TRN-1, 2 | `memory_transport_test.cpp`; Qt e Asio usam conexões enfileiradas e handlers no strand |
| REQ-TRN-3 a 6 | AT-3; fuzz do framer |
| REQ-TRN-7 | `envelope_test.cpp` ("encoders emit one compact line") |
| REQ-TRN-8 | `peer_dispatch_test.cpp`, `peer_limits_test.cpp`, `integration/stdio_echo.cmake` |
| REQ-TRN-9 | `integration/stdio_echo` (processo de eco por pipe) |
| REQ-TRN-10 | `memory_transport_test.cpp` |
| REQ-RPC-1 | AT-11 (agente pede permissão durante um prompt pendente) |
| REQ-RPC-2 | Codecs de teste em `tests/support/peer_fixture.hpp` sem mudar o `Peer` |
| REQ-RPC-3 | `peer_call_test.cpp` (parâmetros temporários) |
| REQ-RPC-4 | `peer_call_test.cpp`, `peer_dispatch_test.cpp` ("notify sends a notification") |
| REQ-RPC-5 | `peer_dispatch_test.cpp` (`data.path` sem o valor) |
| REQ-RPC-6 | AT-7 |
| REQ-RPC-7 | `peer_dispatch_test.cpp` ("handler that throws") |
| REQ-RPC-8, 9 | `peer_cancel_test.cpp` |
| REQ-RPC-10, 11 | `peer_trace_test.cpp` |
| REQ-LIFE-1 | Serialização por executor; `SerialChecker` em debug; AT-20 |
| REQ-LIFE-2 | `src/rpc/serial_checker.hpp` (aborta em entrada concorrente em debug) |
| REQ-LIFE-3 | `peer_call_test.cpp` ("send failure completes through the executor"), `client_test.cpp` |
| REQ-LIFE-4 | AT-5 |
| REQ-LIFE-5 | `peer_call_test.cpp` (ordem crescente e `on_closed` por último), `peer_lifecycle_test.cpp` |
| REQ-LIFE-6 | AT-6 |
| REQ-LIFE-7 | AT-8 |
| REQ-LIFE-8 | `check_includes.py` e revisão: só `stdio_transport.cpp` faz I/O (ADR-0010) |
| REQ-ERR-1 | `peer_dispatch_test.cpp`, `tolerance_test.cpp` (mensagens sem valores) |
| REQ-ERR-2 | `peer_call_test.cpp` ("remote error preserves code") |
| REQ-ERR-3 | `acp/rpc/method.hpp` (`error_code`): só códigos JSON-RPC e ACP |
| REQ-SCH-1 | `generate.py` confere o sha256 de `schema/lock.json` |
| REQ-SCH-2 | `generate.py --check` (determinismo; cabeçalho `GERADO - NAO EDITAR`) |
| REQ-SCH-3 | `model.py` falha em tipo sem regra; os 203 tipos são classificados |
| REQ-SCH-4 a 6 | `tolerance_test.cpp` |
| REQ-SCH-7 | `roundtrip_test.cpp` |
| REQ-SCH-8 | `overrides.toml`; o gerador falha em entrada obsoleta |
| REQ-SCH-9 | job `generate --check` |
| REQ-ACP-1 | `client_test.cpp` (versão e versão não suportada) |
| REQ-ACP-2 | `client_test.cpp` ("capabilities derive from registered handlers") |
| REQ-ACP-3 | `client_test.cpp` ("missing capabilities ... zero bytes"), `agent_test.cpp` |
| REQ-ACP-4 | `client_test.cpp` (roteamento e `unrouted_update`), AT-17 |
| REQ-ACP-5, 7 | `client_test.cpp` ("one active turn"), `reducer_test.cpp` |
| REQ-ACP-6, 8, 9 | `client_test.cpp` (cancelamento e permissões), AT-12 |
| REQ-ACP-10 | Handlers do host respondem; `client_test.cpp` ("file handlers") |
| REQ-ACP-11 | `peer_trace_test.cpp` (`call_raw`, fallbacks); `Connection::peer()` |
| REQ-ACP-12 | `agent_test.cpp` ("requests before initialize") |
| REQ-ACP-13, 14 | `agent_test.cpp` (cancelamento e rejeição) |
| REQ-ACP-15 | `agent_test.cpp` ("agent capabilities derive") |
| REQ-ACP-16 a 21 | AT-14 |
| REQ-QT-1 a 7 | AT-18; REQ-QT-8: `coro_test.cpp` |
| REQ-ASIO-1 a 6 | AT-19; REQ-ASIO-5 no job `asio (linux-boost)` |
| REQ-BLD-1 | Matriz `build` (ADR-0016) |
| REQ-BLD-2 | `CMakePresets.json` |
| REQ-BLD-3 | `vcpkg.json` |
| REQ-BLD-4 | `check_includes.py`, AT-2 |
| REQ-BLD-5 | `package` (componentes rpc, protocol, asio) e `tests/package/qt` |
| REQ-BLD-6 | `ACP_WARNINGS_AS_ERRORS` em todos os jobs |
| REQ-BLD-7 | Fachadas sobre estado privado (`Peer`, conexões, sessões) |
| REQ-BLD-8 | `CONTRIBUTING.md`, `CHANGELOG.md` |
