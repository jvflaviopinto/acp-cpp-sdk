# ADR-0004: Toda conclusão é diferida pelo executor

- Status: aceita
- Data: 2026-11-30

## Contexto
Callbacks que rodam dentro da chamada que os registrou geram reentrância e dois caminhos de erro (retorno síncrono e callback).

## Decisão
Nenhum callback do usuário roda dentro de uma chamada do usuário ao SDK; toda conclusão, inclusive falha imediata de envio, passa pelo `Executor` (REQ-LIFE-3, padrão P5).

## Consequências
Um só caminho de erro e nenhuma reentrância. Custa uma ida ao executor mesmo em falhas locais.

## Alternativas rejeitadas
Erro síncrono no retorno somado a callback.
