#include "acp/transport/line_framer.hpp"

#include <cstring>
#include <utility>

namespace acp::transport {

LineFramer::LineFramer(std::size_t max_frame_bytes) : max_frame_bytes_(max_frame_bytes) {}

core::Result<void> LineFramer::feed(std::span<const std::byte> chunk,
                                    std::vector<std::string>& frames_out) {
    if (failure_) {
        return std::unexpected(*failure_);
    }
    const auto* data = reinterpret_cast<const char*>(chunk.data());
    const std::size_t size = chunk.size();
    std::size_t pos = 0;
    while (pos < size) {
        // memchr examina cada byte uma única vez: o custo total é linear (REQ-TRN-4).
        const auto* newline = static_cast<const char*>(std::memchr(data + pos, '\n', size - pos));
        const std::size_t end =
            newline != nullptr ? static_cast<std::size_t>(newline - data) : size;
        const std::size_t segment = end - pos;
        scanned_ += segment + (newline != nullptr ? 1 : 0);

        // Uma linha no limite pode ter ainda um `\r` final, que não conta.
        if (partial_.size() + segment > max_frame_bytes_ + 1) {
            partial_.clear();
            partial_.shrink_to_fit();
            failure_ = core::Error{.kind = core::ErrorKind::limit_exceeded,
                                   .message = "frame excede max_frame_bytes",
                                   .code = std::nullopt,
                                   .data = std::nullopt};
            return std::unexpected(*failure_);
        }
        partial_.append(data + pos, segment);
        if (newline == nullptr) {
            break;
        }
        if (!partial_.empty() && partial_.back() == '\r') {
            partial_.pop_back();
        }
        if (partial_.size() > max_frame_bytes_) {
            partial_.clear();
            failure_ = core::Error{.kind = core::ErrorKind::limit_exceeded,
                                   .message = "frame excede max_frame_bytes",
                                   .code = std::nullopt,
                                   .data = std::nullopt};
            return std::unexpected(*failure_);
        }
        if (!partial_.empty()) {
            frames_out.push_back(std::move(partial_));
        }
        partial_.clear();
        pos = end + 1;
    }
    return {};
}

core::Result<void> LineFramer::finish() {
    if (failure_) {
        return std::unexpected(*failure_);
    }
    if (!partial_.empty()) {
        partial_.clear();
        return core::make_error(core::ErrorKind::invalid_message, "EOF com fragmento incompleto");
    }
    return {};
}

} // namespace acp::transport
