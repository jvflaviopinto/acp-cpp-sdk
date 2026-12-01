#pragma once

// Asio standalone (1.28+) ou Boost.Asio com ACP_ASIO_USE_BOOST (REQ-ASIO-1). O restante do
// adaptador usa só o alias `acp::asio::net`.

#if defined(ACP_ASIO_USE_BOOST)
#include <boost/asio.hpp>
#include <boost/system/error_code.hpp>

namespace acp::asio {
namespace net = ::boost::asio;
using error_code = ::boost::system::error_code;
} // namespace acp::asio
static_assert(BOOST_ASIO_VERSION >= 102800, "acp::asio exige Boost.Asio 1.28 ou superior");
#else
#include <asio.hpp>

#include <system_error>

namespace acp::asio {
namespace net = ::asio;
using error_code = std::error_code;
} // namespace acp::asio
static_assert(ASIO_VERSION >= 102800, "acp::asio exige Asio 1.28 ou superior");
#endif

#include "acp/core/callback.hpp"

#include <utility>

namespace acp::asio {

/// Contexto serializado de uma conexão (REQ-ASIO-2).
using Strand = net::strand<net::any_io_executor>;

/// Executor que posta cada tarefa no `strand` com `post` (REQ-ASIO-2). FIFO.
[[nodiscard]] inline core::Executor make_executor(Strand strand) {
    return [strand = std::move(strand)](core::Callback<void()> task) {
        net::post(strand, std::move(task));
    };
}

} // namespace acp::asio
