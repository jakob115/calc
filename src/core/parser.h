#pragma once

#include "node.h"
#include "token.h"

#include <iostream>
#include <stack>
#include <vector>

class Parser {

  private:
    bool isValid(const std::vector<Token> &equation_v);
    Node *buildExpressionTree(const std::vector<Token> &equation_v);
    void buildNode(std::stack<TokenType> &o_st, std::stack<Node *> &n_st);

    // Util functions
    bool isOp(TokenType tt);
    bool isAdvOp(TokenType tt);
    bool isUnaryOp(TokenType op);
    bool isBinaryOp(TokenType op);
    int opPrec(std::string op);
    int opPrec(TokenType tt);
    void toString(TokenType op);
    bool isRightAssociative(TokenType op);

  public:
    Node *parse(const std::vector<Token> &equation_v);
};
