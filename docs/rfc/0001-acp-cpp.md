# RFC-0001 — acp-cpp: SDK C++23 para o Agent Client Protocol

Nov 30, 2026 · @João Vitor Flávio Pinto

Esta RFC especifica o acp-cpp, um SDK C++23 para escrever clientes e agentes do Agent Client Protocol (ACP) v1, em duas partes utilizáveis separadamente: um núcleo JSON-RPC bidirecional sem I/O e uma camada ACP tipada, com Qt e Asio como integrações opcionais. Ela substitui a especificação revisada anterior, torna cada regra um requisito numerado e testável e traz o plano de tarefas para a implementação.

## 1. Como usar este documento

Quem implementa lê as seções 3 e 4, depois executa o plano da seção 13 em ordem, consultando as seções 5 a 9 conforme a tarefa. As seções 11 e 12 valem para todo o código.

- **Palavras normativas.** DEVE, NÃO DEVE, DEVERIA e PODE têm o sentido de MUST, MUST NOT, SHOULD e MAY da RFC 2119, atualizada pela RFC 8174.
- **Rastreabilidade.** Cada requisito tem um ID estável. Uma tarefa só fecha quando os testes de aceite dos requisitos que ela cita passam em todos os presets de CI.
- **Código.** Blocos marcados como *normativo* são contrato de API. Os demais são ilustrativos: nomes de parâmetros podem mudar, a semântica não.
- **Precedência.** Em conflito entre esta RFC e a especificação ACP na revisão fixada, vale a especificação ACP. O conflito vira questão em aberto, não uma decisão local silenciosa.

| Prefixo | Significado | Onde |
| --- | --- | --- |
| `REQ-CORE-n` | Tipos utilitários | Seção 5 |
| `REQ-TRN-n` | Transporte e framing | Seção 5 |
| `REQ-RPC-n` | Envelopes e Peer | Seção 5 |
| `REQ-LIFE-n` | Concorrência e ciclo de vida | Seção 6 |
| `REQ-ERR-n` | Erros | Seção 6 |
| `REQ-SCH-n` | Schema e codegen | Seção 7 |
| `REQ-ACP-n` | Semântica ACP | Seção 7 |
| `REQ-QT-n`, `REQ-ASIO-n` | Adaptadores | Seção 8 |
| `REQ-BLD-n` | Build e empacotamento | Seção 9 |
| `AT-n` | Teste de aceite | Seção 10 |
| `Tm.n` | Tarefa n do marco m | Seção 13 |
| `ADR-n` | Decisão registrada | Seção 14 |

## 2. O que mudou em relação à revisão anterior

A revisão anterior acerta a arquitetura, mas deixa decisões em aberto e omite três pontos do protocolo v1. Foram mantidos: as fronteiras entre targets, a sequência `initialize` → sessão → prompt, o reducer puro, o `Responder` e os critérios de aceite.

| Lacuna na revisão anterior | Correção nesta RFC | Seção |
| --- | --- | --- |
| Regras em prosa, sem IDs nem vínculo com testes | Requisitos numerados, cada um ligado a um teste de aceite e a uma tarefa | 1, 10, 13 |
| `$/cancel_request` ausente, embora seja estável no v1 | Cancelamento de requisição nos dois sentidos | 5.4 |
| "Contexto serializado" sem mecanismo; `std::stop_token` citado sem papel | Executor injetado e verificador de serialização em debug | 6 |
| Callback de `call` podia disparar dentro da própria `call` | Conclusão sempre diferida pelo executor | 6 |
| "O estado deve sobreviver à fachada" sem padrão | Estado compartilhado com guarda de despacho | 6, 11 |
| Política de tolerância "por tipo" indefinida | O gerador obedece às anotações `x-deserialize-*` do schema oficial | 7.1 |
| Biblioteca JSON, limites e perfil JSON-RPC em aberto | ADR-2, valores padrão e perfil fechado, sem batch | 5, 14 |
| `std::move_only_function` usado diretamente | Alias `core::Callback` com fallback por macro de feature | 5.1 |
| Sem regra para parâmetros inválidos, handler que falha e requisição antes de `initialize` | Tabela de respostas automáticas com os códigos do ACP | 6 |
| Um turno por sessão, `messageId` e estado local de cancelamento indefinidos | REQ-ACP-6 a 8 e regras do reducer | 7 |
| Nada sobre linhas que não são JSON vindas de agentes reais | Política configurável com teto de ocorrências | 5.2 |
| Interoperabilidade sem instrumento concreto | `acp-tck` contra o agente de exemplo e fixtures gravadas | 10 |
| Sem plano de execução nem convenções para quem implementa | Marcos e tarefas, `CLAUDE.md`, modelos de RFC e ADR | 12 a 14 |

## 3. Objetivos e não objetivos

A versão 0.1 implementa o ACP v1 estável conforme `schema/v1/schema.json` e `schema/v1/meta.json` do repositório oficial, no commit `927e318` (crate de schema 1.22.0, de 23/11/2026).

### Objetivos

1. **G1.** Cobrir os 25 métodos estáveis do v1 listados abaixo, nos papéis de cliente e de agente.
2. **G2.** Entregar um núcleo JSON-RPC reutilizável que não conhece ACP, para servir também a um hub MCP.
3. **G3.** Manter o núcleo sem I/O, sem threads e sem relógio.
4. **G4.** Oferecer API tipada, sem biblioteca JSON nos headers públicos.
5. **G5.** Integrar com Qt 6 e Asio por adaptadores opcionais e independentes entre si.

### Métodos cobertos

| Direção | Requisições | Notificações |
| --- | --- | --- |
| Cliente → agente | `initialize`, `authenticate`, `logout`, `session/new`, `session/load`, `session/list`, `session/resume`, `session/close`, `session/delete`, `session/set_mode`, `session/set_config_option`, `session/prompt` | `session/cancel` |
| Agente → cliente | `session/request_permission`, `fs/read_text_file`, `fs/write_text_file`, `terminal/create`, `terminal/output`, `terminal/wait_for_exit`, `terminal/kill`, `terminal/release`, `elicitation/create` | `session/update`, `elicitation/complete` |
| Ambas |  | `$/cancel_request` |

Todo agente DEVE suportar `initialize`, `session/new`, `session/prompt`, `session/cancel` e `session/update`. Os demais métodos dependem de capabilities.

### Não objetivos da 0.1

- Protocolo v2, que ainda é rascunho, e os métodos de `meta.unstable.json`.
- Transporte HTTP ou WebSocket, ainda em discussão no projeto ACP.
- Batch JSON-RPC.
- Transporte nativo por processo sem Qt nem Asio.
- Timeouts no núcleo: ele não tem relógio, e os adaptadores podem oferecê-los.
- Implementação de arquivos, terminal, sandbox ou política de permissões: o host fornece.
- Catálogo, instalação e descoberta de agentes.
- ABI estável e módulos C++.

## 4. Arquitetura

O caminho do header identifica o namespace, e o target identifica a unidade de dependência. `<acp/rpc/peer.hpp>` declara `acp::rpc::Peer` e pertence a `acp::rpc`; `<acp/schema/session.hpp>` declara tipos de `acp::schema` e pertence a `acp::protocol`.

| Target | Namespaces públicos | Responsabilidade | Depende de |
| --- | --- | --- | --- |
| `acp::rpc` | `acp::core`, `acp::transport`, `acp::rpc` | Tipos utilitários, transporte, framing, envelopes e correlação de chamadas. Não conhece métodos, sessões nem permissões ACP. | Biblioteca JSON, de forma privada |
| `acp::protocol` | `acp::schema`, `acp::client`, `acp::agent` | Tipos e codecs ACP, descritores de métodos, negociação, sessões e APIs por papel. | `acp::rpc` |
| `acp::qt` | `acp::qt` | Transporte por `QProcess`, executor, fachada com sinais e modelo de sessão. | `acp::protocol`, `Qt6::Core` |
| `acp::asio` | `acp::asio` | Executor por strand, transporte por stream e operações com completion tokens. | `acp::protocol`, Asio |

### Regras de dependência

1. Um adaptador NÃO DEVE depender de outro adaptador.
2. `acp::rpc` NÃO DEVE incluir nenhum header de `acp::schema`, `acp::client` ou `acp::agent`.
3. Nenhum header instalado DEVE incluir a biblioteca JSON.
4. Um target NÃO DEVE incluir headers de `src/` de outro target.
5. `tools/check_includes.py` verifica as regras 1 a 4 no CI.

### Árvore de diretórios

