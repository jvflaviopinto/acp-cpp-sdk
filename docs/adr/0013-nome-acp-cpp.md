# ADR-0013: O projeto mantém o nome acp-cpp e o namespace acp::

- Status: aceita
- Data: 2026-11-30

## Contexto
Questão Q1 da RFC-0001: o nome `acp-cpp` já é usado pelo SDK comunitário dunkbing/acp-cpp, listado na documentação do ACP.

## Decisão
O projeto se chama `acp-cpp`, o pacote CMake é `acp` (`find_package(acp)`), os alvos são `acp::*` e o namespace C++ é `acp::`. O repositório é `acp-cpp-sdk`. Não é fork nem contribuição ao projeto existente.

## Consequências
Os dois projetos não devem ser instalados no mesmo prefixo, pois os headers `<acp/...>` podem colidir. Uma publicação futura em gerenciadores de pacotes pode exigir outro nome de port.

## Alternativas rejeitadas
Contribuir para dunkbing/acp-cpp, cuja arquitetura difere da RFC-0001; fork; renomear projeto e namespace.
