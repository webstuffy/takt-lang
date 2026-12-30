#pragma once
#include <string>
#include <vector>
#include <cctype>
#include <variant>
#include <cmath>

struct Nil{};

using TokenValue = std::variant<
    std::monostate, long, Nil
>;

enum TokenType {
    // Operations
    ADDITION = 0, // +
    SUBTRACTION,  // -
    // Primitives
    INTEGER,
    NIL,

    // Special Tokens
    END_OF_FILE,
    TOKENS_COUNT
};

struct Token {
    TokenType type;

    TokenValue value;
};

std::vector<Token> prTokenize(std::string code);