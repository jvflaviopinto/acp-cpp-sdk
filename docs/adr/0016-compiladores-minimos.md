# ADR-0016: Compiladores mínimos confirmados no CI

- Status: aceita
- Data: 2026-11-30

## Contexto
REQ-BLD-1 fixava GCC 13, Clang 17 e MSVC 19.38, com o mínimo de Apple Clang a confirmar (Q2).
No CI, Clang 17 e 18 com libstdc++ não expõem `std::expected`: a libstdc++ exige
`__cpp_concepts >= 202002L`, que o Clang só anuncia a partir da versão 19. `core::Result` depende
de `std::expected`.

## Decisão
Mínimos: GCC 13, Clang 19 (com libstdc++), Apple Clang 16 (Xcode 16.0) e MSVC 19.38. O CI cobre
GCC 13 e 14, Clang 19 e 20, Xcode 16.0 e o mais recente, e MSVC do VS 2022. Sanitizers e
clang-tidy usam Clang 19. `std::move_only_function` não é exigido: `core::Callback` cai no fallback
onde ele falta (REQ-CORE-2).

## Consequências
Ubuntu 24.04 atende com os pacotes `clang-19` do repositório oficial. Clang 17 e 18 só
funcionariam com libc++, combinação que o CI não cobre.

## Alternativas rejeitadas
Manter Clang 17 exigindo libc++ no Linux; substituir `std::expected` por implementação própria.
