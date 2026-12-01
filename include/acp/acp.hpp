#pragma once

// Protocolo completo, sem Qt nem Asio: núcleo RPC, tipos do schema, cliente e agente.

#include "acp/agent/connection.hpp"           // IWYU pragma: export
#include "acp/agent/connector.hpp"            // IWYU pragma: export
#include "acp/agent/handlers.hpp"             // IWYU pragma: export
#include "acp/agent/prompt_context.hpp"       // IWYU pragma: export
#include "acp/client/connection.hpp"          // IWYU pragma: export
#include "acp/client/connector.hpp"           // IWYU pragma: export
#include "acp/client/handlers.hpp"            // IWYU pragma: export
#include "acp/client/reducer.hpp"             // IWYU pragma: export
#include "acp/client/session.hpp"             // IWYU pragma: export
#include "acp/client/session_state.hpp"       // IWYU pragma: export
#include "acp/content.hpp"                    // IWYU pragma: export
#include "acp/core/callback.hpp"              // IWYU pragma: export
#include "acp/core/extensible_enum.hpp"       // IWYU pragma: export
#include "acp/core/limits.hpp"                // IWYU pragma: export
#include "acp/core/raw_json.hpp"              // IWYU pragma: export
#include "acp/core/result.hpp"                // IWYU pragma: export
#include "acp/core/strong_id.hpp"             // IWYU pragma: export
#include "acp/core/version.hpp"               // IWYU pragma: export
#include "acp/rpc/peer.hpp"                   // IWYU pragma: export
#include "acp/schema/schema.hpp"              // IWYU pragma: export
#include "acp/transport/line_framer.hpp"      // IWYU pragma: export
#include "acp/transport/memory_transport.hpp" // IWYU pragma: export
#include "acp/transport/stdio_transport.hpp"  // IWYU pragma: export
