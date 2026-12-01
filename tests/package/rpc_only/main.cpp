#include <acp/core/version.hpp>

#include <cstdio>

int main() {
    const auto version = acp::core::library_version();
    std::printf("acp %.*s\n", static_cast<int>(version.size()), version.data());
    return version.empty() ? 1 : 0;
}
