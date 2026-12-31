#pragma once
#include <string>
#include <vector>
#include <cctype>
#include <variant>
#include <cmath>

static std::string nilDelimiters = " \n\r{([])}; ";

#pragma region Nil
static bool isNilDelimiter(char c) 
{
    return nilDelimiters.find(c) != std::string_view::npos;
}

struct Nil 
{
};

#pragma endregion
enum TokenType 
{
    // Operations
    ADDITION = 0, // +
    SUBTRACTION,  // -
    // Primitives
    NUMBER,
    NIL,
    // Variable declarations
    VARIABLE_KEYWORD, // mutable variable
    CONSTANT_KEYWORD, // immutable variable

    ASSIGN_TO, // assignment

    IDENTIFIER, // Identifier
    // Special Tokens
    ENDL,
    ENDF,
    TOKENS_COUNT
};

// Create a type definiton of our token value
using TokenValue = std::variant<std::monostate, long double, std::string, Nil>;
struct Token 
{
    TokenType type;

    TokenValue value = std::monostate{};
};



std::vector<Token> tokenize(const std::string &code);

// Helpers
bool isIdChar(char c);