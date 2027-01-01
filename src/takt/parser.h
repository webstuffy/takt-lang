#pragma once

#include <vector>
#include <string>
#include <any>
#include "lexer.h"

enum NodeType
{
	// operations
	ADDITION = 0,
	SUBTRACTION,
	SINGLE_VALUE,

	// assignments
	VAR_ASSIGNMENT,
	CONST_ASSIGNMENT,

	// initial type
	UNKNOWN
};

struct Identifier {
	std::string id;
	Identifier(std::string id) : id(id)
	{
	}
};

struct Node
{
	NodeType type = UNKNOWN;

	std::vector<std::any> values{};

	std::vector<Node> children{};
};

std::vector<Node> parse(std::vector<Token> tokens);