```text
acp-cpp/
├── CMakeLists.txt
├── CMakePresets.json
├── vcpkg.json
├── CLAUDE.md
├── .clang-format
├── .clang-tidy
├── cmake/
│   ├── AcpOptions.cmake
│   ├── AcpWarnings.cmake
│   ├── AcpSanitizers.cmake
│   └── acpConfig.cmake.in
├── docs/
│   ├── TASKS.md                   # espelho da seção 13, com caixas de marcação
│   ├── rfc/0000-template.md
│   ├── rfc/0001-acp-cpp.md        # este documento
│   └── adr/
├── schema/
│   ├── v1/schema.json
│   ├── v1/meta.json
│   └── lock.json                  # repositório, commit, versão e sha256
├── tools/
│   ├── codegen/
│   │   ├── generate.py
│   │   ├── model.py               # schema -> modelo intermediário
│   │   ├── emit_cpp.py            # modelo -> headers e fontes
│   │   └── overrides.toml
│   └── check_includes.py
├── include/acp/
│   ├── acp.hpp                    # protocolo completo, sem Qt nem Asio
│   ├── core/
│   │   ├── result.hpp             # Result, Error, ErrorKind
│   │   ├── callback.hpp           # Callback, Executor
│   │   ├── raw_json.hpp
│   │   ├── strong_id.hpp
│   │   ├── extensible_enum.hpp
│   │   └── limits.hpp
│   ├── transport/
│   │   ├── transport.hpp          # Transport, TransportEvents
│   │   ├── line_framer.hpp
│   │   ├── memory_transport.hpp
│   │   └── stdio_transport.hpp    # inclui run_blocking
│   ├── rpc/
│   │   ├── request_id.hpp
│   │   ├── method.hpp             # Method, Notification
│   │   ├── codec.hpp              # Codec<T>
│   │   ├── peer.hpp
│   │   ├── responder.hpp
│   │   ├── call_handle.hpp
│   │   └── tracer.hpp
│   ├── schema/                    # gerado
│   │   ├── ids.hpp
│   │   ├── methods.hpp
│   │   └── *.hpp                  # um header por grupo de tipos
│   ├── client/
│   │   ├── handlers.hpp
│   │   ├── connector.hpp
│   │   ├── connection.hpp
│   │   ├── session.hpp            # Session, PromptHandle
│   │   ├── session_state.hpp
│   │   └── reducer.hpp
│   └── agent/
│       ├── handlers.hpp
│       ├── connector.hpp
│       ├── connection.hpp
│       └── prompt_context.hpp
├── src/
│   ├── core/                      # json_impl.hpp é o único arquivo que inclui a lib JSON
│   ├── transport/
│   ├── rpc/
│   ├── schema/                    # codecs gerados
│   ├── client/
│   └── agent/
├── adapters/
│   ├── qt/{CMakeLists.txt, include/acp/qt/, src/}
│   └── asio/{CMakeLists.txt, include/acp/asio/, src/}
├── examples/{minimal_client, echo_agent, qt_chat}/
└── tests/
    ├── unit/{core, transport, rpc, schema, client, agent}/
    ├── integration/               # cliente e agente em loopback
    ├── conformance/fixtures/      # .jsonl escritos à mão ou gravados
    ├── fuzz/
    ├── package/                   # projetos externos com find_package
    └── support/                   # scripted_peer, executor de teste
```

Um diretório novo só se justifica quando representa uma fronteira pública, de dependência ou de teste. Todo header público DEVE ser autocontido.

## 5. Núcleo RPC

O núcleo é passivo: recebe bytes e chamadas, emite frames e callbacks, e nunca faz I/O, cria threads ou lê o relógio.

### 5.1 Tipos utilitários

```cpp
// Normativo
namespace acp::core {

enum class ErrorKind {
    transport, invalid_message, closed, remote,
    cancelled, limit_exceeded, invalid_state, unsupported
};

struct Error {
    ErrorKind kind;
    std::string message;
    std::optional<std::int64_t> code;   // só em erro RPC remoto
    std::optional<RawJson> data;        // só em erro RPC remoto
};

template <class T>
using Result = std::expected<T, Error>;

#if defined(__cpp_lib_move_only_function)
template <class Sig> using Callback = std::move_only_function<Sig>;
#else
template <class Sig> using Callback = detail::UniqueFunction<Sig>;
#endif

// Enfileira uma tarefa no contexto serializado. DEVE ser FIFO.
using Executor = Callback<void(Callback<void()>)>;

} // namespace acp::core
```

| ID | Requisito |
| --- | --- |
| REQ-CORE-1 | Toda função pública que devolve `Result` DEVE ser `[[nodiscard]]`. O SDK NÃO DEVE lançar exceções para sinalizar erro de transporte, protocolo ou uso. |
| REQ-CORE-2 | O código do SDK DEVE usar `core::Callback` e NÃO DEVE citar `std::move_only_function`. O fallback DEVE ter a mesma semântica: move-only, invocável várias vezes e testável quanto a vazio. |
| REQ-CORE-3 | `RawJson` DEVE guardar um valor JSON validado, em UTF-8 compacto, dono dos próprios dados. Expõe `parse(std::string_view)` e `text()`. Preserva o valor, não a formatação. |
| REQ-CORE-4 | `StrongId<Tag>` DEVE ter construtor explícito, comparação, hash e `value()`. NÃO DEVE haver conversão implícita entre tags. |
| REQ-CORE-5 | `ExtensibleEnum<E>` DEVE representar um valor conhecido ou a string original desconhecida. Só é usado onde o schema declara uma alternativa aberta. |
| REQ-CORE-6 | `Limits` DEVE ser configurável por conexão, com os padrões abaixo. Estourar um limite DEVE produzir `limit_exceeded`, nunca descarte silencioso. |

| Limite | Padrão | Ao estourar |
| --- | --- | --- |
| `max_frame_bytes` | 32 MiB | Fecha a conexão |
| `max_outbound_queue_bytes` | 64 MiB | `call` e `notify` falham localmente |
| `max_pending_calls` | 4.096 | `call` falha localmente |
| `max_inflight_requests` | 1.024 | Responde `-32603` |
| `max_json_depth` | 128 | Mensagem inválida |
| `max_stray_lines` | 64 | Fecha a conexão |

### 5.2 Transporte e framing

```cpp
// Normativo
namespace acp::transport {

class TransportEvents {                 // implementado pelo Peer
public:
    virtual void on_bytes(std::span<const std::byte> chunk) = 0;
    virtual void on_eof() = 0;
    virtual void on_error(core::Error error) = 0;
protected:
    ~TransportEvents() = default;
};

class Transport {                       // implementado pelo host ou adaptador
public:
    virtual ~Transport() = default;
    virtual void start(TransportEvents& events) = 0;
    [[nodiscard]] virtual core::Result<void> write(std::string frame) = 0;
    [[nodiscard]] virtual std::size_t queued_bytes() const noexcept = 0;
    virtual void close() noexcept = 0;
};

class LineFramer {
public:
    explicit LineFramer(std::size_t max_frame_bytes);
    [[nodiscard]] core::Result<void> feed(std::span<const std::byte> chunk,
                                          std::vector<std::string>& frames_out);
    [[nodiscard]] core::Result<void> finish();   // chamado no EOF
};

} // namespace acp::transport
```

| ID | Requisito |
| --- | --- |
| REQ-TRN-1 | `Transport` DEVE entregar e enviar bytes em ordem, sem interpretá-los. `write` NÃO DEVE bloquear: aceita o frame inteiro ou devolve erro. |
| REQ-TRN-2 | Os eventos de `TransportEvents` DEVEM ocorrer no contexto serializado e NÃO DEVEM ocorrer de dentro de `start`, `write` ou `close`. Depois de `close()`, nenhum evento. |
| REQ-TRN-3 | `LineFramer` NÃO DEVE fazer I/O. DEVE aceitar uma mensagem dividida em várias leituras e várias mensagens numa leitura, remover o `\r` final e ignorar linhas vazias. |
| REQ-TRN-4 | A busca pelo delimitador DEVE ser incremental: o custo total é linear no número de bytes recebidos. |
| REQ-TRN-5 | O limite de frame DEVE ser aplicado antes de acumular a linha inteira. Ao estourar, a conexão fecha; não há ressincronização. |
| REQ-TRN-6 | EOF com fragmento incompleto DEVE ser reportado como `invalid_message` antes do fechamento. |
| REQ-TRN-7 | O encoder DEVE emitir uma mensagem por linha, em JSON compacto UTF-8 terminado por `\n`, sem `\n` embutido. |
| REQ-TRN-8 | Linha que não é JSON segue `StrayLinePolicy`: `reply_parse_error` responde `-32700` com `id` nulo e continua; `ignore` só reporta ao `Tracer` e continua. As duas contam para `max_stray_lines`. Padrão: `reply_parse_error` no agente, `ignore` no cliente. |
| REQ-TRN-9 | `StdioTransport` DEVE usar stdin e stdout em modo binário e NÃO DEVE escrever em stdout nada além de mensagens. `run_blocking` lê stdin na thread chamadora e serve a agentes simples; handlers longos atrasam a leitura. |
| REQ-TRN-10 | `MemoryTransport::make_pair()` DEVE entregar bytes só quando o teste chama `pump()`. Não cria threads. |

O ACP proíbe o agente de escrever em stdout algo que não seja mensagem, mas agentes reais o fazem. Por isso o cliente tolera por padrão.

### 5.3 Perfil JSON-RPC

