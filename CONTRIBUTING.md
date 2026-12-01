# Como contribuir

Este documento descreve o fluxo de trabalho do repositório. As regras de código e o plano de
tarefas estão na [RFC-0001](docs/rfc/0001-acp-cpp.md), seções 12 e 13.

## Trunk-based development simplificado

- `main` é o tronco e está sempre liberável: compila, passa nos testes e no CI.
- Ninguém faz push direto em `main`. Toda mudança entra por pull request com squash merge, e o
  histórico do `main` é linear.
- Cada branch é curta: nasce do `main` atualizado, cobre **uma tarefa** da RFC e é apagada no
  merge. Se uma tarefa passar de alguns dias, divida-a; código incompleto entra desligado (por
  opção de CMake ou sem ser exportado), nunca em branch de longa duração.
- Não há branches `develop`, `release` ou de manutenção. Uma correção para uma versão antiga, se
  um dia for necessária, nasce da tag e ganha sua própria branch `hotfix/vX.Y.Z`.
- Mantenha a branch em dia com `git rebase origin/main` antes de pedir revisão.

### Nome de branch

`<tipo>/<tarefa>-<resumo-curto>`, com o mesmo tipo do título do PR:

```text
feat/t2.2-pending-calls
ci/t0.3-compiler-matrix
docs/readme-quickstart
```

## Conventional Commits

O padrão é o [Conventional Commits 1.0.0](https://www.conventionalcommits.org/pt-br/v1.0.0/).
Como o merge é por squash, o **título do PR vira a mensagem do commit no `main`**, e o CI o
valida. Commits intermediários da branch são livres, mas é bom já seguirem o padrão.

```text
<tipo>(<escopo>)!: <Tm.n> <resumo no imperativo, minúsculo, sem ponto final>

<corpo opcional: o porquê da mudança>

BREAKING CHANGE: <o que quebra e como migrar>
Refs: REQ-RPC-4, AT-5
```

| Tipo | Uso | Efeito na versão |
| --- | --- | --- |
| `feat` | Funcionalidade nova para quem usa o SDK | MINOR |
| `fix` | Correção de defeito | PATCH |
| `perf` | Melhoria de desempenho sem mudar a API | PATCH |
| `refactor` | Mudança interna sem efeito externo | nenhum |
| `test` | Testes | nenhum |
| `docs` | Documentação | nenhum |
| `build` | CMake, vcpkg, empacotamento | nenhum, salvo se mudar o pacote |
| `ci` | GitHub Actions | nenhum |
| `chore` | Manutenção, como preparar uma versão | nenhum |
| `style` | Formatação | nenhum |
| `revert` | Reverte um commit anterior | depende do revertido |

`!` depois do escopo, ou um rodapé `BREAKING CHANGE:`, marca mudança incompatível.

Escopos usuais seguem as áreas do código: `core`, `transport`, `rpc`, `schema`, `codegen`,
`client`, `agent`, `qt`, `asio`, `build`, `ci`, `release`. Quando o PR implementa uma tarefa,
o ID dela (`T2.2`) abre o resumo, como pede a seção 12 da RFC:

```text
feat(rpc): T2.2 tabela de chamadas pendentes
ci: T0.3 matriz de compiladores e sanitizers
```

## Pull requests

1. Uma tarefa por PR, com os testes no mesmo PR.
2. Preencha o modelo: tarefa, requisitos `REQ-*` atendidos e testes `AT-*` cobertos.
3. O CI precisa estar verde. As verificações obrigatórias incluem o título do PR e o changelog.
4. Toda conversa de revisão precisa estar resolvida antes do merge.
5. O merge é sempre **squash**, feito pelo mantenedor. A branch é apagada automaticamente.

## Changelog

O [CHANGELOG.md](CHANGELOG.md) segue o [Keep a Changelog 1.1.0](https://keepachangelog.com/pt-BR/1.1.0/)
e é escrito para quem usa o SDK, não como cópia do `git log`.

- Todo PR `feat`, `fix`, `perf`, `revert` ou com mudança incompatível acrescenta uma linha em
  `## [Unreleased]`, na seção certa: `Added`, `Changed`, `Deprecated`, `Removed`, `Fixed` ou
  `Security`. O CI cobra isso; o rótulo `skip-changelog` dispensa quando a mudança não tem efeito
  visível.
- Mudança incompatível vai em `Changed` ou `Removed`, começando por **BREAKING:**.
- `python3 tools/release/changelog.py check` valida o arquivo localmente.

## Versionamento

O projeto segue o [SemVer 2.0.0](https://semver.org/lang/pt-BR/spec/v2.0.0.html). A versão fica em
um só lugar, `project(acp VERSION X.Y.Z)` no `CMakeLists.txt`, e a tag é `vX.Y.Z`.

- Enquanto a versão for `0.y.z` (REQ-BLD-8), a API pode mudar entre versões menores: mudança
  incompatível ou `feat` sobe o MINOR, e `fix` ou `perf` sobe o PATCH. Sempre com nota no
  changelog.
- A partir de `1.0.0`: incompatível sobe MAJOR, `feat` sobe MINOR, `fix` e `perf` sobem PATCH.
- Pré-versões usam `-alpha.N`, `-beta.N` ou `-rc.N`, como `v0.1.0-rc.1`, e saem marcadas como
  pre-release no GitHub.

## Publicar uma versão

1. Crie a branch `chore/release-vX.Y.Z` a partir do `main` atualizado.
2. Mova as entradas de `[Unreleased]` para a nova versão e atualize os links:

   ```sh
   python3 tools/release/changelog.py release X.Y.Z
   ```

3. Atualize `project(acp VERSION X.Y.Z)` no `CMakeLists.txt`.
4. Abra o PR `chore(release): vX.Y.Z` e faça o merge depois do CI verde.
5. Crie a tag anotada no commit de merge e envie:

   ```sh
   git switch main && git pull --ff-only
   git tag -a vX.Y.Z -m "vX.Y.Z"
   git push origin vX.Y.Z
   ```

6. O workflow `Release` valida a tag (SemVer, tag anotada, commit do `main`, versão igual à do
   CMake), extrai as notas da versão no changelog e publica o GitHub Release.

Tags publicadas não são movidas nem apagadas. Uma versão com defeito é corrigida por outra
versão, e a antiga pode ser marcada como `[YANKED]` no changelog.
