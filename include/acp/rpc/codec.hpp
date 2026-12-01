#pragma once

#include "acp/core/raw_json.hpp"
#include "acp/core/result.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace acp::rpc {

/// Valor JSON opaco usado pelos codecs. A definição é privada do SDK, para que nenhum header
/// público dependa da biblioteca JSON (REQ-BLD-4).
class JsonValue;

/// Estado de uma decodificação: o caminho do campo atual e os avisos de tolerância.
///
/// Erros de decodificação trazem o caminho do campo, como `/update/toolCallId`, nunca o valor
/// (REQ-SCH-5, REQ-RPC-5).
class DecodeContext {
public:
    /// Entra no campo `key` de um objeto.
    void push(std::string_view key);
    /// Entra no item `index` de um array.
    void push(std::size_t index);
    /// Volta um nível.
    void pop() noexcept;

    /// Caminho atual como JSON Pointer, `""` na raiz.
    [[nodiscard]] std::string path() const;

    /// Erro `invalid_message` com `data = {"path": path()}`.
    [[nodiscard]] core::Error error(std::string_view reason) const;

    /// Registra um aviso de tolerância (`x-deserialize-*`), reportado ao `Tracer`.
    void warn(std::string_view reason);

    [[nodiscard]] const std::vector<std::string>& warnings() const noexcept { return warnings_; }

    /// Número de avisos registrados; marca para `drop_warnings_from`.
    [[nodiscard]] std::size_t warning_count() const noexcept { return warnings_.size(); }

    /// Descarta os avisos registrados depois de `mark`, como os de uma tentativa de decodificação
    /// que falhou.
    void drop_warnings_from(std::size_t mark) noexcept {
        if (mark < warnings_.size()) {
            warnings_.resize(mark);
        }
    }

private:
    std::vector<std::string> segments_;
    std::vector<std::string> warnings_;
};

/// Conversão entre `T` e JSON (REQ-RPC-2). Tipos aderem especializando:
///
///     template <> struct Codec<T> {
///         static core::Result<T> decode(const JsonValue& json, DecodeContext& context);
///         static void encode(const T& value, JsonValue& json);
///     };
///
/// As especializações do protocolo são geradas e definidas em `.cpp`. Codecs escritos fora do
/// SDK usam `to_raw` e `assign_raw`.
template <class T>
struct Codec;

/// Cópia de `value` como `RawJson`.
[[nodiscard]] core::RawJson to_raw(const JsonValue& value);

/// Substitui `out` pelo valor de `raw`.
void assign_raw(JsonValue& out, const core::RawJson& raw);

/// Codec identidade, usado pela API não tipada e por extensões.
template <>
struct Codec<core::RawJson> {
    static core::Result<core::RawJson> decode(const JsonValue& json, DecodeContext& context);
    static void encode(const core::RawJson& value, JsonValue& json);
};

} // namespace acp::rpc
