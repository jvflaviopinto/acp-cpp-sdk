# ADR-0003: Callbacks move-only no núcleo; corrotinas só nos adaptadores

- Status: aceita
- Data: 2026-11-30

## Contexto
C++23 não tem tipo de tarefa assíncrona padrão, e cada runtime (Qt, Asio) tem o seu modelo de espera.

## Decisão
O núcleo expõe `core::Callback<Sig>` (move-only). Adaptadores oferecem awaitables e completion tokens sobre esses callbacks.

## Consequências
O núcleo fica neutro quanto a runtime. `co_await` exige um adaptador. Proibido `std::future`/`std::promise` na API pública.

## Alternativas rejeitadas
`std::future`; tipo `Task` próprio no núcleo.