| Caso | Comportamento |
| --- | --- |
| Versão | `"jsonrpc": "2.0"` é obrigatório. |
| IDs aceitos | Inteiro de 64 bits ou string. `"7"` e `7` são IDs distintos. Número fracionário ou fora da faixa torna o envelope inválido. |
| `id` nulo | Aceito só em resposta de erro. Vai ao `Tracer`, nunca a uma chamada pendente. O SDK gera inteiros crescentes a partir de 1. |
| Classificação | `method` com `id` é requisição; `method` sem `id` é notificação; `id` com exatamente um entre `result` e `error` é resposta. O resto é inválido e recebe `-32600`. |
| `params` | Sempre emitido como objeto. Na leitura, ausente equivale a `{}`; array é rejeitado com `-32602`. |
| Batch | Não suportado. Um array no topo recebe uma única resposta `-32600` com `id` nulo. |
| Resposta com ID desconhecido | Descartada e reportada ao `Tracer`. |
| Método desconhecido | Requisição recebe `-32601`; notificação é ignorada. |
| Códigos de erro | O SDK emite só os códigos definidos pelo JSON-RPC e pelo ACP. |

### 5.4 Peer

```cpp
// Normativo
namespace acp::rpc {

template <class P, class R> struct Method       { std::string_view name; };
template <class P>          struct Notification { std::string_view name; };

template <class T> struct Codec;        // declarado em header, definido em .cpp

struct RpcError {
    std::int64_t code;
    std::string message;
    std::optional<core::RawJson> data;
};

class CallHandle {                      // move-only; destruir não cancela
public:
    void cancel();                      // envia $/cancel_request; a resposta ainda conclui
    void abandon();                     // conclui já com ErrorKind::cancelled
};

template <class R>
class Responder {                       // move-only
public:
    void resolve(const R& result);
    void reject(RpcError error);
    [[nodiscard]] bool cancel_requested() const noexcept;
    void on_cancel(core::Callback<void()> fn);
};

class Peer {
public:
    Peer(std::unique_ptr<transport::Transport> transport, PeerOptions options);
    void start();

    template <class P, class R>
    CallHandle call(Method<P, R> method, const P& params,
                    core::Callback<void(core::Result<R>)> done);

    template <class P>
    [[nodiscard]] core::Result<void> notify(Notification<P> notification, const P& params);

    template <class P, class R>
    void on_request(Method<P, R> method, core::Callback<void(P, Responder<R>)> handler);

    template <class P>
    void on_notification(Notification<P> notification, core::Callback<void(P)> handler);

    void on_closed(core::Callback<void(core::Error)> handler);
    void close() noexcept;
    [[nodiscard]] bool is_open() const noexcept;
};

} // namespace acp::rpc
```

`PeerOptions` carrega `executor`, `limits`, `stray_line_policy` e `tracer`.

| ID | Requisito |
| --- | --- |
| REQ-RPC-1 | O `Peer` DEVE ser bidirecional: atende requisições recebidas enquanto tem chamadas pendentes. |
| REQ-RPC-2 | `Method` e `Notification` DEVEM ser o único ponto de tipagem. Tipos próprios aderem especializando `Codec<T>`, sem modificar o `Peer`. |
| REQ-RPC-3 | `call` e `notify` DEVEM copiar nome e parâmetros antes de retornar. O `Peer` NÃO DEVE reter referências a eles. |
| REQ-RPC-4 | `call` DEVE reportar pelo mesmo callback a falha local e a resposta remota. `notify` reporta só se a mensagem entrou na fila; sucesso local não comprova entrega. |
| REQ-RPC-5 | Requisição recebida cujos parâmetros não decodificam DEVE receber `-32602` com o caminho do campo em `data.path`, sem o valor. |
| REQ-RPC-6 | `Responder`: só a primeira conclusão tem efeito. Abandonado com a conexão aberta, responde `-32603`. Com a conexão fechada, não escreve. O destrutor NÃO DEVE lançar. |
| REQ-RPC-7 | Handlers e callbacks NÃO DEVERIAM lançar. Se lançarem, o `Peer` DEVE capturar na fronteira, responder `-32603` se houver requisição sem resposta, reportar ao `Tracer` e continuar. |
| REQ-RPC-8 | `CallHandle::cancel()` DEVE enviar `$/cancel_request` com o `requestId` e manter a chamada pendente até a resposta. Erro remoto `-32800` conclui com `ErrorKind::cancelled` e o código preservado. |
| REQ-RPC-9 | `$/cancel_request` recebido para uma requisição em andamento DEVE sinalizar o `Responder` correspondente; o handler decide a resposta. Para ID desconhecido ou já respondido, é ignorado. |
| REQ-RPC-10 | O `Peer` DEVE oferecer variantes não tipadas (`call_raw`, `notify_raw` e um handler de fallback) para métodos de extensão, cujo nome começa por `_`. |
| REQ-RPC-11 | `Tracer` é opcional e passivo. Recebe direção, tipo, método, ID, tamanho e número de sequência. Conteúdo só com opção explícita. Uma falha do `Tracer` NÃO DEVE alterar o fluxo. |

## 6. Concorrência, ciclo de vida e erros

Todas as operações de uma conexão acontecem num único contexto serializado, definido pelo `Executor` de `PeerOptions`, e nenhum callback do usuário roda dentro de uma chamada do usuário.

### 6.1 Contexto serializado e ciclo de vida

| ID | Requisito |
| --- | --- |
| REQ-LIFE-1 | Todas as chamadas a `Peer`, `CallHandle`, `Responder`, conexões e sessões, e todos os eventos de transporte, DEVEM ocorrer no contexto serializado. Não precisa ser sempre a mesma thread. Um evento externo, como um clique na GUI ou um timer, DEVE ser encaminhado ao contexto pelo adaptador. |
| REQ-LIFE-2 | Em builds de debug, um `SerialChecker` DEVE detectar entrada concorrente e abortar com mensagem clara. |
| REQ-LIFE-3 | Nenhum callback do usuário DEVE ser invocado de dentro de uma chamada do usuário ao SDK. Toda conclusão passa pelo executor, inclusive a falha imediata de envio. |
| REQ-LIFE-4 | Toda `call` DEVE concluir exatamente uma vez: por resposta, erro remoto, falha de envio, `abandon()`, EOF, `close()` ou destruição do `Peer`. A entrada sai da tabela de pendentes antes de o callback rodar. Resposta atrasada ou duplicada não dispara novo callback. |
| REQ-LIFE-5 | `close()` DEVE ser idempotente: fecha o transporte, invalida os responders, conclui as chamadas pendentes com `closed` em ordem crescente de ID e dispara `on_closed` uma única vez, por último. |
| REQ-LIFE-6 | Um callback PODE fechar ou destruir o `Peer`, a conexão ou a sessão. Destruir a fachada equivale a `close()`. |
| REQ-LIFE-7 | O despacho DEVE preservar a ordem de chegada. Uma notificação recebida antes de uma resposta é entregue antes do callback dessa resposta. |
| REQ-LIFE-8 | O núcleo NÃO DEVE criar threads, dormir, bloquear nem ler o relógio. |

**Mecanismo de REQ-LIFE-6.** `Peer` é uma fachada sobre `std::shared_ptr<State>`. Tarefas enfileiradas e handles guardam `std::weak_ptr<State>`. O laço de despacho segura um `shared_ptr` local enquanto roda código do usuário. O estado sobrevive ao despacho em curso sem manter a conexão aberta.

**Consequência para quem usa.** Como a conclusão vale também na destruição, um callback NÃO DEVE presumir que o objeto que fez a chamada ainda existe. Capture `weak_ptr` ou use o objeto de contexto do adaptador Qt.

### 6.2 Erros locais

| `ErrorKind` | Quando ocorre |
| --- | --- |
| `transport` | O transporte reportou falha de leitura ou escrita. |
| `invalid_message` | Envelope inválido, resultado que não decodifica ou EOF com fragmento. |
| `closed` | Conexão fechada localmente ou EOF limpo. |
| `remote` | O peer respondeu com erro. `code`, `message` e `data` são preservados. |
| `cancelled` | `abandon()`, ou erro remoto `-32800`. |
| `limit_exceeded` | Frame, fila de saída ou número de chamadas pendentes. |
| `invalid_state` | Uso fora de ordem, como `prompt` com turno ativo ou `call` antes de `start`. |
| `unsupported` | Capability ausente ou versão de protocolo não suportada. |

### 6.3 Respostas automáticas a mensagens recebidas

| Situação | Código | Detalhe |
| --- | --- | --- |
| Linha que não é JSON, com política `reply_parse_error` | `-32700` | `id` nulo |
| Envelope inválido ou batch | `-32600` | `id` do envelope, se legível |
| Agente recebe requisição diferente de `initialize` antes da inicialização | `-32600` |  |
| Método sem handler ou capability não anunciada | `-32601` |  |
| Parâmetros não decodificam | `-32602` | `data.path` |
| Handler lança ou abandona o `Responder` | `-32603` |  |
| Excesso de requisições em andamento | `-32603` | `data.reason` igual a `overloaded` |
| Agente recebe ID de sessão desconhecido | `-32002` | `data.sessionId` |
| Handler conclui por cancelamento sem resultado próprio | `-32800` |  |

