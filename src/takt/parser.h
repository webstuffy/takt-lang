#pragma once

#include <vector>
#include <string>
#include <any>
#include "lexer.h"


struct Identifier {
	std::string id;
	Identifier(std::string id) : id(id)
	{
	}
};


struct ValueNode
{
	TokenValue lval;
};

struct OperationNode
{
	ValueNode lval, rval = {0.l};
	enum OpType { ADDITION, SUBTRACTION } operation;
};

struct VarDeclNode
{
	bool isConst;
	Identifier id;
	std::variant<ValueNode, OperationNode> value;
};



using Node = std::variant<OperationNode, ValueNode, VarDeclNode>;

std::vector<Node> parse(std::vector<Token> tokens);