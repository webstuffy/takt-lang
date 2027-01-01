#include "parser.h"

inline bool isOpType(TokenType tt) {
	return tt == ADD || tt == SUB;
}

inline bool isLiteralOrIdent(TokenType tt) {
	return tt == NUMBER || tt == NIL || tt == IDENTIFIER;
}

std::vector<Node> parse(const std::vector<Token>& tokens)
{
	std::vector<Node> result;

	for (size_t i = 0; i < tokens.size(); ++i)
	{
		Token t = tokens[i];
		if (t.type == ADD && i > 1 && i + 1 < tokens.size())
		{
			result.emplace_back(OperationNode{
				tokens[i].value, tokens[i + 1].value, OperationNode::ADDITION
			});
			continue;
		}
		if (t.type == SUB && i > 1 && i + 1 < tokens.size())
		{
			result.emplace_back(OperationNode{
				tokens[i].value, tokens[i + 1].value, OperationNode::SUBTRACTION
			});
			continue;
		}
		if (t.type == NUMBER && !isOpType(tokens[i - 1].type) && isOpType(tokens[i + 1].type)) {
			result.emplace_back(ValueNode{t.value});
		}
		if ((t.type == VARIABLE_KEYWORD || t.type == CONSTANT_KEYWORD) && i + 3 < tokens.size())
		{
			if (tokens[i + 1].type == IDENTIFIER &&
				tokens[i + 2].type == ASSIGN_TO &&
				isLiteralOrIdent(tokens[i + 3].type))
			{
				bool isConst = (t.type == CONSTANT_KEYWORD);
				Identifier varName = {std::get<std::string>(tokens[i + 1].value)};

				bool hasOp = (i + 5 < tokens.size()) &&
							 isOpType(tokens[i + 4].type) &&
							 isLiteralOrIdent(tokens[i + 5].type);

				if (hasOp)
				{
					OperationNode::OpType kind = (tokens[i + 4].type == ADD)
						? OperationNode::ADDITION
						: OperationNode::SUBTRACTION;


					result.emplace_back(VarDeclNode{
						isConst,
						varName,
						OperationNode{
							ValueNode{tokens[i + 3].value}, // left operand, e.g. "3.4"
							ValueNode{tokens[i + 5].value}, // right operand, e.g. "0.6"
							kind
						}
					});

					i += 5; // loop's ++i moves to i + 6
				}
				else
				{
					result.emplace_back(VarDeclNode{
						isConst,
						varName,
						ValueNode{ tokens[i + 3].value } // e.g. "10"
					});

					i += 3; // loop's ++i moves to i + 4
				}

				continue;
			}
		}
	}

	return result;
}