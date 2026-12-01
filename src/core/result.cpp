#include "acp/core/result.hpp"

namespace acp::core {

std::string_view to_string(ErrorKind kind) noexcept {
    switch (kind) {
    case ErrorKind::transport:
        return "transport";
    case ErrorKind::invalid_message:
        return "invalid_message";
    case ErrorKind::closed:
        return "closed";
    case ErrorKind::remote:
        return "remote";
    case ErrorKind::cancelled:
        return "cancelled";
    case ErrorKind::limit_exceeded:
        return "limit_exceeded";
    case ErrorKind::invalid_state:
        return "invalid_state";
    case ErrorKind::unsupported:
        return "unsupported";
    }
    return "unknown";
}

} // namespace acp::core
