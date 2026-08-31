#include "evaluate.h"

#include "node.h"
#include "symbolTable.h"
#include "token.h"
#include "utils.h"

#include <cmath>
#include <iostream>

double Evaluator::evaluate(Node *node) {
    return evaluateTree(node);
}

double Evaluator::evaluateTree(Node *node) {
    if (node->left == nullptr && node->right == nullptr) {                         // is leaf
        if (node->t.type == tt_id) return symbolTable.get(*node->t.identificator); // get val from id
        else if (node->t.type == tt_num) return *node->t.number;
        else throw std::runtime_error("Leaf not Var or Num" + toString(node->t.type));
    }
    if (isUnaryOp(node->t.type)) { // unary node
        return solve(node->t.type, evaluateTree(node->left));
    } else if (isBinaryOp(node->t.type)) { // binary node
        return solve(node->t.type, evaluateTree(node->left), evaluateTree(node->right));
    } else if (node->t.type == tt_assign) {
        double exp = evaluateTree(node->right);
        symbolTable.set(node->left->t.identificator.value(), exp);
        return exp;
    } else {
        throw std::runtime_error("Node not Unary, Binary or variable assignment" + toString(node->t.type));
    }
}


double Evaluator::solve(TokenType op, double n1, double n2) {
    if (op == tt_add) return n1 + n2;
    else if (op == tt_sub) return n1 - n2;
    else if (op == tt_mul) return n1 * n2;
    else if (op == tt_dev)
        if (n2 == 0.0f) {
            std::cerr << "Error: Division by 0\n";
            return NAN;
        } else return n1 / n2;
    else if (op == tt_pow) return std::pow(n1, n2);
    else if (op == tt_logb)
        if (n2 == 1.0f) {
            std::cerr << "Error: Division by 0\n";
            return NAN;
        } else return std::log(n1) / std::log(n2);
    else return NAN;
}

double Evaluator::solve(TokenType op, double n) {
    if (op == tt_neg) return -n;
    else if (op == tt_ln) return std::log(n);
    else if (op == tt_log) return std::log10(n);
    else if (op == tt_sin) return std::sin(n);
    else if (op == tt_cos) return std::cos(n);
    else if (op == tt_tan) return std::tan(n);
    else if (op == tt_sqrt) return std::sqrt(n);
    else return NAN;
}


// Util functions
bool Evaluator::isUnaryOp(TokenType op) {
    return op == tt_neg || op == tt_sqrt || op == tt_ln || op == tt_log || op == tt_sin || op == tt_cos || op == tt_tan;
}
bool Evaluator::isBinaryOp(TokenType op) {
    return op == tt_add || op == tt_sub || op == tt_mul || op == tt_dev || op == tt_pow || op == tt_logb;
}
