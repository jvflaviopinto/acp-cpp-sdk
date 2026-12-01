# ADR-0002: nlohmann/json é a biblioteca JSON, privada e isolada em json_impl.hpp

- Status: aceita
- Data: 2026-11-30

## Contexto
O núcleo precisa de um DOM JSON para envelopes e codecs, e a escolha não deve vazar para a API pública.

## Decisão
nlohmann/json 3.11 ou superior, linkada como `PRIVATE`. Só `src/core/json_impl.hpp` a inclui (REQ-BLD-4). Valores livres atravessam a API como `core::RawJson`.

## Consequências
A biblioteca pode ser trocada sem mudar a API. Desempenho de parsing não é o melhor possível. Proibido incluir a biblioteca JSON em header instalado.

## Alternativas rejeitadas
glaze, simdjson ou yyjson, que podem substituí-la depois sem mudar a API.
