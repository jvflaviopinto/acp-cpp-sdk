#pragma once

#include <string_view>

namespace acp::core {

/// Versão SemVer da biblioteca linkada, como "0.1.0".
///
/// Pode ser chamada de qualquer thread e não falha. A string tem duração estática.
[[nodiscard]] std::string_view library_version() noexcept;

} // namespace acp::core
