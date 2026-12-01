# ADR-0008: Só o ACP v1 estável

- Status: aceita
- Data: 2026-11-30

## Contexto
O v2 ainda é rascunho e muda a semântica de cancelamento.

## Decisão
A 0.1 implementa só o v1 no commit fixado em `schema/lock.json`; métodos instáveis ficam de fora.

## Consequências
Escopo fechado e testável. Suportar o v2 exigirá RFC; as regras do v1 ficam isoladas atrás da versão negociada.

## Alternativas rejeitadas
Suportar v1 e v2 desde o início.
