#include "parser.h"

#include "node.h"
#include "token.h"
#include "utils.h"

#include <stack>
#include <stdexcept>
#include <vector>


Node *Parser::parse(const std::vector<Token> &equation_v) {
    if (!isValid(equation_v)) {
        throw std::runtime_error("invalid equation");
    }
    return buildExpressionTree(equation_v);
}

bool Parser::isValid(const std::vector<Token> &equation_v) {
    if (equation_v.size() == 0) return false;

    int openBrackets = 0;
    bool expectsOp = false;
    bool expectsNum = true;
    bool expectsOpenBracket = false;
    bool expectsNumThenOpenBracket = false;

    bool first = true;
    bool second = false;

    for (const Token &e : equation_v) {
        if (e.type == tt_obr) {
            openBrackets++;

            if (expectsOp && !expectsOpenBracket) return false;
            expectsOp = false;
            expectsNum = true;

            expectsOpenBracket = false;
            if (expectsNumThenOpenBracket) return false;

        } else if (e.type == tt_cbr) {
            if (openBrackets <= 0) return false;
            openBrackets--;

            if (expectsNum) return false;
            expectsOp = true;
            expectsNum = false;

            if (expectsOpenBracket) return false;
            if (expectsNumThenOpenBracket) return false;

        } else if (isOp(e.type)) {
            if (expectsNum) return false;
            expectsNum = true;
            expectsOp = false;

            if (expectsOpenBracket) return false;
            if (expectsNumThenOpenBracket) return false;

        } else if (e.type == tt_num || e.type == tt_id) {
            if (expectsOp) return false;
            expectsOp = true;
            expectsNum = false;

            if (expectsOpenBracket) return false;
            if (expectsNumThenOpenBracket) expectsOpenBracket = true;
            expectsNumThenOpenBracket = false;

            if (first && e.type == tt_id) second = true;

        } else if (e.type == tt_logb) { // <e>_n()
            if (expectsOp) return false;
            expectsOp = false;
            expectsNum = true;

            expectsNumThenOpenBracket = true;

            if (expectsOpenBracket) return false;

        } else if (isAdvOp(e.type)) { // <e>()
            if (expectsNumThenOpenBracket) return false;
            if (expectsOpenBracket) return false;
            expectsOpenBracket = true;

            if (expectsOp) return false;
            expectsOp = true;
            expectsNum = false;

        } else if (e.type == tt_neg) {
            if (expectsOp) return false;
            expectsOp = false;
            expectsNum = true;

            if (expectsOpenBracket) return false;
            if (expectsNumThenOpenBracket) return false;

        } else if (second && e.type == tt_assign) {
            // reset flags
            expectsOp = false;
            expectsNum = true;
            expectsOpenBracket = false;
            expectsNumThenOpenBracket = false;
        } else {
            return false;
        }

        if (!first && second) second = false;
        if (first) first = false;
    }

    if (openBrackets != 0) return false;

    return true;
}

Node *Parser::buildExpressionTree(const std::vector<Token> &equation_v) {
    std::stack<TokenType> o_st;
    std::stack<Node *> n_st;


    for (const Token &e : equation_v) {
        if (e.type == tt_obr) {
            o_st.push(e.type);

        } else if (isOp(e.type)) {
            while (!o_st.empty() && (isOp(o_st.top()) || isAdvOp(o_st.top()) || o_st.top() == tt_neg) &&
                   (isRightAssociative(e.type)
                        ? opPrec(e.type) <= opPrec(o_st.top()) // right associative is strict
                        : opPrec(e.type) <= opPrec(o_st.top()))) {
                buildNode(o_st, n_st);
            }
            o_st.push(e.type);

        } else if (e.type == tt_num || e.type == tt_id) {
            Node *newNode = new Node(e);
            n_st.push(newNode);
        } else if (isAdvOp(e.type) || e.type == tt_neg) {
            o_st.push(e.type);

        } else if (e.type == tt_cbr) {
            while (!o_st.empty() && o_st.top() != tt_obr) {
                buildNode(o_st, n_st);
            }
            o_st.pop();
        }
    }

    while (!o_st.empty()) {
        buildNode(o_st, n_st);
    }

    Node *root = n_st.top();
    return root;
}

void Parser::buildNode(std::stack<TokenType> &o_st, std::stack<Node *> &n_st) {
    TokenType op = o_st.top();
    o_st.pop();
    Node *newNode = new Node(op);

    if (!isRightAssociative(op)) { // left associative
        if (isUnaryOp(op)) {       // 1 child
            Node *left = n_st.top();
            n_st.pop();
            newNode->left = left;
        } else if (isBinaryOp(op)) { // 2 children
            Node *right = n_st.top();
            n_st.pop();
            Node *left = n_st.top();
            n_st.pop();

            newNode->left = left;
            newNode->right = right;
        } else {
            throw std::runtime_error("Operator not Unary or Binary: " + toString(op));
        }
    } else {                 // right associative
        if (isUnaryOp(op)) { // 1 child
            Node *right = n_st.top();
            n_st.pop();
            newNode->right = right;
        } else if (isBinaryOp(op)) { // 2 children
            Node *right = n_st.top();
            n_st.pop();
            Node *left = n_st.top();
            n_st.pop();

            newNode->left = left;
            newNode->right = right;
        } else {
            throw std::runtime_error("Operator not Unary or Binary: " + toString(op));
        }
    }

    n_st.push(newNode);
}

void Parser::freeTree(Node *node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}


/*
 * Util functions
 */

int Parser::opPrec(TokenType op) {
    if (op == tt_assign) return 0;
    if (op == tt_add || op == tt_sub) return 1;
    else if (op == tt_mul || op == tt_dev) return 2;
    else if (op == tt_neg) return 3;
    else if (op == tt_pow) return 4;
    else if (isAdvOp(op)) return 100;
    else return -1;
}
bool Parser::isOp(TokenType op) {
    return op == tt_add || op == tt_sub || op == tt_mul || op == tt_dev || op == tt_pow || op == tt_assign;
}
bool Parser::isAdvOp(TokenType op) {
    return op == tt_ln || op == tt_log || op == tt_logb || op == tt_sin || op == tt_cos || op == tt_tan || op == tt_sqrt;
}
bool Parser::isUnaryOp(TokenType op) {
    return op == tt_neg || op == tt_sqrt || op == tt_ln || op == tt_log || op == tt_sin || op == tt_cos || op == tt_tan;
}
bool Parser::isBinaryOp(TokenType op) {
    return op == tt_add || op == tt_sub || op == tt_mul || op == tt_dev || op == tt_pow || op == tt_logb || op == tt_assign;
}
bool Parser::isRightAssociative(TokenType op) {
    return op == tt_pow;
}
