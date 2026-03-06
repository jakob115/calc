#include "evaluate.h"

#include "node.h"
#include "token.h"

#include <cmath>
#include <iostream>

double Evaluator::evaluate(Node *node) {
    return evaluateTree(node);
}

double Evaluator::evaluateTree(Node *node) {
    if (node->left == nullptr && node->right == nullptr) {         // is leaf
        if (node->t.type == var) return getVar(*node->t.variable); // get value from variable
        else if (node->t.type == num) return *node->t.number;
        else {
            std::cout << "Error: Leaf not Var or Num\n";
            return NAN;
        }
    }
    if (isUnaryOp(node->t.type)) { // unary node
        return solve(node->t.type, evaluateTree(node->left));
    } else { // binary node
        return solve(node->t.type, evaluateTree(node->left), evaluateTree(node->right));
    }
}


double Evaluator::solve(TokenType op, double n1, double n2) {
    if (op == add) return n1 + n2;
    else if (op == sub) return n1 - n2;
    else if (op == mul) return n1 * n2;
    else if (op == dev)
        if (n2 == 0.0f) {
            std::cerr << "Error: Division by 0\n";
            return NAN;
        } else return n1 / n2;
    else if (op == pow) return std::pow(n1, n2);
    else if (op == logb)
        if (n2 == 1.0f) {
            std::cerr << "Error: Division by 0\n";
            return NAN;
        } else return std::log(n1) / std::log(n2);
    else return NAN;
}

double Evaluator::solve(TokenType op, double n) {
    if (op == neg) return -n;
    else if (op == ln) return std::log(n);
    else if (op == log) return std::log10(n);
    else if (op == sin) return std::sin(n);
    else if (op == cos) return std::cos(n);
    else if (op == tan) return std::tan(n);
    else if (op == sqrt) return std::sqrt(n);
    else return NAN;
}


// Util functions
bool Evaluator::isUnaryOp(TokenType op) {
    return op == neg || op == sqrt || op == ln || op == log || op == sin || op == cos || op == tan;
}
bool Evaluator::isBinaryOp(TokenType op) {
    return op == add || op == sub || op == mul || op == dev || op == pow || op == logb;
}
double Evaluator::getVar(std::string var) { return NAN; }