| ID | Requisito |
| --- | --- |
| REQ-ERR-1 | Mensagens e `data` gerados automaticamente NÃO DEVEM conter conteúdo do usuário, como prompts, arquivos ou argumentos de ferramentas. Só informação estrutural. |
| REQ-ERR-2 | Código de erro desconhecido recebido DEVE ser tratado como falha `remote` genérica, com o código preservado. |
| REQ-ERR-3 | O SDK NÃO DEVE criar códigos nas faixas reservadas, de `-32768` a `-32000` e de `-32899` a `-32800`. |

## 7. Camada ACP

A camada ACP é gerada do schema oficial e acrescenta o que o schema não diz: negociação, roteamento de sessões, regras de turno e o cancelamento do v1.

### 7.1 Schema e geração de código

| ID | Requisito |
| --- | --- |
| REQ-SCH-1 | A fonte DEVE ser `schema/v1/schema.json` e `schema/v1/meta.json` no commit fixado. `schema/lock.json` registra repositório, commit, versão do crate e sha256 de cada arquivo. Trocar o pin exige RFC. |
| REQ-SCH-2 | O gerador DEVE rodar com Python 3.11 ou superior, só com a biblioteca padrão. A saída DEVE ser determinística, sem datas, e versionada com o cabeçalho `// GERADO - NAO EDITAR`. |
| REQ-SCH-3 | O gerador DEVE classificar todos os 203 tipos de `$defs`. Um tipo que não se encaixe em nenhuma regra do mapeamento faz a geração falhar. |
| REQ-SCH-4 | Campos desconhecidos na raiz de um tipo DEVEM ser ignorados na leitura e não reemitidos. `_meta` DEVE ser preservado como `RawJson` onde o schema o define. |
| REQ-SCH-5 | O decoder DEVE validar tipos, campos obrigatórios, discriminadores e faixas inteiras. O erro traz o caminho do campo, como `/update/toolCallId`, sem o valor. |
| REQ-SCH-6 | O encoder DEVE omitir opcionais vazios e NÃO DEVE emitir `null` onde o schema não o admite. |
| REQ-SCH-7 | Para todo tipo gerado, `decode(encode(x))` DEVE ser igual a `x`. |
| REQ-SCH-8 | `overrides.toml` é o único lugar para exceções: nomes C++ que colidem com palavras reservadas, uniões que ganham alternativa `Unknown` e tipos excluídos. |
| REQ-SCH-9 | O CI DEVE regenerar e falhar se houver diferença em relação ao que está versionado. |

| Construção no schema | C++ gerado |
| --- | --- |
| Objeto com `properties` | Struct agregada, campos em `snake_case`, nome de fio conforme o schema |
| Campo fora de `required` ou que admite `null` | `std::optional<T>` |
| `oneOf` com `discriminator` | `std::variant` de structs, com alternativa `Unknown` (tag e `RawJson`) quando listada em `overrides.toml` |
| `oneOf` de strings `const` | `enum class`; se o schema tiver alternativa aberta, `ExtensibleEnum<E>` |
| String nomeada, como `SessionId` | `StrongId<Tag>` |
| Inteiro com `format` | Inteiro da largura correspondente, com faixa validada |
| Objeto livre, como `_meta` e `rawInput` | `RawJson` |
| `x-method`, `x-side` e `meta.json` | Descritores em `methods.hpp`, agrupados por papel |
| `x-deserialize-default-on-error` | Falha no campo vira valor padrão e gera evento no `Tracer` |
| `x-deserialize-skip-invalid-items` | Item inválido é descartado e gera evento no `Tracer` |
| `x-deserialize-default-on-null` | `null` equivale a ausente |

As anotações `x-deserialize-*` são a política de tolerância do próprio protocolo. Fora dos campos anotados, erro de decodificação é erro. Na 0.1, ganham alternativa `Unknown` as uniões `SessionUpdate`, `ContentBlock` e `ToolCallContent`.

### 7.2 Cliente

```cpp
// Normativo quanto à sequência de tipos; nomes de parâmetros são ilustrativos
namespace acp::client {

struct Handlers {                       // handler presente = capability anunciada
    core::Callback<void(schema::RequestPermissionRequest, PermissionResponder)> request_permission;
    core::Callback<void(schema::ReadTextFileRequest,
                        rpc::Responder<schema::ReadTextFileResponse>)> read_text_file;
    core::Callback<void(schema::WriteTextFileRequest,
                        rpc::Responder<schema::WriteTextFileResponse>)> write_text_file;
    // terminal_* e elicitation_* seguem o mesmo padrão
    core::Callback<void(schema::SessionNotification)> unrouted_update;
};

class Connector {                       // ainda não inicializado
public:
    Connector(std::unique_ptr<transport::Transport> transport, Handlers handlers, Options options);
    void initialize(schema::Implementation client_info,
                    core::Callback<void(core::Result<Connection>)> done);
};

class Connection {                      // inicializado
public:
    [[nodiscard]] const schema::AgentCapabilities& agent_capabilities() const noexcept;
    [[nodiscard]] schema::ProtocolVersion protocol_version() const noexcept;
    void authenticate(schema::AuthMethodId method, core::Callback<void(core::Result<void>)> done);
    void new_session(schema::NewSessionRequest request,
                     core::Callback<void(core::Result<Session>)> done);
    void close() noexcept;
};

class Session {                         // handle local; destruir não fecha a sessão remota
public:
    [[nodiscard]] const schema::SessionId& id() const noexcept;
    [[nodiscard]] const SessionState& state() const noexcept;
    void on_update(core::Callback<void(const schema::SessionUpdate&, const SessionState&)> fn);
    PromptHandle prompt(std::vector<schema::ContentBlock> content,
                        core::Callback<void(core::Result<schema::PromptResponse>)> done);
};

class PromptHandle {                    // associado a um único turno
public:
    void cancel();
    [[nodiscard]] bool active() const noexcept;
};

class PermissionResponder {             // move-only; abandonar equivale a cancel()
public:
    void select(schema::PermissionOptionId option);
    void cancel();
    void on_cancel(core::Callback<void()> fn);
};

} // namespace acp::client
```

| ID | Requisito |
| --- | --- |
| REQ-ACP-1 | `initialize` DEVE enviar a maior versão suportada, hoje 1. Se o agente responder com versão não suportada, a conexão fecha e o callback recebe `unsupported`. A conexão guarda versão, capabilities, métodos de autenticação e `agentInfo`. |
| REQ-ACP-2 | As capabilities anunciadas pelo cliente DEVEM derivar dos handlers registrados: `fs.readTextFile` é verdadeiro se, e só se, `read_text_file` existir. Capability omitida pelo peer conta como não suportada. |
| REQ-ACP-3 | Método ou conteúdo que dependa de capability não anunciada pelo agente DEVE concluir com `unsupported` sem enviar bytes. Vale para `session/load`, `list`, `resume`, `close`, `delete`, `logout`, blocos de imagem, áudio e recurso embutido, e servidores MCP por HTTP ou SSE. |
| REQ-ACP-4 | Updates DEVEM ser roteados por `sessionId`. Update de sessão que o cliente não criou, como a de um subagente, vai a `unrouted_update` e nunca é erro fatal. |
| REQ-ACP-5 | Cada sessão admite um turno ativo. `prompt()` com turno ativo conclui com `invalid_state`. Não há fila implícita. |
| REQ-ACP-6 | `PromptHandle::cancel()` é idempotente e, no v1: envia `session/cancel`; conclui toda permissão pendente da sessão com `cancelled`; marca no estado local as tool calls não finalizadas como canceladas. NÃO conclui o callback do prompt: o desfecho é a resposta do agente, salvo falha ou fechamento. |
| REQ-ACP-7 | Um `PromptHandle` de turno encerrado NÃO DEVE afetar um turno posterior. A sessão guarda um número de geração por turno. |
| REQ-ACP-8 | Updates recebidos depois de `cancel()` DEVEM continuar sendo aplicados. Um update que chegue depois da resposta do prompt é aplicado e reportado ao `Tracer`. |
| REQ-ACP-9 | `PermissionResponder` abandonado DEVE responder `cancelled`, não erro. `$/cancel_request` recebido para uma permissão ou elicitation pendente DEVE disparar `on_cancel`, para a interface fechar o diálogo. |
| REQ-ACP-10 | Anunciar uma capability não autoriza a operação. Os handlers de arquivo e terminal são do host, que aplica sua própria política. |
| REQ-ACP-11 | Extensões usam métodos iniciados por `_` pela API não tipada e dados em `_meta`. O SDK NÃO DEVE acrescentar campos na raiz de tipos do protocolo. |

### 7.3 Agente

`acp::agent` espelha o cliente: `Connector` recebe `Handlers` com um callback por método, e o handler de prompt recebe um `PromptContext`.

| ID | Requisito |
| --- | --- |
| REQ-ACP-12 | Antes de `initialize` concluir, toda outra requisição DEVE receber `-32600` sem chegar ao handler. |
| REQ-ACP-13 | `PromptContext` oferece `update(...)`, `request_permission(...)`, `cancelled()` e `on_cancel(...)`. Ao receber `session/cancel`, o SDK marca o contexto da sessão. |
| REQ-ACP-14 | Se o handler de prompt rejeitar com erro depois de o cancelamento ter sido sinalizado, o SDK DEVE responder com `stopReason` igual a `cancelled`, não com o erro. |
| REQ-ACP-15 | As capabilities do agente derivam dos handlers registrados, como no cliente. |

