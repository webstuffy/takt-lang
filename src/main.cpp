#include <iostream>
#include "takt/takt.h"

#include <string>
#include <vector>

int main() 
{
    std::string code = "const lexExample = 30.198 + 10;";
    auto tokens = tokenize(code);
    auto nodes = parse(tokens);
    return 0;
}
