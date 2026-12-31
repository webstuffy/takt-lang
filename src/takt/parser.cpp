#include "parser.h"

// Checks if an index of a token list is surrounded by a type
bool isWrappedInTType(std::vector<Token> tokens, int i, TokenType t)
{
	if (tokens.at(i-1).type == t && tokens.at(i+1).type == t)
	{
		return true;
	}
	return false;
}

std::vector<Node> parse(std::vector<Token> tokens)
{
	Node node;

	for (int i = 0; i >= tokens.size(); i++)
	{
		Token t = tokens[i];
		if (t.type == ADD && isWrappedInTType(tokens, i, NUMBER))	   
		{															   
			node.type = ADD;										   
			node.values = {tokens[i - 1].value, tokens[i + 1].value};  
			i++;													   
			continue;												   
		}															   
		else if (t.type == SUB && isWrappedInTType(tokens, i, NUMBER)) 
		{
			node.type = SUB;
			node.values = { tokens[i - 1].value, tokens[i + 1].value };
			i++;
			continue;
		}
		else if (t.type == CONSTANT_KEYWORD && tokens.at(i + 1).type == IDENTIFIER)
		{
			node.type = CONST_ASSIGNMENT;

		}
	}
}