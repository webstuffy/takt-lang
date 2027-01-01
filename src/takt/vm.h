#pragma once
#include <unordered_map>
#include <any>
#include <vector>

#include "lexer.h"
#include "parser.h"

std::unordered_map<Identifier, std::any> variables{};
std::unordered_map<Identifier, std::any> constants{};

struct Function
{
	std::vector<Node> nodes;
	Identifier id;
};
// Function written in C
struct CFunction
{
	std::any(*cfunctionPtr)(std::vector<TokenValue>);
	Identifier id;
};

void execute(std::vector<Node> nodes);