# ADR-0007: Sem batch JSON-RPC

- Status: aceita
- Data: 2026-11-30

## Contexto
JSON-RPC 2.0 define batches, mas o ACP não os usa.

## Decisão
Um array no topo recebe uma única resposta `-32600` com `id` nulo (seção 5.3).

## Consequências
Núcleo mais simples e ordem de despacho trivial. Peers que mandam batch recebem erro.

## Alternativas rejeitadas
Suporte completo a batches.
