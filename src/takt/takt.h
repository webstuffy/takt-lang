#pragma once
#include <string>
#include <vector>
#include <cctype>
#include <variant>
#include <cmath>

static std::string nilDelimiters = " \n\r{([])}; ";

#pragma region Nil
static bool isNilDelimiter(char c) {
    return nilDelimiters.find(c) != std::string_view::npos;
}

struct Nil {};

#pragma endregion
enum TokenType {
    // Operations
    ADDITION = 0, // +
    SUBTRACTION,  // -
    // Primitives
    NUMBER,
    NIL,
    // Variable declarations
    VARIABLE_KEYWORD,
    CONSTANT_KEYWORD,
    // Special Tokens
    ENDL,
    ENDF,
    TOKENS_COUNT
};


using TokenValue = std::variant<std::monostate, long double, std::string, Nil>;
struct Token {
    TokenType type;

    TokenValue value;
};

enum InstructionType {
    // Expressions
    ADD_EXPR,
    SUB_EXPR,

    VAR_EXPR
};

struct Instruction {
    std::vector<Token> tokens;
};

std::vector<Token> tokenize(const std::string &code);

// Helpers
bool isIdChar(char c);