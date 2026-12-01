# ADR-0018: `Responder::dismiss()` conclui sem responder

- Status: aceita
- Data: 2026-12-01

## Contexto
O REQ-RPC-6 manda o `Responder` abandonado responder `-32603`. Protocolos sobre o `Peer`, como um
servidor MCP, recebem cancelamentos próprios (`notifications/cancelled`) e são proibidos de
enviar qualquer resposta depois deles. Hoje não há como concluir uma requisição sem escrever: o
`dismiss()` do `ResponderCore` só marca o token e deixa a requisição na tabela de em andamento,
o que prende o ID e conta no limite `max_inflight_requests`.

## Decisão
`Responder<R>::dismiss()` é uma forma explícita de conclusão: tira a requisição da tabela, não
escreve nada e registra um evento `ignored` no `Tracer`. Como qualquer conclusão, só a primeira
tem efeito. O abandono continua respondendo `-32603`; o marcador interno do `Peer` passa a se
chamar `release()`. O ID da requisição já era público em `Responder<R>::id()`.

## Consequências
O REQ-RPC-6 vale para o abandono, não para a conclusão explícita. Usar `dismiss()` numa
requisição ACP deixa o outro lado esperando para sempre; a documentação restringe o uso a
protocolos que proíbem a resposta.

## Alternativas rejeitadas
Responder `-32800` no abandono depois de um cancelamento, o que ainda escreve uma mensagem;
uma opção global do `Peer` que silencia abandonos, que esconderia esquecimentos.
