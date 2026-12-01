// T1.7: fuzz do LineFramer. O primeiro byte escolhe o tamanho dos pedaços; o resto é o fluxo.
// Invariantes: frames sem `\n`, não vazios e dentro do limite; o framer nunca varre mais que o
// dobro da entrada. Só um `\r` final é removido (REQ-TRN-3): `a\r\r\n` vira `a\r`.

#include "acp/transport/line_framer.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <span>
#include <string>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    if (size == 0) {
        return 0;
    }
    constexpr std::size_t max_frame = 64;
    const std::size_t step = (static_cast<std::size_t>(data[0]) % 16) + 1;
    const auto input = std::as_bytes(std::span{data + 1, size - 1});

    acp::transport::LineFramer framer{max_frame};
    std::vector<std::string> frames;
    bool failed = false;
    for (std::size_t pos = 0; pos < input.size() && !failed; pos += step) {
        const auto piece = input.subspan(pos, std::min(step, input.size() - pos));
        failed = !framer.feed(piece, frames).has_value();
    }
    if (!failed) {
        (void)framer.finish();
    }
    for (const auto& frame : frames) {
        if (frame.empty() || frame.size() > max_frame || frame.find('\n') != std::string::npos) {
            std::abort();
        }
    }
    if (framer.bytes_scanned() > 2 * input.size()) {
        std::abort();
    }
    return 0;
}
