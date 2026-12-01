<!--
Título do PR = mensagem do commit de squash no main. Use Conventional Commits com o ID da tarefa:
  feat(rpc): T2.2 tabela de chamadas pendentes
Mudança incompatível: `!` depois do escopo e uma linha `BREAKING CHANGE:` abaixo.
-->

## Tarefa

T?.? — <!-- link ou nome da tarefa em docs/TASKS.md -->

## O que muda

## Requisitos e testes de aceite

<!-- REQ-* atendidos e AT-* que passam a cobrir. -->

## Checklist

- [ ] Uma tarefa só, com os testes no mesmo PR.
- [ ] Testes passam em `dev` e `asan` (e `tsan`, se tocou em adaptador).
- [ ] Zero avisos e `clang-format` limpo.
- [ ] API pública nova documentada com `///`.
- [ ] `CHANGELOG.md` atualizado em `[Unreleased]`, ou o PR não tem efeito para quem usa.
- [ ] Tarefa marcada em `docs/TASKS.md`.
