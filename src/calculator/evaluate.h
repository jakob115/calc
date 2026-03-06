#pragma once

#include "node.h"
#include "token.h"

#include <string>

class Evaluator {
  private:
    double evaluateTree(Node *node);
    double solve(TokenType op, double n1, double n2);
    double solve(TokenType op, double n);

    // Util functions
    bool isUnaryOp(TokenType op);
    bool isBinaryOp(TokenType op);
    double getVar(std::string var); // NOT DONE

  public:
    double evaluate(Node *node);
};
