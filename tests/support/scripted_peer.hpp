#pragma once

#include "acp/core/result.hpp"
#include "acp/transport/line_framer.hpp"
#include "acp/transport/transport.hpp"

#include <cstddef>
#include <filesystem>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace acp::test {

/// Uma linha de roteiro `.jsonl`: `> ...` é enviada pelo peer roteirizado (JSON ou texto cru),
/// `< {...}` é esperada dele. Linhas vazias e iniciadas por `#` são comentários.
struct ScriptLine {
    enum class Direction { send, expect };
    Direction direction = Direction::send;
    std::string json;
    std::size_t line_number = 0;
};

/// Interpreta um roteiro. Erro `invalid_message` em linha sem prefixo válido ou JSON inválido.
[[nodiscard]] core::Result<std::vector<ScriptLine>> parse_script(std::string_view text);

/// Lê e interpreta um arquivo de roteiro.
[[nodiscard]] core::Result<std::vector<ScriptLine>> load_script(const std::filesystem::path& path);

/// Compara `actual` com `expected` como valores JSON. Em `expected`, a string `"*"` casa com
/// qualquer valor. Devolve uma descrição da primeira diferença, ou vazio se casarem.
[[nodiscard]] std::string json_mismatch(std::string_view expected, std::string_view actual);

/// Peer que reproduz um roteiro sobre um `Transport` (seção 10): envia as linhas `>` e confere
/// cada mensagem recebida contra a próxima linha `<`.
class ScriptedPeer final : public transport::TransportEvents {
public:
    ScriptedPeer(std::unique_ptr<transport::Transport> transport, std::vector<ScriptLine> script);
    ScriptedPeer(const ScriptedPeer&) = delete;
    ScriptedPeer(ScriptedPeer&&) = delete;
    ScriptedPeer& operator=(const ScriptedPeer&) = delete;
    ScriptedPeer& operator=(ScriptedPeer&&) = delete;
    ~ScriptedPeer();

    /// Inicia o transporte e envia as linhas `>` iniciais.
    void start();

    /// Fecha o transporte do peer roteirizado.
    void close() noexcept;

    /// Verdadeiro se todas as linhas foram enviadas ou recebidas.
    [[nodiscard]] bool finished() const noexcept { return next_ == script_.size(); }

    /// Divergências encontradas, uma por linha.
    [[nodiscard]] const std::vector<std::string>& failures() const noexcept { return failures_; }

    /// Mensagens recebidas, na ordem.
    [[nodiscard]] const std::vector<std::string>& received() const noexcept { return received_; }

    [[nodiscard]] bool saw_eof() const noexcept { return eof_; }

    void on_bytes(std::span<const std::byte> chunk) override;
    void on_eof() override;
    void on_error(core::Error error) override;

private:
    void send_pending();

    std::unique_ptr<transport::Transport> transport_;
    std::vector<ScriptLine> script_;
    std::size_t next_ = 0;
    transport::LineFramer framer_;
    std::vector<std::string> received_;
    std::vector<std::string> failures_;
    bool eof_ = false;
};

} // namespace acp::test
