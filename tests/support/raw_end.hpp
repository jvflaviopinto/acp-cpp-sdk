#pragma once

#include "acp/transport/line_framer.hpp"
#include "acp/transport/transport.hpp"

#include <nlohmann/json.hpp>

#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace acp::test {

/// O outro lado de um `MemoryTransport` em testes: envia linhas cruas e guarda as recebidas.
class RawEnd final : public transport::TransportEvents {
public:
    explicit RawEnd(std::unique_ptr<transport::Transport> transport)
        : transport_(std::move(transport)), framer_(std::size_t{1} << 26U) {
        transport_->start(*this);
    }
    RawEnd(const RawEnd&) = delete;
    RawEnd(RawEnd&&) = delete;
    RawEnd& operator=(const RawEnd&) = delete;
    RawEnd& operator=(RawEnd&&) = delete;
    ~RawEnd() { transport_->close(); }

    /// Envia `text` seguido de `\n`.
    void send(std::string_view text) { (void)transport_->write(std::string{text} + "\n"); }

    /// Envia bytes crus, sem acrescentar `\n`.
    void send_raw(std::string_view bytes) { (void)transport_->write(std::string{bytes}); }

    void close() { transport_->close(); }

    [[nodiscard]] const std::vector<std::string>& frames() const noexcept { return frames_; }

    /// Mensagens recebidas, já interpretadas, e limpa a lista.
    std::vector<nlohmann::json> take() {
        std::vector<nlohmann::json> out;
        for (const auto& frame : frames_) {
            out.push_back(nlohmann::json::parse(frame));
        }
        frames_.clear();
        return out;
    }

    [[nodiscard]] bool eof() const noexcept { return eof_; }

    void on_bytes(std::span<const std::byte> chunk) override { (void)framer_.feed(chunk, frames_); }
    void on_eof() override { eof_ = true; }
    void on_error(core::Error /*error*/) override {}

private:
    std::unique_ptr<transport::Transport> transport_;
    transport::LineFramer framer_;
    std::vector<std::string> frames_;
    bool eof_ = false;
};

} // namespace acp::test
