#include "takt.h"

#include <memory>
#include <iostream>

bool isIdChar(char c) 
{
    if (c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z' || c >= '0' && c <= '9') 
    {
        return true;
    }
    return false;
}
long double digit(unsigned char c) 
{
    return c - '0';
}

std::vector<Token> tokenize(const std::string &code) 
{
    std::vector<Token> tokens;
    long double numState = 0.l;
    long double fracScale = 0.1l;
    bool hasNum = false;
    bool inFraction = false;

    // Identifier accumulation
    bool hasID = false;
    std::string id = "";

    
    // Flush accumulated objects into the token list
    auto flushNum = [&] 
    {
        if (hasNum) 
        {
            tokens.push_back(Token{NUMBER, numState});
            numState = 0.0L;
            fracScale = 0.1L;
            hasNum = false;
            inFraction = false;
        }
    };
    auto flushId = [&] {
        if (hasID)
        {
            hasID = false;
            tokens.push_back(Token{ IDENTIFIER, id });
            id = {};
        }
    };

    for (size_t i = 0; i < code.length(); i++) 
    {
        const char c = code[i];
        const unsigned char uc = static_cast<unsigned char>(code[i]);
        if (std::isdigit(static_cast<unsigned char>(c))) 
        {
            hasNum = true;
            if (!inFraction) 
            {
                numState = numState * 10.0L + digit(uc);
            } 
            else 
            {
                numState += digit(uc) * fracScale;
                fracScale *= 0.1L;
            }
            continue;
        }

        if (c == '.' && !inFraction) 
        {
            hasNum = true;
            inFraction = true;
            fracScale = 0.1L;
            continue;
        }

        if (c == '.' && !inFraction) 
        {
            hasNum = true;
            inFraction = true;
            fracScale = 0.1L;
            continue;
        }

        flushNum();

        if (c == '-') 
        { // is it a subtraction?
            tokens.push_back(Token{ SUB });
        }
        else if (c == '+') 
        { // is it an addition?
            tokens.push_back(Token{ ADD });
        }
        else if (c == 'n' && i + 2 < code.length() &&
                   code[i + 1] == 'i' && code[i + 2] == 'l') 
        { // is it nil?
            const bool atEnd = (i + 3 == code.length());
            if (atEnd || isNilDelimiter(code[i + 3])) {
                tokens.push_back(Token{NIL, Nil{}});
                i += 2;
            }
        }
        else if (c == ';' || c == '\n') 
        { // is it an endline?
            tokens.push_back(Token{ ENDL });
        }
        else if (c == 'v' && i + 2 < code.length() &&
                   code[i + 1] == 'a' && code[i + 2] == 'r') { // is it var?
            if (code[i + 3] == ' ') {
                tokens.push_back(Token{ VARIABLE_KEYWORD });
                i += 3;
                hasID = true;
                continue;
            }
        }
        else if (c == 'c' && i + 4 < code.length() &&
            code[i + 1] == 'o' && code[i + 2] == 'n' && code[i + 3] == 's' && code[i + 4] == 't') { // is it var?
            if (code[i + 5] == ' ') {
                tokens.push_back(Token{ CONSTANT_KEYWORD });
                i += 5;
                hasID = true;
                continue;
            }
        }
        if (hasID && isIdChar(c))
        {
            std::cout << "id identified\n";
            id.push_back(c);
            continue;
        }
        flushId();

        if (c == '=' && i + 1 < code.length())
        {
            if (code[i + 1] != '=')
            {
                tokens.push_back(Token{ ASSIGN_TO });
            }
        }

    }

    flushNum();

    tokens.push_back(Token{ ENDF });

    return tokens;
}