### 7.4 Estado e reducer

```cpp
// Normativo
[[nodiscard]] SessionState apply(SessionState state, const schema::SessionUpdate& update);
[[nodiscard]] SessionState apply(SessionState state, const LocalEvent& event);
```

`LocalEvent` cobre o que não vem do fio: turno iniciado, cancelamento pedido e turno encerrado.

| ID | Requisito |
| --- | --- |
| REQ-ACP-16 | O reducer DEVE ser puro: não depende de `Peer`, relógio nem interface, e a mesma entrada produz a mesma saída. |
| REQ-ACP-17 | Chunk com `messageId` é anexado à mensagem desse ID. Sem `messageId`, é anexado à última entrada se o tipo for o mesmo; caso contrário, cria uma entrada. |
| REQ-ACP-18 | `tool_call` cria ou substitui a entrada do `toolCallId`. `tool_call_update` altera só os campos presentes. Update para ID desconhecido cria uma entrada parcial. |
| REQ-ACP-19 | O status de cancelamento local é um campo do estado, separado do `ToolCallStatus` do protocolo, que no v1 não tem valor `cancelled`. |
| REQ-ACP-20 | As 19 variantes de `SessionUpdate` do v1 DEVEM ser tratadas com `std::visit` sem caso padrão. `Unknown` deixa o estado inalterado e incrementa um contador. |
| REQ-ACP-21 | A linha do tempo DEVE manter a ordem de chegada, e cada entrada tem índice estável para a interface. |

## 8. Adaptadores

Um adaptador fornece três coisas ao núcleo: um `Executor`, um `Transport` e uma forma idiomática de aguardar resultados. Ele não contém regra de protocolo.

### 8.1 Qt

| ID | Requisito |
| --- | --- |
| REQ-QT-1 | Requer Qt 6.5 ou superior e depende só de `Qt6::Core`. |
| REQ-QT-2 | O executor DEVE enfileirar com `QMetaObject::invokeMethod(obj, fn, Qt::QueuedConnection)` num `QObject` interno, dono do estado da conexão. |
| REQ-QT-3 | `acp::qt::ProcessTransport` usa `QProcess`: stdout alimenta `on_bytes`, stderr sai linha a linha pelo sinal `stderrLine`, e `queued_bytes()` devolve `bytesToWrite()`. Ambiente e diretório de trabalho são configuráveis. |
| REQ-QT-4 | O encerramento NÃO DEVE bloquear a thread: fecha stdin, espera um prazo de cortesia de 2 s por `QTimer`, chama `terminate()` e, depois de outro prazo, `kill()`. `waitForFinished` é proibido. |
| REQ-QT-5 | A fachada `acp::qt::AgentClient` é um `QObject` com sinais para inicialização, update, permissão pedida e fechamento. Tudo ocorre na thread do objeto; outras threads usam conexões enfileiradas. |
| REQ-QT-6 | Callbacks registrados com um `QObject` de contexto NÃO DEVEM rodar depois de o contexto ser destruído. É a única exceção a REQ-LIFE-4 e vale só na fachada Qt. |
| REQ-QT-7 | `acp::qt::SessionModel` é um `QAbstractListModel` sobre `SessionState`. Aplica cada update ao estado na hora, mas emite sinais de modelo no máximo a cada 33 ms, valor configurável. NÃO DEVE reimplementar regras do reducer. |
| REQ-QT-8 | `co_await` é opcional, pela opção `ACP_QT_WITH_QCORO`. Sem ela, a API é de callbacks e sinais. |

### 8.2 Asio

| ID | Requisito |
| --- | --- |
| REQ-ASIO-1 | Funciona com Asio standalone 1.28 ou superior, ou com Boost.Asio pela opção `ACP_ASIO_USE_BOOST`. |
| REQ-ASIO-2 | O executor DEVE ser um `strand`; cada tarefa entra com `asio::post`. |
| REQ-ASIO-3 | As operações DEVEM aceitar completion tokens via `async_initiate`, de modo que `use_awaitable`, `use_future` e callbacks funcionem sem código específico. |
| REQ-ASIO-4 | `StreamTransport` opera sobre descritores ou handles já abertos e mantém fila de escrita própria, com `queued_bytes()` exato. |
| REQ-ASIO-5 | `ProcessTransport` existe só com Boost, sobre Boost.Process v2, e segue a mesma sequência de encerramento de REQ-QT-4. |
| REQ-ASIO-6 | O slot de cancelamento do Asio DEVE mapear para `CallHandle::cancel()` ou `abandon()`, conforme opção da chamada. |

## 9. Build, empacotamento e CI

C++23 é a base, os arquivos gerados são versionados e compilar uma release não exige Python nem rede.

| ID | Requisito |
| --- | --- |
| REQ-BLD-1 | Compiladores mínimos: GCC 13, Clang 19, Apple Clang 16 (Xcode 16.0) e MSVC 19.38 (Visual Studio 2022 17.8). Alterado por [ADR-0016](../adr/0016-compiladores-minimos.md): Clang 17 e 18 não expõem `std::expected` com libstdc++. |
| REQ-BLD-2 | CMake 3.25 ou superior, com presets `dev`, `asan` (ASan e UBSan), `tsan`, `release` e `fuzz` (Clang com libFuzzer). |
| REQ-BLD-3 | Dependências: nlohmann/json 3.11 ou superior, linkada como `PRIVATE`; Catch2 v3 só nos testes. Tudo vem de `vcpkg.json`, com features `tests`, `qt` e `asio`. |
| REQ-BLD-4 | Nenhum header instalado inclui a biblioteca JSON. Só `src/core/json_impl.hpp` a inclui. |
| REQ-BLD-5 | A instalação exporta componentes: `find_package(acp CONFIG COMPONENTS rpc protocol qt asio)` entrega `acp::rpc`, `acp::protocol`, `acp::qt` e `acp::asio`. |
| REQ-BLD-6 | Avisos: `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor` em GCC e Clang, `/W4 /permissive-` em MSVC. O código compila sem avisos; no CI, aviso é erro. |
| REQ-BLD-7 | `Peer`, conexões e sessões usam Pimpl para esconder o estado assíncrono e as dependências privadas. Não há promessa de ABI estável. |
| REQ-BLD-8 | Versionamento semântico. Enquanto a versão for 0.x, a API pode mudar entre versões menores, sempre com nota de mudança. |

### Opções de CMake

| Opção | Padrão | Efeito |
| --- | --- | --- |
| `ACP_BUILD_TESTS` | `OFF` | Compila os testes e registra no `ctest` |
| `ACP_BUILD_EXAMPLES` | `OFF` | Compila os exemplos |
| `ACP_BUILD_QT` | `OFF` | Compila `acp::qt` |
| `ACP_BUILD_ASIO` | `OFF` | Compila `acp::asio` |
| `ACP_ASIO_USE_BOOST` | `OFF` | Usa Boost.Asio e habilita `ProcessTransport` |
| `ACP_QT_WITH_QCORO` | `OFF` | Habilita `co_await` no adaptador Qt |
| `ACP_WARNINGS_AS_ERRORS` | `OFF` | Trata avisos como erro; ligado no CI |

### Jobs de CI

| Job | Onde roda | Bloqueia merge |
| --- | --- | --- |
| Build e testes, preset `dev` | Linux com GCC e com Clang, macOS, Windows com MSVC | Sim |
| Preset `asan` | Linux com Clang | Sim |
| Preset `tsan` | Linux com Clang | Sim |
| `generate.py --check` e `check_includes.py` | Linux | Sim |
| `clang-format` e `clang-tidy` | Linux | Sim |
| Testes de pacote | Linux e Windows | Sim |
| Fuzz de 60 s por alvo | Linux com Clang | Sim |
| `acp-tck` contra `echo_agent` | Linux | Não, enquanto o TCK for experimental |

## 10. Testes e critérios de aceite

A versão 0.1 está pronta quando os 20 testes de aceite abaixo passam nos presets `dev`, `asan` e `tsan`. Um round-trip entre encoder e decoder gerados da mesma fonte não prova conformidade; por isso há fixtures independentes e um peer externo.

### Regras para os testes

- Catch2 v3. Um arquivo de teste por unidade, em `tests/unit/<área>/`.
- Testes do núcleo são determinísticos: sem `sleep`, sem threads, sem rede. O tempo avança só quando o teste chama `pump()`.
- `tests/support/scripted_peer` reproduz um arquivo `.jsonl`: linhas iniciadas por `>` são enviadas, linhas iniciadas por `<` são esperadas.
- Fixtures de `tests/conformance/fixtures/` são escritas à mão ou gravadas de agentes reais e sanitizadas. Nunca são produzidas pelo gerador.
- Um teste NÃO DEVE ser enfraquecido ou removido para passar.

### Matriz de aceite

