# ADR-0006: Código gerado é versionado; o gerador é Python com biblioteca padrão

- Status: aceita
- Data: 2026-11-30

## Contexto
O schema ACP v1 tem 203 tipos; escrevê-los à mão é inviável e defasa. Exigir Python no build de quem consome a biblioteca é indesejável.

## Decisão
`tools/codegen/generate.py` (Python 3.11+, só biblioteca padrão) gera headers e codecs que são versionados. O CI regenera e falha se houver diferença (REQ-SCH-9).

## Consequências
Compilar uma release não exige Python nem rede. Diffs de schema ficam revisáveis. Proibido editar arquivo gerado.

## Alternativas rejeitadas
Gerar durante o build; escrever os tipos manualmente.
