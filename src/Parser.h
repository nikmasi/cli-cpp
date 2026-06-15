#pragma once

#include <vector>
#include "Token.h"
#include "AST.h"

// parser transform a flat token stream into an pipelineNode
class Parser {
public:
    Parser(const std::vector<Token>&);

    PipelineNode parse();
private:
    size_t _pos = 0;
    const std::vector<Token>& _tokens;

    const Token& current();
    void advance();

    CommandNode parseCommand();
};