| ID | Teste | O que demonstra | Requisitos |
| --- | --- | --- | --- |
| AT-1 | Projeto externo usa `find_package` e linka só `acp::rpc` | Independência de Qt, Asio e headers ACP | REQ-BLD-5 |
| AT-2 | Unidade inclui `<acp/acp.hpp>` sem a biblioteca JSON no caminho de include | JSON não vaza para a API pública | REQ-BLD-4 |
| AT-3 | Framer: entrega byte a byte, vários frames por leitura, CRLF, linha vazia, limite estourado, EOF com fragmento; contador de bytes varridos no máximo 2 vezes a entrada | Framing correto e linear | REQ-TRN-3 a 6 |
| AT-4 | Envelopes de fixtures: ID string, inteiro, fracionário e nulo; batch; `result` com `error`; sem `jsonrpc` | Perfil JSON-RPC | Seção 5.3 |
| AT-5 | Para cada caminho de conclusão (resposta, erro, falha de envio, `abandon`, EOF, `close`, destruição), o callback roda exatamente uma vez; resposta duplicada é ignorada | Conclusão única | REQ-LIFE-4 |
| AT-6 | Destruir o `Peer` dentro de `done`, de um handler e de `on_closed`; chamar `close()` dentro de handler; tudo sob ASan | Reentrância e destruição seguras | REQ-LIFE-3, 5, 6 |
| AT-7 | `Responder` abandonado responde `-32603`; depois de `close` não escreve; segunda conclusão não tem efeito | Token de conclusão | REQ-RPC-6 |
| AT-8 | Notificação enviada antes da resposta é entregue antes do callback | Ordem de despacho | REQ-LIFE-7 |
| AT-9 | Fila cheia, excesso de pendentes, excesso de requisições em andamento, profundidade JSON, linhas soltas | Limites observáveis | REQ-CORE-6, REQ-TRN-8 |
| AT-10 | Round-trip de todos os tipos gerados, mais fixtures independentes para cada anotação `x-deserialize-*` e para variantes desconhecidas | Codegen e tolerância | REQ-SCH-3 a 7 |
| AT-11 | Cliente e agente em loopback: `initialize`, sessão, prompt, updates, permissão, `end_turn` | Fluxo ACP completo | REQ-ACP-1, 4, 13 |
| AT-12 | Cancelamento: a permissão pendente recebe `cancelled`; o prompt conclui com `stopReason` `cancelled`; handle antigo não afeta turno novo; updates tardios são aplicados | Semântica v1 de cancelamento | REQ-ACP-6 a 9, 14 |
| AT-13 | Capability ausente conclui `unsupported` com zero bytes escritos; versão não suportada fecha a conexão; requisição antes de `initialize` recebe `-32600` | Negociação e gates | REQ-ACP-1 a 3, 12 |
| AT-14 | Reducer: um caso por variante, chunks com e sem `messageId`, update parcial de tool call, variante desconhecida | Regras de estado | REQ-ACP-16 a 21 |
| AT-15 | Fuzz do framer, do decoder de envelope e do decoder de schema, com corpus inicial vindo das fixtures | Robustez a entrada hostil | REQ-TRN-5, REQ-SCH-5 |
| AT-16 | `acp-tck` roda contra `examples/echo_agent`; o relatório fica anexado ao job | Interoperabilidade do lado agente | Seção 3 |
| AT-17 | `scripted_peer` reproduz sessões gravadas de pelo menos um agente real contra o cliente | Interoperabilidade do lado cliente | REQ-ACP-1 a 9 |
| AT-18 | Qt: fluxo completo com `echo_agent` por `QProcess`; encerramento sem bloquear; `SessionModel` validado por `QAbstractItemModelTester` | Adaptador Qt | REQ-QT-1 a 7 |
| AT-19 | Asio: mesmo fluxo com `use_awaitable`; cancelamento pelo slot | Adaptador Asio | REQ-ASIO-1 a 6 |
| AT-20 | Suítes dos adaptadores limpas sob TSan | Ausência de corrida de dados | REQ-LIFE-1 |

## 11. Padrões de projeto documentados

O SDK usa 14 padrões, cada um com um problema que resolve e uma regra verificável. Código novo que precise de outro padrão registra um ADR antes.

| ID | Padrão | Problema que resolve | Onde | Regra |
| --- | --- | --- | --- | --- |
| P1 | Núcleo sem I/O | SDK preso a um runtime assíncrono | `acp::rpc`, `acp::protocol` | Nenhuma syscall, thread, espera ou relógio nesses targets |
| P2 | Portas e adaptadores | Trocar Qt por Asio sem tocar no protocolo | `Transport`, `Executor`, `Handlers`, `Tracer` | O núcleo só conhece as interfaces; implementações ficam em adaptadores ou no host |
| P3 | Descritor tipado de método | Parâmetros e retorno trocados entre métodos | `rpc::Method`, `schema::methods` | Nenhum nome de método como literal fora de `methods.hpp` |
| P4 | Estado compartilhado com guarda de despacho | Destruir a conexão dentro de um callback | `Peer`, conexões, sessões | Fachada sobre `shared_ptr<State>`; closures guardam `weak_ptr`; o despacho segura uma referência local |
| P5 | Conclusão diferida | Callback que roda antes de a chamada retornar | Toda API com callback | Callbacks do usuário só rodam pelo `Executor` |
| P6 | Token de conclusão move-only | Resposta esquecida ou enviada duas vezes | `Responder`, `PermissionResponder` | RAII: o abandono tem desfecho definido e a segunda conclusão não tem efeito |
| P7 | Estados como tipos | Chamar `prompt` antes de `initialize` | `Connector`, `Connection`, `Session`, `PromptHandle` | Cada etapa devolve o objeto que expõe a etapa seguinte |
| P8 | Núcleo funcional, casca imperativa | Regras difíceis de testar por dependerem de I/O | `LineFramer`, codecs, reducer | Funções puras, testadas sem transporte |
| P9 | Variante fechada com `Unknown` | Um tipo novo do protocolo derruba a conexão | `SessionUpdate`, `ContentBlock`, `ToolCallContent` | `std::visit` com `overloaded`, sem caso padrão |
| P10 | Capability por registro | Anunciar o que não está implementado | `client::Handlers`, `agent::Handlers` | A capability é calculada a partir dos handlers presentes |
| P11 | Geração a partir da fonte de verdade | Tipos escritos à mão defasam do schema | `tools/codegen` | Arquivo gerado nunca é editado; exceções vão em `overrides.toml` |
| P12 | Observador passivo | Diagnóstico que altera o comportamento | `Tracer` | Não decide nada, não grava conteúdo por padrão e suas falhas são engolidas |
| P13 | Agregados com inicializadores designados | Builders verbosos para structs simples | Tipos de `acp::schema` | Structs agregadas e helpers como `acp::text(...)`; sem classes builder |
| P14 | Geração de turno | Handle antigo cancela um turno novo | `PromptHandle` | O handle guarda o número do turno e vira no-op quando ele muda |

### Proibido

- Thread por requisição, `std::thread` solta ou `detach()` em qualquer target.
- `std::future` ou `std::promise` na API pública.
- `sleep`, espera ativa ou `poll` com intervalo.
- Singleton, logger global ou outro estado global mutável.
- Exceção como canal de erro da API.
- JSON cru em tipos públicos, exceto `RawJson` nos campos que o schema define como livres.
- `dynamic_cast` para descobrir o tipo concreto de um transporte.
- Alterar a disposição de sinais do processo, como `SIGPIPE`, sem opção explícita do host.

## 12. Convenções de código e CLAUDE.md

As convenções abaixo valem para todo o repositório, e o bloco `CLAUDE.md` no fim desta seção vai na raiz, para o Claude Code ler a cada sessão.

| Tema | Regra |
| --- | --- |
| Nomes | Tipos em `PascalCase`. Funções, variáveis e namespaces em `snake_case`. Membros privados com sufixo `_`. Macros `ACP_MAIUSCULAS`. Arquivos `snake_case.hpp` e `snake_case.cpp`. |
| Headers | `#pragma once`. Autocontidos. Ordem de includes: o próprio header, `acp/`, terceiros, biblioteca padrão. Sem `using namespace`. |
| Internos | Namespace `detail` ou diretório `src/`. Nada em `detail` é API. |
| Posse | Sem `new` e `delete` crus. `unique_ptr` para posse única. `shared_ptr` só no padrão P4. |
| Erros | `Result<T>` com `[[nodiscard]]`. Destrutores, movimentos e `close()` são `noexcept`. |
| Construtores | De um argumento, sempre `explicit`. |
| Documentação | `///` em toda API pública, dizendo posse, contexto de chamada e erros possíveis. Comentário interno explica o porquê, não o quê. |
| Formatação | `.clang-format` baseado em LLVM, 100 colunas, indentação de 4 espaços. |
| Análise estática | `.clang-tidy` com grupos `bugprone`, `performance`, `modernize` e `cppcoreguidelines`, com exceções justificadas no arquivo. |
| Commits | Conventional Commits com o ID da tarefa: `feat(rpc): T2.2 tabela de chamadas pendentes`. |
| Mudanças | Uma tarefa por pull request, com os testes no mesmo pull request. |
| Dependências | Dependência nova exige ADR. |

### CLAUDE.md

