# ADR-0011: Um turno ativo por sessão, sem fila

- Status: aceita
- Data: 2026-11-30

## Contexto
Enfileirar prompts implicitamente esconde a ordem real em que o agente os recebe.

## Decisão
`prompt()` com turno ativo conclui com `invalid_state` (REQ-ACP-5).

## Consequências
A ordem fica explícita no host. Quem quiser fila a implementa acima do SDK.

## Alternativas rejeitadas
Enfileirar prompts no SDK.
