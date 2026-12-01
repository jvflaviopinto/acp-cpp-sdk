# acp-cpp: instruções para o Claude

## O que é
SDK C++23 do Agent Client Protocol v1. A especificação é docs/rfc/0001-acp-cpp.md
e ela manda. Em dúvida, releia a seção que a tarefa cita antes de escrever código.

## Comandos
    cmake --preset dev && cmake --build --preset dev
    ctest --preset dev --output-on-failure
    cmake --preset asan && cmake --build --preset asan && ctest --preset asan
    cmake --preset tsan && cmake --build --preset tsan && ctest --preset tsan
    python3 tools/codegen/generate.py --check
    python3 tools/check_includes.py
    clang-format --dry-run --Werror $(git ls-files '*.hpp' '*.cpp' | grep -vE '^(include/acp/schema|src/schema)/')
    python3 tools/release/changelog.py check
    python3 tools/check_readme.py
    cmake --preset dev -DACP_BUILD_QT=ON -DACP_BUILD_ASIO=ON "-DVCPKG_MANIFEST_FEATURES=tests;asio"

Os presets usam Ninja e o toolchain do vcpkg em `$VCPKG_ROOT`. No Windows, rode de um
Developer PowerShell do Visual Studio. Se o caminho do perfil tiver acento, aponte `TEMP`,
`TMP`, `LOCALAPPDATA`, `HOME` e `XDG_CONFIG_HOME` para caminhos ASCII e defina
`VCPKG_KEEP_ENV_VARS=HOME;XDG_CONFIG_HOME`; o vcpkg e o git falham com o caminho acentuado.

## Fluxo por tarefa
1. Leia a tarefa em docs/TASKS.md e os requisitos REQ-* que ela cita na RFC.
2. Escreva primeiro os testes do critério de pronto e veja-os falhar.
3. Implemente o mínimo que os faz passar.
4. Rode dev e asan. Se tocou em adaptador, rode também tsan.
5. Faça o commit no formato `<tipo>(<área>): Tm.n <resumo>`.
6. Marque a tarefa em docs/TASKS.md. Não comece a próxima com teste vermelho.

Uma tarefa por pull request, com squash merge; o título do PR é o commit no main.
Fluxo de branches, changelog e versões: CONTRIBUTING.md.

## Regras
- Nunca edite arquivo gerado (include/acp/schema, src/schema). Mude o gerador
  ou tools/codegen/overrides.toml e regenere.
- Nenhuma biblioteca JSON em header público. Só src/core/json_impl.hpp a inclui.
- Nenhuma thread, sleep, relógio ou syscall em acp::rpc e acp::protocol.
- Callback do usuário nunca roda dentro de uma chamada do usuário: sempre
  pelo Executor.
- Use core::Callback, nunca std::move_only_function diretamente.
- Nome de método do protocolo só aparece em methods.hpp.
- Dependência nova exige ADR em docs/adr/.
- Não altere schema/ nem schema/lock.json sem RFC.
- Não enfraqueça nem remova um teste para fazê-lo passar.
- Nomes de TEST_CASE em ASCII (o ctest no Windows corrompe acentos no filtro).
- Se a RFC contradisser a especificação ACP fixada, pare, registre em
  "Questões em aberto" da RFC e pergunte.
- Se uma tarefa parecer exigir mudança em API marcada como normativa, pare
  e pergunte.

## Pronto significa
- Os testes da tarefa passam em dev e asan.
- Zero avisos de compilação e clang-format limpo.
- Toda API pública nova tem comentário de documentação.
- Nenhum TODO sem ID de tarefa.
