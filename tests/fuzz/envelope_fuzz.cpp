// T2.9: fuzz do codec de envelope. Nunca deve falhar nem lançar; toda mensagem classificada
// precisa ser coerente.

#include "rpc/envelope.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string_view>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    const std::string_view frame{reinterpret_cast<const char*>(data), size};
    const auto env = acp::rpc::detail::parse_envelope(frame, 32);
    using Kind = acp::rpc::detail::Envelope::Kind;
    switch (env.kind) {
    case Kind::request:
        if (!env.id || !env.params.is_object()) {
            std::abort();
        }
        break;
    case Kind::notification:
        if (env.id || !env.params.is_object()) {
            std::abort();
        }
        break;
    case Kind::response:
        if (!env.id && !env.null_id) {
            std::abort();
        }
        break;
    case Kind::invalid:
        if (env.code != -32600 && env.code != -32700) {
            std::abort();
        }
        break;
    }
    // Reemitir não pode lançar.
    if (env.kind == Kind::request) {
        (void)acp::rpc::detail::encode_result(*env.id, env.params);
    }
    return 0;
}
