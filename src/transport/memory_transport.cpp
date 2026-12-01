#include "acp/transport/memory_transport.hpp"

#include <algorithm>
#include <span>
#include <utility>

namespace acp::transport {

namespace {

MemorySide other(MemorySide side) noexcept {
    return side == MemorySide::first ? MemorySide::second : MemorySide::first;
}

} // namespace

MemoryTransport::Pair MemoryTransport::make_pair() {
    auto link = std::make_shared<MemoryLink>();
    return Pair{.first = std::make_unique<MemoryTransport>(link, MemorySide::first),
                .second = std::make_unique<MemoryTransport>(link, MemorySide::second),
                .link = link};
}

MemoryTransport::MemoryTransport(std::shared_ptr<MemoryLink> link, MemorySide side) noexcept
    : link_(std::move(link)), side_(side) {}

MemoryTransport::~MemoryTransport() {
    close();
}

void MemoryTransport::start(TransportEvents& events) {
    auto& self = link_->end(side_);
    if (!self.closed) {
        self.events = &events;
    }
}

core::Result<void> MemoryTransport::write(std::string frame) {
    auto& self = link_->end(side_);
    if (self.closed) {
        return core::make_error(core::ErrorKind::closed, "transporte fechado");
    }
    if (self.write_error) {
        return std::unexpected(*self.write_error);
    }
    self.written += frame.size();
    self.outbound += frame;
    return {};
}

std::size_t MemoryTransport::queued_bytes() const noexcept {
    return link_->end(side_).outbound.size();
}

void MemoryTransport::close() noexcept {
    auto& self = link_->end(side_);
    self.closed = true;
    self.events = nullptr;
}

std::size_t MemoryLink::pump() {
    std::size_t total = 0;
    for (;;) {
        const std::size_t round = deliver(MemorySide::first) + deliver(MemorySide::second);
        if (round == 0) {
            return total;
        }
        total += round;
    }
}

std::size_t MemoryLink::deliver(MemorySide from) {
    std::size_t events = 0;
    const MemorySide to = other(from);

    // Erro injetado no lado `to`.
    if (auto& injected = end(to).injected_error;
        injected.has_value() && end(to).events != nullptr) {
        core::Error error = std::move(injected).value();
        injected.reset();
        end(to).events->on_error(std::move(error));
        ++events;
    }

    auto& source = end(from);
    if (!source.outbound.empty()) {
        auto& target = end(to);
        if (target.closed) {
            source.outbound.clear(); // o outro lado não lê mais
        } else if (target.events != nullptr) {
            const std::size_t count = chunk_size_ == 0
                                          ? source.outbound.size()
                                          : std::min(chunk_size_, source.outbound.size());
            // Copia antes de entregar: o receptor pode escrever, fechar ou destruir transportes.
            std::string chunk = source.outbound.substr(0, count);
            source.outbound.erase(0, count);
            target.events->on_bytes(std::as_bytes(std::span{chunk}));
            ++events;
        }
    }

    // EOF depois de todos os bytes do lado que fechou.
    auto& closer = end(from);
    auto& reader = end(to);
    if (closer.closed && closer.outbound.empty() && !reader.eof_delivered && !reader.closed
        && reader.events != nullptr) {
        reader.eof_delivered = true;
        reader.events->on_eof();
        ++events;
    }
    return events;
}

void MemoryLink::set_write_error(MemorySide side, std::optional<core::Error> error) {
    end(side).write_error = std::move(error);
}

void MemoryLink::inject_error(MemorySide side, core::Error error) {
    end(side).injected_error = std::move(error);
}

std::size_t MemoryLink::bytes_written(MemorySide side) const noexcept {
    return end(side).written;
}

bool MemoryLink::is_closed(MemorySide side) const noexcept {
    return end(side).closed;
}

} // namespace acp::transport
