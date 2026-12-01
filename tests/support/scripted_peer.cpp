#include "support/scripted_peer.hpp"

#include <nlohmann/json.hpp>

#include <fstream>
#include <sstream>
#include <utility>

namespace acp::test {

namespace {

using Json = nlohmann::json;

std::string_view trim(std::string_view text) {
    while (!text.empty() && (text.front() == ' ' || text.front() == '\t')) {
        text.remove_prefix(1);
    }
    while (!text.empty() && (text.back() == ' ' || text.back() == '\t' || text.back() == '\r')) {
        text.remove_suffix(1);
    }
    return text;
}

std::string first_difference(const Json& expected, const Json& actual, const std::string& path) {
    if (expected.is_string() && expected.get_ref<const std::string&>() == "*") {
        return {};
    }
    if (expected.type() != actual.type()) {
        // 1 e 1.0, ou inteiros com e sem sinal, são o mesmo número.
        if (expected.is_number() && actual.is_number() && expected == actual) {
            return {};
        }
        return path + ": tipo diferente (esperado " + expected.dump() + ", recebido "
               + actual.dump() + ")";
    }
    if (expected.is_object()) {
        for (const auto& [key, value] : expected.items()) {
            if (!actual.contains(key)) {
                return path + "/" + key + ": ausente";
            }
            if (auto diff = first_difference(value, actual.at(key), path + "/" + key);
                !diff.empty()) {
                return diff;
            }
        }
        for (const auto& [key, value] : actual.items()) {
            if (!expected.contains(key)) {
                return path + "/" + key + ": inesperado";
            }
        }
        return {};
    }
    if (expected.is_array()) {
        if (expected.size() != actual.size()) {
            return path + ": tamanho diferente";
        }
        for (std::size_t i = 0; i < expected.size(); ++i) {
            if (auto diff =
                    first_difference(expected[i], actual[i], path + "/" + std::to_string(i));
                !diff.empty()) {
                return diff;
            }
        }
        return {};
    }
    if (expected != actual) {
        return path + ": esperado " + expected.dump() + ", recebido " + actual.dump();
    }
    return {};
}

} // namespace

core::Result<std::vector<ScriptLine>> parse_script(std::string_view text) {
    std::vector<ScriptLine> lines;
    std::size_t number = 0;
    while (!text.empty()) {
        ++number;
        const auto newline = text.find('\n');
        const auto raw = text.substr(0, newline);
        text = newline == std::string_view::npos ? std::string_view{} : text.substr(newline + 1);
        const auto line = trim(raw);
        if (line.empty() || line.front() == '#') {
            continue;
        }
        if (line.front() != '>' && line.front() != '<') {
            return core::make_error(core::ErrorKind::invalid_message,
                                    "linha " + std::to_string(number)
                                        + ": prefixo deve ser > ou <");
        }
        const auto body = trim(line.substr(1));
        // Linhas enviadas podem ser texto cru, como o log que agentes reais escrevem em stdout.
        if (line.front() == '<' && Json::parse(body, nullptr, false).is_discarded()) {
            return core::make_error(core::ErrorKind::invalid_message,
                                    "linha " + std::to_string(number) + ": JSON inválido");
        }
        lines.push_back(ScriptLine{.direction = line.front() == '>' ? ScriptLine::Direction::send
                                                                    : ScriptLine::Direction::expect,
                                   .json = std::string{body},
                                   .line_number = number});
    }
    return lines;
}

core::Result<std::vector<ScriptLine>> load_script(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        return core::make_error(core::ErrorKind::transport,
                                "não foi possível abrir " + path.string());
    }
    std::ostringstream content;
    content << in.rdbuf();
    return parse_script(content.str());
}

std::string json_mismatch(std::string_view expected, std::string_view actual) {
    const Json want = Json::parse(expected, nullptr, false);
    const Json got = Json::parse(actual, nullptr, false);
    if (want.is_discarded()) {
        return "roteiro: JSON esperado inválido";
    }
    if (got.is_discarded()) {
        return "mensagem recebida não é JSON: " + std::string{actual};
    }
    return first_difference(want, got, "");
}

ScriptedPeer::ScriptedPeer(std::unique_ptr<transport::Transport> transport,
                           std::vector<ScriptLine> script)
    : transport_(std::move(transport)), script_(std::move(script)), framer_(1U << 26U) {}

ScriptedPeer::~ScriptedPeer() {
    close();
}

void ScriptedPeer::start() {
    transport_->start(*this);
    send_pending();
}

void ScriptedPeer::close() noexcept {
    if (transport_) {
        transport_->close();
    }
}

void ScriptedPeer::send_pending() {
    while (next_ < script_.size() && script_[next_].direction == ScriptLine::Direction::send) {
        const auto& line = script_[next_];
        if (auto written = transport_->write(line.json + "\n"); !written) {
            failures_.push_back("linha " + std::to_string(line.line_number)
                                + ": escrita falhou: " + written.error().message);
        }
        ++next_;
    }
}

void ScriptedPeer::on_bytes(std::span<const std::byte> chunk) {
    std::vector<std::string> frames;
    if (auto fed = framer_.feed(chunk, frames); !fed) {
        failures_.push_back("framer: " + fed.error().message);
        return;
    }
    for (auto& frame : frames) {
        received_.push_back(frame);
        if (next_ >= script_.size()) {
            failures_.push_back("mensagem além do fim do roteiro: " + frame);
            continue;
        }
        const auto& expected = script_[next_];
        if (expected.direction != ScriptLine::Direction::expect) {
            failures_.push_back("linha " + std::to_string(expected.line_number)
                                + ": mensagem recebida antes do envio previsto: " + frame);
            continue;
        }
        if (auto diff = json_mismatch(expected.json, frame); !diff.empty()) {
            failures_.push_back("linha " + std::to_string(expected.line_number) + ": " + diff);
        }
        ++next_;
        send_pending();
    }
}

void ScriptedPeer::on_eof() {
    eof_ = true;
}

void ScriptedPeer::on_error(core::Error error) {
    failures_.push_back("transporte: " + error.message);
}

} // namespace acp::test
