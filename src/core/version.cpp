#include "acp/core/version.hpp"

namespace acp::core {

std::string_view library_version() noexcept {
    return ACP_VERSION_STRING;
}

} // namespace acp::core
