// AT-2: inclui <acp/acp.hpp> sem a biblioteca JSON no caminho de include.
#include <acp/acp.hpp>

#if __has_include(<nlohmann/json.hpp>)
#error "a biblioteca JSON não deveria estar no caminho de include do consumidor"
#endif

int main() {
    const auto block = acp::text("hello");
    return std::holds_alternative<acp::schema::TextContent>(block) ? 0 : 1;
}
