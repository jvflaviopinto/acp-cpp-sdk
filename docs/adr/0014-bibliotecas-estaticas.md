# ADR-0014: As bibliotecas são estáticas

- Status: aceita
- Data: 2026-11-30

## Contexto
Bibliotecas compartilhadas no Windows exigem macros de exportação em toda a API, e a RFC não promete ABI estável (REQ-BLD-7). O consumidor principal é um aplicativo desktop orquestrador de agentes, distribuído como um executável com suas dependências.

## Decisão
`acp::rpc`, `acp::protocol` e os adaptadores são `STATIC`, independentemente de `BUILD_SHARED_LIBS`.

## Consequências
Sem macros de exportação e sem preocupação de ABI. O aplicativo linka só o que usa. Plugins em DLLs separadas que compartilhem um `Peer` não são suportados.

## Alternativas rejeitadas
Respeitar `BUILD_SHARED_LIBS` com `WINDOWS_EXPORT_ALL_SYMBOLS`; macros de exportação explícitas.
