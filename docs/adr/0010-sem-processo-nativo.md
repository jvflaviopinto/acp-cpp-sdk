# ADR-0010: Sem transporte nativo por processo no núcleo

- Status: aceita
- Data: 2026-11-30

## Contexto
Criar e supervisionar processos de forma portável é um projeto à parte, e Qt e Asio já resolvem.

## Decisão
O núcleo oferece só `StdioTransport` e `MemoryTransport`. Processos filhos ficam com `acp::qt::ProcessTransport` e `acp::asio::ProcessTransport`.

## Consequências
O núcleo não toca em `fork`, `posix_spawn` nem `CreateProcess`. Um host sem Qt nem Asio implementa o próprio `Transport`.

## Alternativas rejeitadas
`fork`, `posix_spawn` e `CreateProcess` próprios.
