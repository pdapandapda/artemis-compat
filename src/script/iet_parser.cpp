#include "script/iet_parser.h"

#include <cctype>

namespace artc {

// Split one bracket-group body into the tag name and key/value attributes.
//   `debug mode="1" level=2 bare` -> tag=debug, attrs={mode:1, level:2, 0:"bare"}
void ParseIetInstruction(const std::string &body, std::string &tag,
                         std::vector<std::pair<std::string, std::string>> &attrs) {
    size_t i = 0;
    size_t positional = 0;
    attrs.clear();
    auto skip_space = [&]() {
        while (i < body.size() && std::isspace(static_cast<unsigned char>(body[i]))) ++i;
    };
    // Read one token. key_mode stops an unquoted token at '=' so
    // `key = "value"` and `key="value"` parse identically; value_mode keeps
    // '=' so unquoted values may contain it.
    auto read_token = [&](std::string &tok, bool key_mode) {
        tok.clear();
        skip_space();
        const size_t start = i;
        bool quoted = false;
        if (i < body.size() && body[i] == '"') { quoted = true; ++i; }
        while (i < body.size()) {
            const char c = body[i];
            if (quoted) {
                if (c == '"') { ++i; break; }
                tok += c; ++i;
            } else {
                if (std::isspace(static_cast<unsigned char>(c)) ||
                    (key_mode && c == '=')) break;
                tok += c; ++i;
            }
        }
        return quoted || i != start;
    };
    std::string first;
    read_token(first, true);
    tag = first;
    while (i < body.size()) {
        skip_space();
        if (i >= body.size()) break;
        std::string key;
        if (!read_token(key, true)) { ++i; continue; }
        const size_t after_key = i;
        skip_space();
        if (i < body.size() && body[i] == '=') {
            ++i;
            std::string val;
            read_token(val, false);
            attrs.emplace_back(key, val);
        } else {
            i = after_key;
            attrs.emplace_back(std::to_string(positional++), key);
        }
    }
}

} // namespace artc
