#include <iostream>
#include "takt/takt.h"

#include <string>
#include <vector>
#include "takt/takt.h"

#include <sstream>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

namespace {

    const char* tokenTypeName(TokenType type) {
        switch (type) {
            case ADDITION:                return "ADDITION";
            case SUBTRACTION:             return "SUBTRACTION";
            case NUMBER:                  return "NUMBER";
            case NIL:                     return "NIL";
            case ENDL:                    return "ENDL";
            case ENDF:                    return "ENDF";
            case VARIABLE_KEYWORD:        return "VAR";
            case CONSTANT_KEYWORD:        return "CONST";
            default:                      return "UNKNOWN";
        }
    }

    std::string formatNumber(long double val) {
        std::ostringstream oss;
        oss << val;
        return oss.str();
    }

} // namespace

std::string printLexer(const std::vector<Token>& tokens) {
    std::string out;
    out.reserve(tokens.size() * 24);

    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token& tok = tokens[i];
        out += tokenTypeName(tok.type);

        std::visit([&](const auto& v) {
            using T = std::decay_t<decltype(v)>;
            if constexpr (std::is_same_v<T, long double>) {
                out += " " + formatNumber(v);
            } else if constexpr (std::is_same_v<T, std::string>) {
                out += " \"" + v + "\"";
            } else if constexpr (std::is_same_v<T, Nil>) {
                out += " <nil>";
            } else if constexpr (!std::is_same_v<T, std::monostate>) {
                out += " [variant#" + std::to_string(tok.value.index()) + "]";
            }
        }, tok.value);

        if (i + 1 < tokens.size()) {
            out += '\n';
        }
    }

    return out;
}

int main() {
    std::string code = "30.13+10\n-nil;var";
    auto tokens = tokenize(code);
    std::cout << printLexer(tokens) << std::endl;
    return 0;
}