```markdown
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
    clang-format --dry-run --Werror $(git ls-files '*.hpp' '*.cpp')

## Fluxo por tarefa
1. Leia a tarefa em docs/TASKS.md e os requisitos REQ-* que ela cita na RFC.
2. Escreva primeiro os testes do critério de pronto e veja-os falhar.
3. Implemente o mínimo que os faz passar.
4. Rode dev e asan. Se tocou em adaptador, rode também tsan.
5. Faça o commit no formato `<tipo>(<área>): Tm.n <resumo>`.
6. Marque a tarefa em docs/TASKS.md. Não comece a próxima com teste vermelho.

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
- Se a RFC contradisser a especificação ACP fixada, pare, registre em
  "Questões em aberto" da RFC e pergunte.
- Se uma tarefa parecer exigir mudança em API marcada como normativa, pare
  e pergunte.

## Pronto significa
- Os testes da tarefa passam em dev e asan.
- Zero avisos de compilação e clang-format limpo.
- Toda API pública nova tem comentário de documentação.
- Nenhum TODO sem ID de tarefa.
```

## 13. Plano de implementação

São 9 marcos e 53 tarefas, executadas em ordem de ID. Os marcos M6 e M7 são independentes entre si, e o M2 já entrega um JSON-RPC utilizável sem ACP. Cada tarefa cabe em um pull request.

| Marco | Entrega | Portão de saída |
| --- | --- | --- |
| M0 Fundação | Repositório que compila e testa nos quatro ambientes | CI verde |
| M1 Tipos e framing | `acp::core` e `acp::transport` | AT-3 |
| M2 Peer | Núcleo RPC completo | AT-1, AT-4 a AT-9 |
| M3 Schema | Tipos, codecs e descritores gerados | AT-10 |
| M4 Cliente | `acp::client` e reducer | AT-14 |
| M5 Agente | `acp::agent`, loopback e interoperabilidade | AT-11 a AT-13, AT-16, AT-17 |
| M6 Qt | `acp::qt` | AT-18 |
| M7 Asio | `acp::asio` | AT-19 |
| M8 Versão 0.1 | Pacote, documentação e endurecimento | AT-2, AT-15, AT-20 e matriz fechada |

### M0 Fundação

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T0.1 | Esqueleto CMake: targets `acp::rpc` e `acp::protocol` vazios, presets, opções e avisos |  | `cmake --preset dev` e o build passam |
| T0.2 | `vcpkg.json`, Catch2 e um teste trivial no `ctest` | T0.1 | `ctest --preset dev` verde |
| T0.3 | CI com a matriz de compiladores, `asan`, `tsan`, formatação e análise estática | T0.2 | Pipeline verde; mínimos de compilador confirmados, inclusive Apple Clang |
| T0.4 | `CLAUDE.md`, `.clang-format`, `.clang-tidy`, `docs/rfc`, `docs/adr` e `docs/TASKS.md` | T0.1 | Arquivos presentes e verificação de formato no CI |
| T0.5 | Instalação, exportação e projeto externo mínimo em `tests/package` | T0.1 | Projeto externo configura com `find_package(acp)` |

### M1 Tipos e framing

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T1.1 | `Result`, `Error` e `ErrorKind` | T0.2 | Testes unitários; REQ-CORE-1 |
| T1.2 | `Callback` com fallback `UniqueFunction`, e `Executor` | T0.2 | Testes passam com o fallback forçado por macro; REQ-CORE-2 |
| T1.3 | `RawJson` e `src/core/json_impl.hpp`, com limite de profundidade | T1.1 | REQ-CORE-3; `check_includes.py` verde |
| T1.4 | `StrongId`, `ExtensibleEnum` e `Limits` | T1.1 | REQ-CORE-4 a 6 |
| T1.5 | `LineFramer` | T1.1 | AT-3 |
| T1.6 | `Transport`, `MemoryTransport` com `pump()`, executor de teste e scripted\_peer | T1.2 | REQ-TRN-1, 2 e 10 |
| T1.7 | Alvo de fuzz do framer | T1.5 | 60 s sem falha |

### M2 Peer

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T2.1 | `RequestId`, envelopes e codec de envelope | T1.3 | AT-4 |
| T2.2 | `Peer`: tabela de pendentes, `call`, `notify` e conclusão única diferida | T2.1, T1.6 | AT-5 |
| T2.3 | `Peer`: despacho de entrada, `Responder` e respostas automáticas | T2.2 | AT-7; tabela da seção 6.3 coberta |
| T2.4 | Ciclo de vida: `close`, destruição em callback, ordem de despacho e `SerialChecker` | T2.3 | AT-6 e AT-8 sob ASan |
| T2.5 | `$/cancel_request` nos dois sentidos e `CallHandle` | T2.3 | REQ-RPC-8 e 9 |
| T2.6 | Limites e `StrayLinePolicy` | T2.3 | AT-9 |
| T2.7 | `Tracer` e API não tipada de extensão | T2.3 | REQ-RPC-10 e 11 |
| T2.8 | `StdioTransport` e `run_blocking` | T2.4 | Processo de eco responde por pipe em teste de integração |
| T2.9 | Alvo de fuzz do codec de envelope | T2.1 | 60 s sem falha |

### M3 Schema

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T3.1 | Copiar `schema/v1`, escrever `lock.json` e o verificador de hash | T0.4 | REQ-SCH-1 |
| T3.2 | Gerador: modelo intermediário, com referências resolvidas e `allOf` achatado | T3.1 | Os 203 tipos classificados, nenhum sem regra |
| T3.3 | Emissão de structs, enums, `StrongId` e opcionais | T3.2 | Headers gerados compilam |
| T3.4 | Emissão de uniões discriminadas, `Unknown` e `ExtensibleEnum` | T3.3 | As 19 variantes de `SessionUpdate` presentes |
| T3.5 | Codecs gerados e anotações `x-deserialize-*` | T3.4, T1.3 | REQ-SCH-4 a 6 |
| T3.6 | `methods.hpp` a partir de `meta.json` e `x-method` | T3.3 | 25 descritores, com direção e tipo corretos |
| T3.7 | Testes de round-trip gerados e fixtures escritas à mão | T3.5 | AT-10 |
| T3.8 | Job `generate.py --check` | T3.5 | REQ-SCH-9 |
| T3.9 | Alvo de fuzz do decoder de schema | T3.5 | 60 s sem falha |

### M4 Cliente

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T4.1 | `Connector` e `initialize`: negociação e capabilities por registro | T3.6, T2.4 | AT-13, parte de versão e capabilities |
| T4.2 | `Connection`: autenticação, ciclo de sessões e gates | T4.1 | AT-13, parte de gates de capability |
| T4.3 | `Session`, roteamento de updates e `PromptHandle` com um turno ativo | T4.2 | REQ-ACP-4, 5 e 7 |
| T4.4 | `PermissionResponder` e cancelamento do v1 | T4.3 | REQ-ACP-6, 8 e 9 contra `scripted_peer` |
| T4.5 | Handlers de arquivo, terminal e elicitation | T4.1 | Repasse tipado testado; REQ-ACP-10 |
| T4.6 | `SessionState` e reducer | T3.5 | AT-14 |
| T4.7 | Helpers de conteúdo, `acp.hpp` e exemplo `minimal_client` | T4.3 | Exemplo compila e conversa com `scripted_peer` |

### M5 Agente

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T5.1 | `agent::Connector`, `Handlers` e guarda antes de `initialize` | T3.6, T2.4 | REQ-ACP-12 e 15; AT-13 completo |
| T5.2 | `PromptContext`: updates, pedido de permissão e cancelamento | T5.1 | REQ-ACP-13 e 14 |
| T5.3 | Exemplo `echo_agent` e loopback completo | T5.2, T4.4 | AT-11 e AT-12 |
| T5.4 | `scripted_peer`: sessões gravadas de um agente real, sanitizadas | T5.3 | AT-17 |
| T5.5 | Job do `acp-tck` contra `echo_agent` | T5.3 | AT-16, com relatório anexado |

### M6 Qt

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T6.1 | Executor Qt e `ProcessTransport` | T2.4 | REQ-QT-2 a 4 |
| T6.2 | Fachada `AgentClient` com sinais e objeto de contexto | T6.1, T4.4 | REQ-QT-5 e 6 |
| T6.3 | `SessionModel` com coalescência | T6.2, T4.6 | AT-18 |
| T6.4 | Exemplo `qt_chat` e opção de QCoro | T6.3 | Exemplo conversa com `echo_agent` |

### M7 Asio

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T7.1 | Executor por strand e `StreamTransport` | T2.4 | REQ-ASIO-2 e 4 |
| T7.2 | Completion tokens para conexão e sessão | T7.1, T4.4 | AT-19 |
| T7.3 | `ProcessTransport` com Boost.Process v2 | T7.1 | REQ-ASIO-5 |

### M8 Versão 0.1

| ID | Tarefa | Depende de | Pronto quando |
| --- | --- | --- | --- |
| T8.1 | Pacote por componentes e testes de pacote completos | M5 | AT-1 e AT-2 |
| T8.2 | README, documentação da API pública e revisão dos exemplos | M5 | Exemplos do README compilam no CI |
| T8.3 | Fuzz prolongado e TSan nos adaptadores | M6, M7 | AT-15 e AT-20 |
| T8.4 | Fechar a matriz de requisitos e testes, e marcar a versão | T8.1 a T8.3 | Todo REQ tem AT verde; tag `v0.1.0` |

