# ADR-0012: PermissionResponder abandonado responde cancelled

- Status: aceita
- Data: 2026-11-30

## Contexto
Um pedido de permissão pode ficar sem resposta se a interface descartar o diálogo.

## Decisão
Abandonar um `PermissionResponder` responde `cancelled` (REQ-ACP-9).

## Consequências
Nada é autorizado por omissão, e o agente recebe um desfecho definido.

## Alternativas rejeitadas
Responder erro interno.
