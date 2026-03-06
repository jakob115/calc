#include "parser.h"

#include "token.h"
#include "node.h"

#include <iostream>
#include <string>
#include <vector>
#include <stack>



Node *Parser::parse(const std::vector<Token> &equation_v) {
    if (!isValid(equation_v)) {
        std::cerr << "Error: Equation not valid\n";
        return nullptr;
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

    for (const Token &e : equation_v) {
        if (e.type == obr) {
            openBrackets++;

            if (expectsOp && !expectsOpenBracket) return false;
            expectsOp = false;
            expectsNum = true;

            expectsOpenBracket = false;
            if (expectsNumThenOpenBracket) return false;

        } else if (e.type == cbr) {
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

        } else if (e.type == num || e.type == var) {
            if (expectsOp) return false;
            expectsOp = true;
            expectsNum = false;

            if (expectsOpenBracket) return false;
            if (expectsNumThenOpenBracket) expectsOpenBracket = true;
            expectsNumThenOpenBracket = false;

        } else if (e.type == logb) { // <e>_n()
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

        } else if (e.type == neg) {
            if (expectsOp) return false;
            expectsOp = false;
            expectsNum = true;

            if (expectsOpenBracket) return false;
            if (expectsNumThenOpenBracket) return false;

        } else {
            return false;
        }
    }

    if (openBrackets != 0) return false;

    return true;
}

Node *Parser::buildExpressionTree(const std::vector<Token> &equation_v) {
    std::stack<TokenType> o_st;
    std::stack<Node *> n_st;


    for (const Token &e : equation_v) {
        if (e.type == obr) {
            o_st.push(e.type);

        } else if (isOp(e.type)) {
            while (!o_st.empty() && (isOp(o_st.top()) || isAdvOp(o_st.top()) || o_st.top() == neg) &&
                   (opPrec(e.type) <= opPrec(o_st.top()))) {
                buildNode(o_st, n_st);
            }
            o_st.push(e.type);

        } else if (e.type == num || e.type == var) {
            Node *newNode = new Node(e);
            n_st.push(newNode);

        } else if (isAdvOp(e.type) || e.type == neg) {
            o_st.push(e.type);

        } else if (e.type == cbr) {
            while (!o_st.empty() && o_st.top() != obr) {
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

    if (isUnaryOp(op)) { // 1 child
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
        std::cerr << "Error: Operator not Unary or Binary.\n";
        return;
    }

    n_st.push(newNode);
}

// Util functions
int Parser::opPrec(std::string op) {
    if (op == "+" || op == "-") return 1;
    else if (op == "*" || op == "/") return 2;
    else if (op == "^") return 3;
    else if (isAdvOp(op)) return 100;
    else return -1;
}
int Parser::opPrec(TokenType op) {
    if (op == add || op == sub) return 1;
    else if (op == mul || op == dev) return 2;
    else if (op == pow) return 3;
    else if (isAdvOp(op)) return 100;
    else if (op == neg) return 101;
    else return -1;
}
