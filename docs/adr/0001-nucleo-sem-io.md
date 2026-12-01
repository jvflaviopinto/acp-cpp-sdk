# ADR-0001: O núcleo não faz I/O; Executor e Transport são injetados

- Status: aceita
- Data: 2026-11-30

## Contexto
O SDK precisa integrar com laços de eventos diferentes (Qt, Asio, laço próprio do host) sem impor threads nem um runtime assíncrono.

## Decisão
`acp::rpc` e `acp::protocol` recebem bytes e chamadas e emitem frames e callbacks. O host ou um adaptador fornece o `Transport` (bytes) e o `Executor` (contexto serializado). O núcleo não cria threads, não bloqueia e não lê relógio (REQ-LIFE-8, padrão P1).

## Consequências
Testes do núcleo ficam determinísticos com `MemoryTransport` e `pump()`. Timeouts ficam fora do núcleo. Proibido: syscalls, `std::thread`, sleep e relógio em `acp::rpc` e `acp::protocol`.

## Alternativas rejeitadas
Transporte bloqueante com thread leitora; Asio dentro do núcleo.
