// Unidade mínima para acp::protocol existir como biblioteca estática antes do código gerado.
// T3.3: remover quando os codecs gerados em src/schema entrarem no alvo.

namespace acp::schema::detail {

int protocol_target_anchor() noexcept;

int protocol_target_anchor() noexcept {
    return 1;
}

} // namespace acp::schema::detail
