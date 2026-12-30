#include "progrint.h"

std::vector<Token> tokenize(const std::string &code) {
    std::vector<Token> tokens;

    long intCounter = 1;
    long intState = 0;

    for (size_t i = 0; i < code.length(); i++) {
        const char c = code[i];
        if (isdigit(c)) {
            intState += intCounter * (c - '0');
            intCounter *= 10;
        }
        else if (intCounter != 1) {
            intCounter = 1;
            intState = 0;
            tokens.push_back(Token{INTEGER, intState});
        }
        if (c == '-') {
            tokens.push_back(Token{SUBTRACTION, 0});
        }
        else if (c == '+') {
            tokens.push_back(Token{ADDITION, 0});
        }
        else if (c == 'n') {
            if (
                static_cast<char[]>(
                    code[i] + code[i + 1] + code[i + 2]
                    ) == "nil") {
                tokens.push_back(Token{NIL, std::monostate{}});
                    }
        }
    }

    if (intState != 0) {
        tokens.push_back(Token{INTEGER, intState});
    }

    return tokens;
}