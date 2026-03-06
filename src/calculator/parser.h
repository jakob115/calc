#pragma once

#include "token.h"
#include "node.h"

#include <iostream>
#include <vector>
#include <stack>

class Parser {

  private:
    bool isValid(const std::vector<Token> &equation_v);
    Node *buildExpressionTree(const std::vector<Token> &equation_v);
    void buildNode(std::stack<TokenType> &o_st, std::stack<Node *> &n_st);

    // Util functions
    int opPrec(std::string op);
    int opPrec(TokenType tt);

  public:
    Node *parse(const std::vector<Token> &equation_v);
};
