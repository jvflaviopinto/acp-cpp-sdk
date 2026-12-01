# Decisões registradas (ADR)

Modelo: [0000-template.md](0000-template.md). Só outra ADR ou RFC revoga uma decisão.

| ADR | Decisão | Status |
| --- | --- | --- |
| [ADR-0001](0001-nucleo-sem-io.md) | O núcleo não faz I/O; Executor e Transport são injetados | aceita |
| [ADR-0002](0002-nlohmann-json-privado.md) | nlohmann/json é a biblioteca JSON, privada e isolada em json_impl.hpp | aceita |
| [ADR-0003](0003-callbacks-move-only.md) | Callbacks move-only no núcleo; corrotinas só nos adaptadores | aceita |
| [ADR-0004](0004-conclusao-diferida.md) | Toda conclusão é diferida pelo executor | aceita |
| [ADR-0005](0005-conclusao-unica.md) | Conclusão única inclusive na destruição | aceita |
| [ADR-0006](0006-codigo-gerado-versionado.md) | Código gerado é versionado; o gerador é Python com biblioteca padrão | aceita |
| [ADR-0007](0007-sem-batch.md) | Sem batch JSON-RPC | aceita |
| [ADR-0008](0008-so-acp-v1.md) | Só o ACP v1 estável | aceita |
| [ADR-0009](0009-capability-por-registro.md) | Capabilities são calculadas a partir dos handlers registrados | aceita |
| [ADR-0010](0010-sem-processo-nativo.md) | Sem transporte nativo por processo no núcleo | aceita |
| [ADR-0011](0011-um-turno-por-sessao.md) | Um turno ativo por sessão, sem fila | aceita |
| [ADR-0012](0012-permissao-abandonada-cancela.md) | PermissionResponder abandonado responde cancelled | aceita |
| [ADR-0013](0013-nome-acp-cpp.md) | O projeto mantém o nome acp-cpp e o namespace acp:: | aceita |
| [ADR-0014](0014-bibliotecas-estaticas.md) | As bibliotecas são estáticas | aceita |
| [ADR-0015](0015-fluxo-de-trabalho.md) | Trunk-based simplificado, Conventional Commits, SemVer e Keep a Changelog | aceita |
| [ADR-0016](0016-compiladores-minimos.md) | Compiladores mínimos confirmados no CI | aceita |
| [ADR-0017](0017-awaitables-proprios.md) | O adaptador Qt usa awaitables próprios, sem depender de QCoro | aceita |
| [ADR-0018](0018-responder-dismiss.md) | `Responder::dismiss()` conclui sem responder | aceita |
