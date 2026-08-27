#pragma once

#include "node.h"
#include "token.h"
#include "symbolTable.h"

#include <string>

class Evaluator {
  private:
    SymbolTable &symbolTable;

    double evaluateTree(Node *node);
    double solve(TokenType op, double n1, double n2);
    double solve(TokenType op, double n);

    // Util functions
    bool isUnaryOp(TokenType op);
    bool isBinaryOp(TokenType op);

  public:
    Evaluator(SymbolTable &table) : symbolTable(table) {}

    double evaluate(Node *node);
};
