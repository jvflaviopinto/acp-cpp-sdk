#pragma once

#include "acp/schema/types.hpp"

#include <string>
#include <utility>

/// Atalhos para montar conteúdo (padrão P13): os tipos são agregados, e estes helpers cobrem os
/// casos comuns sem builders.
namespace acp {

/// Bloco de texto.
[[nodiscard]] inline schema::ContentBlock text(std::string value) {
    return schema::TextContent{
        .annotations = std::nullopt, .text = std::move(value), .meta = std::nullopt};
}

/// Bloco de imagem em base64. Exige `promptCapabilities.image` no agente.
[[nodiscard]] inline schema::ContentBlock image(std::string base64_data, std::string mime_type) {
    return schema::ImageContent{.annotations = std::nullopt,
                                .data = std::move(base64_data),
                                .mime_type = std::move(mime_type),
                                .uri = std::nullopt,
                                .meta = std::nullopt};
}

/// Bloco de áudio em base64. Exige `promptCapabilities.audio` no agente.
[[nodiscard]] inline schema::ContentBlock audio(std::string base64_data, std::string mime_type) {
    return schema::AudioContent{.annotations = std::nullopt,
                                .data = std::move(base64_data),
                                .mime_type = std::move(mime_type),
                                .meta = std::nullopt};
}

/// Link para um recurso que o agente pode ler.
[[nodiscard]] inline schema::ContentBlock resource_link(std::string uri, std::string name) {
    schema::ResourceLink link{};
    link.uri = std::move(uri);
    link.name = std::move(name);
    return link;
}

/// Recurso de texto embutido. Exige `promptCapabilities.embeddedContext` no agente.
[[nodiscard]] inline schema::ContentBlock embedded_text(std::string uri, std::string contents,
                                                        std::string mime_type = "text/plain") {
    return schema::EmbeddedResource{
        .annotations = std::nullopt,
        .resource = schema::TextResourceContents{.mime_type = std::move(mime_type),
                                                 .text = std::move(contents),
                                                 .uri = std::move(uri),
                                                 .meta = std::nullopt},
        .meta = std::nullopt};
}

/// Opção de permissão.
[[nodiscard]] inline schema::PermissionOption permission_option(std::string id, std::string name,
                                                                schema::PermissionOptionKind kind) {
    return schema::PermissionOption{.option_id = schema::PermissionOptionId{std::move(id)},
                                    .name = std::move(name),
                                    .kind = kind,
                                    .meta = std::nullopt};
}

} // namespace acp
