# ADR-0009: Capabilities são calculadas a partir dos handlers registrados

- Status: aceita
- Data: 2026-11-30

## Contexto
Anunciar à mão uma capability sem o handler correspondente faz o peer chamar algo que não existe.

## Decisão
Handler presente equivale a capability anunciada, no cliente e no agente (REQ-ACP-2, REQ-ACP-15, padrão P10).

## Consequências
Impossível anunciar o que não está implementado. A política de autorização fica no handler (REQ-ACP-10).

## Alternativas rejeitadas
Capabilities declaradas à mão.
