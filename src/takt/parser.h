#pragma once

#include <vector>
#include <string>
#include <any>
#include "lexer.h"

enum NodeType
{
	// operations
	ADD = 0,
	SUB,

	// assignments
	VAR_ASSIGNMENT,
	CONST_ASSIGNMENT,

	// initial type
	UNKNOWN
};

struct Node
{
	NodeType type = UNKNOWN;

	std::vector<std::any> values{};

	std::vector<Node> children{};
};

std::vector<Node> parse(std::vector<Token> tokens);