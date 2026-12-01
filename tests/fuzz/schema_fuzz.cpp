// T3.9: fuzz do decoder de schema. Para os tipos que chegam do fio, decodificar não pode falhar
// de forma insegura, e todo valor decodificado precisa sobreviver a encode -> decode igual.

#include "acp/schema/schema.hpp"

#include "core/json_impl.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string_view>

namespace {

template <class T>
void check(const acp::core::detail::Json& json) {
    acp::rpc::DecodeContext context;
    const acp::rpc::JsonValue input{json};
    auto value = acp::rpc::Codec<T>::decode(input, context);
    if (!value) {
        return;
    }
    acp::rpc::JsonValue encoded;
    acp::rpc::Codec<T>::encode(*value, encoded);
    acp::rpc::DecodeContext again;
    auto back = acp::rpc::Codec<T>::decode(encoded, again);
    if (!back || !(*back == *value)) {
        std::abort();
    }
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    const std::string_view text{reinterpret_cast<const char*>(data), size};
    auto parsed = acp::core::detail::parse_json(text, 64);
    if (!parsed) {
        return 0;
    }
    namespace s = acp::schema;
    check<s::SessionNotification>(*parsed);
    check<s::InitializeRequest>(*parsed);
    check<s::InitializeResponse>(*parsed);
    check<s::PromptRequest>(*parsed);
    check<s::RequestPermissionRequest>(*parsed);
    check<s::NewSessionResponse>(*parsed);
    check<s::CreateElicitationRequest>(*parsed);
    check<s::SetSessionConfigOptionRequest>(*parsed);
    return 0;
}