## 14. Decisões registradas e processo de mudança

Esta RFC nasce com 12 decisões já tomadas. Cada uma vira um arquivo em `docs/adr/` na tarefa T0.4, e só outra ADR ou RFC a revoga.

| ID | Decisão | Motivo | Alternativa rejeitada |
| --- | --- | --- | --- |
| ADR-1 | Núcleo sem I/O, com `Executor` e `Transport` injetados | Integra com Qt e Asio sem threads próprias | Transporte bloqueante com thread leitora; Asio dentro do núcleo |
| ADR-2 | nlohmann/json como dependência privada, isolada em `json_impl.hpp` | Disponível em todo gerenciador de pacotes e com DOM simples; o isolamento permite trocá-la | glaze, simdjson ou yyjson, que podem substituí-la depois sem mudar a API |
| ADR-3 | Callbacks move-only no núcleo e corrotinas só nos adaptadores | C++ não tem tipo de tarefa padrão | `std::future`; tipo `Task` próprio no núcleo |
| ADR-4 | Conclusão sempre diferida pelo executor | Elimina reentrância e dá um só caminho de erro | Erro síncrono no retorno somado a callback |
| ADR-5 | Conclusão única inclusive na destruição | Corrotinas suspensas não vazam | Descartar callbacks no destrutor |
| ADR-6 | Código gerado versionado; gerador em Python com biblioteca padrão | Release sem Python; 203 tipos são inviáveis à mão | Gerar durante o build; escrever os tipos manualmente |
| ADR-7 | Sem batch JSON-RPC | O ACP não usa batches | Suporte completo a batches |
| ADR-8 | Só o ACP v1 estável | O v2 é rascunho e muda o cancelamento | Suportar v1 e v2 desde o início |
| ADR-9 | Capabilities calculadas a partir dos handlers | Impede anunciar o que não existe | Capabilities declaradas à mão |
| ADR-10 | Sem transporte nativo por processo no núcleo | Criar processos de forma portável é um projeto à parte; Qt e Asio já resolvem | `fork`, `posix_spawn` e `CreateProcess` próprios |
| ADR-11 | Um turno ativo por sessão, sem fila | Fila implícita esconde a ordem real dos prompts | Enfileirar prompts no SDK |
| ADR-12 | `PermissionResponder` abandonado responde `cancelled` | É o desfecho seguro: nada é autorizado por omissão | Responder erro interno |

### Quando escrever o quê

| Mudança | Documento |
| --- | --- |
| API pública, pin do schema, target novo ou requisito alterado | RFC em `docs/rfc/NNNN-titulo.md` |
| Escolha técnica pontual, como biblioteca, algoritmo ou padrão novo | ADR em `docs/adr/NNNN-titulo.md` |
| Correção que não altera requisito | Só o pull request, citando o requisito |

### Modelo de RFC

```markdown
# RFC-NNNN: <título>

- Status: rascunho | em revisão | aceita | implementada | substituída por RFC-XXXX
- Autor: <nome>
- Data: <AAAA-MM-DD>
- Afeta: <targets e requisitos REQ-*>

## Resumo
Um parágrafo: o que muda e por quê.

## Motivação
O problema concreto, com exemplo.

## Proposta
Texto normativo com requisitos numerados e, se houver API, bloco de código normativo.

## Alternativas consideradas
Cada alternativa e o motivo da rejeição.

## Compatibilidade e migração
O que quebra, para quem, e como migrar.

## Plano de testes
Testes de aceite novos ou alterados, ligados aos requisitos.

## Tarefas
Lista com IDs, dependências e critério de pronto.

## Questões em aberto
```

### Modelo de ADR

```markdown
# ADR-NNNN: <decisão em uma frase>

- Status: proposta | aceita | substituída por ADR-XXXX
- Data: <AAAA-MM-DD>

## Contexto
A força ou restrição que obriga a decidir.

## Decisão
O que foi escolhido, no presente do indicativo.

## Consequências
O que fica mais fácil, o que fica mais difícil e o que passa a ser proibido.

## Alternativas rejeitadas
```

## 15. Questões em aberto e riscos

Oito questões precisam de resposta sua ou de medição antes do marco indicado. Nenhuma bloqueia o M0.

| ID | Questão | Decidir até |
| --- | --- | --- |
| Q1 | O nome `acp-cpp` já pertence ao SDK comunitário listado na documentação do ACP. Este projeto contribui para ele, faz um fork ou adota outro nome e namespace? **Decidida em [ADR-0013](../adr/0013-nome-acp-cpp.md): mantém `acp-cpp` e `acp::`.** | M0 |
| Q2 | Qual é o mínimo de Apple Clang e libc++ para `std::expected`, e o fallback de `Callback` basta nele? **Decidida em [ADR-0016](../adr/0016-compiladores-minimos.md): Apple Clang 16.** | T0.3 |
| Q3 | O padrão de 32 MiB por frame comporta imagem e áudio em base64 dos agentes que você usa? | M2 |
| Q4 | `SessionUpdate` é fechado no schema. Manter a alternativa `Unknown` por tolerância ou seguir o schema à risca? | M3 |
| Q5 | Sessões de subagentes ganham API própria ou ficam só em `unrouted_update` na 0.1? | M4 |
| Q6 | O `acp-tck` cobre só agentes. O que mais valida o lado cliente além das fixtures gravadas? | M5 |
| Q7 | O adaptador Qt depende de QCoro ou ganha awaitables próprios? **Decidida em [ADR-0017](../adr/0017-awaitables-proprios.md): awaitables próprios.** | M6 |
| Q8 | Os métodos instáveis entram atrás de uma opção de build depois da 0.1? | Depois da 0.1 |

### Riscos

| Risco | Efeito | Mitigação |
| --- | --- | --- |
| O gerador é mais difícil que o previsto: o schema tem 217 usos de `allOf` e 95 de `anyOf` | Atrasa M4 e M5 | M2 entrega valor sozinho; T3.2 classifica os 203 tipos antes de emitir código; exceções ficam em `overrides.toml` |
| O schema muda com frequência: a versão 1.22.0 saiu em 23/11/2026, dois dias depois da 1.21.2 | Tipos defasados | Pin em `lock.json`; atualizar é regenerar e revisar o diff |
| Agentes reais violam a especificação, por exemplo escrevendo log em stdout | Conexões caem em produção | `StrayLinePolicy`, anotações de tolerância e fixtures gravadas |
| A semântica de destruição e de conclusão única é sutil | Uso de memória liberada | AT-5 e AT-6 sob ASan já no M2, antes de qualquer código ACP |
| Suporte desigual a C++23 entre bibliotecas padrão | Não compila em macOS | Alias `Callback`; CI com a matriz completa desde T0.3 |
| O v2 muda quem cancela as permissões pendentes | Reescrita do cancelamento | Regras do v1 isoladas atrás da versão negociada |

## 16. Fontes

As fontes do ACP foram lidas no repositório oficial, no commit `927e318`, em 30/11/2026.

- [Repositório agent-client-protocol no commit fixado](https://github.com/agentclientprotocol/agent-client-protocol/tree/927e31867b31b1e3c961c7edee7e3680b90be718): origem do schema e da documentação.
- [schema/v1/schema.json](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/schema/v1/schema.json) e [schema/v1/meta.json](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/schema/v1/meta.json): 203 tipos, 25 métodos estáveis e as anotações `x-deserialize-*`.
- [CHANGELOG.md](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/CHANGELOG.md): versão 1.22.0 e datas de publicação.
- [Cancelamento de requisições, v1](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/protocol/v1/cancellation.mdx): `$/cancel_request` e o código `-32800`.
- [Turno de prompt, v1](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/protocol/v1/prompt-turn.mdx): obrigações de cliente e agente em `session/cancel`.
- [Cancelamento, v2](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/protocol/v2/cancellation.mdx): no v2, é o agente que cancela as permissões pendentes.
- [Transportes, v1](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/protocol/v1/transports.mdx): stdio, UTF-8 e delimitação por linha.
- [Inicialização, v1](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/protocol/v1/initialization.mdx): negociação de versão, capabilities e métodos de base.
- [Erros, v1](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/protocol/v1/error.mdx): códigos e faixas reservadas.
- [Extensibilidade, v1](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/protocol/v1/extensibility.mdx): `_meta` e métodos iniciados por `_`.
- [Testes](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/libraries/testing.mdx) e [bibliotecas da comunidade](https://github.com/agentclientprotocol/agent-client-protocol/blob/927e31867b31b1e3c961c7edee7e3680b90be718/docs/libraries/community.mdx): descrição do `acp-tck` e a listagem do SDK C++ existente.
- [dunkbing/acp-cpp](https://github.com/dunkbing/acp-cpp): SDK C++ existente, analisado nesta conversa no commit `07630f5`.

Não foram reabertas nesta sessão, e são citadas de memória: a especificação JSON-RPC 2.0, a RFC 2119 e a RFC 8174. O repositório do `acp-tck` foi localizado, mas não inspecionado.
