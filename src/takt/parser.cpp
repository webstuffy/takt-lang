#include "parser.h"

#pragma region Helpers
// Helper: builds a child Node for the initializer (either a single value or `a + b` / `a - b`)
static bool isStopToken(TokenType type)
{
	return type == ENDL || type == ENDF;
}

// Checks if an index of a token list is surrounded by a type
inline bool isWrappedInTType(const std::vector<Token>& tokens, std::size_t i, TokenType t)
{
	if (i == 0 || i + 1 >= tokens.size())
	{
		return false;
	}
	return tokens[i - 1].type == t && tokens[i + 1].type == t;
}

inline Node makeLiteral(const Token& value)
{
	Node n{};
	n.type = SINGLE_VALUE;
	n.values.push_back(value.value);
	return n;
}
inline Node makeVarDefinitionNode(bool isConst, const Token& identToken, Node initializer)
{
	Node node{};
	node.type = isConst ? CONST_ASSIGNMENT : VAR_ASSIGNMENT;
	node.values.push_back(identToken.value); // ID lives in values, not as a child Node
	node.children.push_back(std::move(initializer));
	return node;
}

inline bool isValType(const Token& t)
{
	if (t.type == NUMBER || t.type == NIL) { return true; } return false;
}

inline bool isOpType(Token& t)
{
	if (t.type == ADD || t.type == SUB) { return true; } return false;
}
inline NodeType nodeTypeFromTokenType(TokenType t)
{
	switch (t)
	{
	case ADD:
		return ADDITION;
	case SUB:
		return SUBTRACTION;
	default:
		return UNKNOWN;
	}
}
#pragma endregion


std::vector<Node> parse(std::vector<Token> tokens)
{
	Node node;
	std::vector<Node> result;

	for (int i = 0; (size_t)i < tokens.size(); ++i)
	{
		Token t = tokens[i];
		if (t.type == ADDITION && isWrappedInTType(tokens, i, NUMBER))	   
		{															   
			node.type = ADDITION;										   
			node.values = {tokens[i - 1].value, tokens[i + 1].value};  
			i++;													   
			result.push_back(node);
			node = {};
			continue;
		}															   
		else if (t.type == SUB && isWrappedInTType(tokens, i, NUMBER)) 
		{
			node.type = SUBTRACTION;
			node.values = { tokens[i - 1].value, tokens[i + 1].value };
			i++;
			result.push_back(node);
			node = {};
			continue;
		}
		else if (
			(t.type == CONSTANT_KEYWORD || t.type == VARIABLE_KEYWORD) &&
			i + 3 < (int)tokens.size()) 
		{
			if (tokens[i+1].type == IDENTIFIER && tokens[i+2].type == ASSIGN_TO && isValType(tokens[i+3]))
			{
				bool isOp = false; // Check if anything is being calculated at definition
				if (tokens.size() > i + 5) 
				{ 
					isOp = true;
					if (!isOpType(tokens[i + 4]))
					{
						isOp = false;
					}
				};
				node = isOp ? makeVarDefinitionNode(
					t.type == CONSTANT_KEYWORD, tokens[i + 1], Node{ SINGLE_VALUE,{ tokens[i + 3] } }
				) : makeVarDefinitionNode(
					t.type == CONSTANT_KEYWORD, tokens[i + 1], Node{
						nodeTypeFromTokenType(t.type),{ tokens[i + 3], tokens[i + 5]
				} });
				result.push_back(node);
				node = {};
				i += isOp ? 2 : 4;
			}
		}
	}

	return result;
}
