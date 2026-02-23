#include "calculator.h"

#include <cmath>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

void Calculator::giveEquation(std::string new_equation) {
    equation = new_equation;
}

double Calculator::getResult() {
    return result;
}

void Calculator::calculate() {

    std::vector<Token> equation_v = toTokens(toElements());
    convNegNum(equation_v);

    // for (const Token e : equation_v) printToken(e);

    if (!isValid(equation_v)) {
        std::cerr << "Error: Equation not valid\n";
        result = NAN;
        return;
    }

    Node *tree = buildExpressionTree(equation_v);

    result = evaluateTree(tree);

    deleteTree(tree);
}



std::vector<std::string> Calculator::toElements() {
    std::vector<std::string> equation_v;

    for (int i = 0; i < (int)equation.size(); i++) {
        if (equation[i] == ' ') continue;

        else if (isOp(equation[i])) {
            equation_v.push_back(std::string(1, equation[i]));

        } else if (equation[i] == '(' || equation[i] == ')') {
            equation_v.push_back(std::string(1, equation[i]));

        } else if (isDigit(equation[i])) {
            equation_v.push_back(getNumber(i));
            i--;

        } else { // variable or other
            std::string temp = "";
            while (i < (int)equation.size() && equation[i] != ' ' &&
                   equation[i] != '(' && equation[i] != ')' &&
                   equation[i] != '-' &&
                   !isOp(equation[i]) && !isDigit(equation[i])) {
                temp += equation[i];
                i++;
                if (equation[i - 1] == '_') break;
            }
            i--;
            equation_v.push_back(temp);
        }
    }
    return equation_v;
}

std::vector<Calculator::Token> Calculator::toTokens(const std::vector<std::string> &equation_v) {
    std::vector<Token> tokenEquation_v;
    for (const std::string &e : equation_v) {
        if ((int)e.size() >= 1 && isDigit(e[0])) tokenEquation_v.push_back(Token(num, std::stod(e)));
        else if (e == "(") tokenEquation_v.push_back(Token(obr));
        else if (e == ")") tokenEquation_v.push_back(Token(cbr));
        else if (e == "+") tokenEquation_v.push_back(Token(add));
        else if (e == "-") tokenEquation_v.push_back(Token(sub));
        else if (e == "*") tokenEquation_v.push_back(Token(mul));
        else if (e == "/") tokenEquation_v.push_back(Token(dev));
        else if (e == "^") tokenEquation_v.push_back(Token(pow));
        else if (e == "sqrt") tokenEquation_v.push_back(Token(sqrt));
        else if (e == "ln") tokenEquation_v.push_back(Token(ln));
        else if (e == "log") tokenEquation_v.push_back(Token(log));
        else if (e == "log_") tokenEquation_v.push_back(Token(logb));
        else if (e == "sin") tokenEquation_v.push_back(Token(sin));
        else if (e == "cos") tokenEquation_v.push_back(Token(cos));
        else if (e == "tan") tokenEquation_v.push_back(Token(tan));
        else tokenEquation_v.push_back(Token(invalid));
    }
    return tokenEquation_v;
}

void Calculator::convNegNum(std::vector<Token> &equation_v) {
    bool expectsNum = true;
    for (Token &e : equation_v) {
        if (e.type == sub && expectsNum) {
            e.type = neg;
            expectsNum = true;

        } else if (e.type == num || e.type == cbr || e.type == var) {
            expectsNum = false;

        } else if (isOp(e.type) || e.type == obr || isAdvOp(e.type)) {
            expectsNum = true;
        }
    }
}

