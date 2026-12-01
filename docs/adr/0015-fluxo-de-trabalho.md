# ADR-0015: Trunk-based simplificado, Conventional Commits, SemVer e Keep a Changelog

- Status: aceita
- Data: 2026-11-30

## Contexto
O projeto precisa de histórico legível, versões previsíveis e notas de versão sem trabalho manual repetido.

## Decisão
`main` é o tronco protegido; toda mudança entra por PR com squash, e o título do PR segue Conventional Commits 1.0.0. Versões seguem SemVer 2.0.0, o `CHANGELOG.md` segue Keep a Changelog 1.1.0 e uma tag anotada `vX.Y.Z` publica o GitHub Release. Detalhes em `CONTRIBUTING.md`.

## Consequências
O CI valida título do PR, changelog e tag. Proibido push direto no `main` e branches de longa duração.

## Alternativas rejeitadas
Git flow com `develop` e branches de release; changelog gerado só a partir dos commits.
