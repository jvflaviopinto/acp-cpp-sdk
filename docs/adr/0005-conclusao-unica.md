# ADR-0005: Conclusão única inclusive na destruição

- Status: aceita
- Data: 2026-11-30

## Contexto
Corrotinas e callbacks pendentes vazam ou ficam suspensos para sempre se a conexão for destruída sem concluí-los.

## Decisão
Toda `call` conclui exatamente uma vez, inclusive por `close()` ou destruição do `Peer` (REQ-LIFE-4).

## Consequências
Corrotinas suspensas sempre retomam. Callbacks não podem presumir que o objeto chamador ainda existe; capturam `weak_ptr` ou usam o contexto do adaptador Qt.

## Alternativas rejeitadas
Descartar callbacks no destrutor.