bool Calculator::isValid(const std::vector<Token> &equation_v) {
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

Calculator::Node *Calculator::buildExpressionTree(const std::vector<Token> &equation_v) {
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

void Calculator::buildNode(std::stack<TokenType> &o_st, std::stack<Node *> &n_st) {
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
        result = NAN;
        return;
    }

    n_st.push(newNode);
}

double Calculator::evaluateTree(Node *node) {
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


double Calculator::solve(TokenType op, double n1, double n2) {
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

double Calculator::solve(TokenType op, double n) {
    if (op == neg) return -n;
    else if (op == ln) return std::log(n);
    else if (op == log) return std::log10(n);
    else if (op == sin) return std::sin(n);
    else if (op == cos) return std::cos(n);
    else if (op == tan) return std::tan(n);
    else if (op == sqrt) return std::sqrt(n);
    else return NAN;
}

void Calculator::deleteTree(Node *node) {
    if (node->left == nullptr && node->right == nullptr) delete node;
    if (node->left != nullptr) deleteTree(node->left);
    if (node->right != nullptr) deleteTree(node->right);
}


bool Calculator::isOp(std::string op) {
    return op == "+" || op == "-" || op == "*" || op == "/" || op == "^";
}
bool Calculator::isOp(TokenType op) {
    return op == add || op == sub || op == mul || op == dev || op == pow;
}
bool Calculator::isOp(char op) {
    return op == '+' || op == '-' || op == '*' || op == '/' || op == '^';
}

bool Calculator::isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool Calculator::isAdvOp(std::string op) {
    return op == "ln" || op == "log" || op == "log_" || op == "sin" || op == "cos" || op == "tan" || op == "sqrt";
}
bool Calculator::isAdvOp(TokenType op) {
    return op == ln || op == log || op == logb || op == sin || op == cos || op == tan || op == sqrt;
}
int Calculator::opPrec(std::string op) {
    if (op == "+" || op == "-") return 1;
    else if (op == "*" || op == "/") return 2;
    else if (op == "^") return 3;
    else if (isAdvOp(op)) return 100;
    else return -1;
}
int Calculator::opPrec(TokenType op) {
    if (op == add || op == sub) return 1;
    else if (op == mul || op == dev) return 2;
    else if (op == pow) return 3;
    else if (isAdvOp(op)) return 100;
    else if (op == neg) return 101;
    else return -1;
}
bool Calculator::isUnaryOp(TokenType op) {
    return op == neg || op == sqrt || op == ln || op == log || op == sin || op == cos || op == tan;
}
bool Calculator::isBinaryOp(TokenType op) {
    return op == add || op == sub || op == mul || op == dev || op == pow || op == logb;
}
std::string Calculator::getNumber(int &i) {
    std::string num;

    bool isFloating = false;
    if (equation[i] == '-') num += equation[i++];
    while (i < (int)equation.size() && (isDigit(equation[i]) || (equation[i] == '.' && !isFloating))) {
        if (equation[i] == '.') isFloating = true;
        num += equation[i++];
    }

    return num;
}


bool Calculator::isVar(std::string str) { return false; }
double Calculator::getVar(std::string var) { return NAN; }

void Calculator::printToken(Token e) {
    std::cout << " (";
    switch (e.type) {
    case num:
        std::cout << "num";
        break;
    case neg:
        std::cout << "neg";
        break;
    case obr:
        std::cout << "obr";
        break;
    case cbr:
        std::cout << "cbr";
        break;
    case add:
        std::cout << "add";
        break;
    case sub:
        std::cout << "sub";
        break;
    case mul:
        std::cout << "mul";
        break;
    case dev:
        std::cout << "dev";
        break;
    case pow:
        std::cout << "pow";
        break;
    case sqrt:
        std::cout << "sqrt";
        break;
    case ln:
        std::cout << "ln";
        break;
    case log:
        std::cout << "log";
        break;
    case logb:
        std::cout << "logb";
        break;
    case sin:
        std::cout << "sin";
        break;
    case cos:
        std::cout << "cos";
        break;
    case tan:
        std::cout << "tan";
        break;
    case var:
        std::cout << "var";
        break;
    case invalid:
        std::cout << "invalid";
        break;
    }
    std::cout << ")";

    if (e.type == num && e.number) std::cout << " -> " << *e.number;
    if (e.type == var && e.variable) std::cout << " -> " << *e.variable;
    std::cout << "\n";
}
