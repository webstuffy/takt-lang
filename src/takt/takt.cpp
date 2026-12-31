#include "takt.h"

#include <memory>

bool isIdChar(char c) {
    if (c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z' || c >= '0' && c <= '9') {
        return true;
    }
    return false;
}
long double digit(unsigned char c) {
    return c - '0';
}

std::vector<Token> tokenize(const std::string &code) {
    std::vector<Token> tokens;
    long double numState = 0.l;
    long double fracScale = 0.1l;
    bool hasNum = false;
    bool inFraction = false;


    auto flushNum = [&] {
        if (hasNum) {
            tokens.push_back(Token{NUMBER, numState});
            numState = 0.0L;
            fracScale = 0.1L;
            hasNum = false;
            inFraction = false;
        }
    };

    for (size_t i = 0; i < code.length(); i++) {
        const char c = code[i];
        const unsigned char uc = static_cast<unsigned char>(code[i]);
        if (std::isdigit(static_cast<unsigned char>(c))) {
            hasNum = true;
            if (!inFraction) {
                numState = numState * 10.0L + digit(uc);
            } else {
                numState += digit(uc) * fracScale;
                fracScale *= 0.1L;
            }
            continue;
        }

        if (c == '.' && !inFraction) {
            hasNum = true;
            inFraction = true;
            fracScale = 0.1L;
            continue;
        }

        if (c == '.' && !inFraction) {
            hasNum = true;
            inFraction = true;
            fracScale = 0.1L;
            continue;
        }

        flushNum();

        if (c == '-') { // is it a subtraction?
            tokens.push_back(Token{SUBTRACTION, std::monostate{}});
        }
        else if (c == '+') { // is it an addition?
            tokens.push_back(Token{ADDITION, std::monostate{}});
        }
        else if (c == 'n' && i + 2 < code.length() &&
                   code[i + 1] == 'i' && code[i + 2] == 'l') { // is it nil?
            const bool atEnd = (i + 3 == code.length());
            if (atEnd || isNilDelimiter(code[i + 3])) {
                tokens.push_back(Token{NIL, Nil{}});
                i += 2;
            }
        }
        else if (c == ';' || c == '\n') { // is it an endline?
            tokens.push_back(Token{ENDL, std::monostate{}});
        }
        else if (c == 'v' && i + 2 < code.length() &&
                   code[i + 1] == 'a' && code[i + 2] == 'r') { // is it nil?
            if (code[i + 3] == ' ') {
                tokens.push_back(Token{VARIABLE_KEYWORD, std::monostate{}});
                i += 2;
            }
        }

    }

    flushNum();

    tokens.push_back(Token{ENDF, std::monostate{}});

    return tokens;
}