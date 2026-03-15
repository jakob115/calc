#include "lexer.h"

#include "token.h"

#include <vector>

std::vector<Token> Lexer::tokenize(const std::string &equation) {
    return toTokens(toElements(equation));
}

std::vector<std::string> Lexer::toElements(const std::string &equation) {
    std::vector<std::string> equation_v;

    for (int i = 0; i < (int)equation.size(); i++) {
        if (equation[i] == ' ') continue;

        else if (isOp(equation[i])) {
            equation_v.push_back(std::string(1, equation[i]));

        } else if (equation[i] == '(' || equation[i] == ')') {
            equation_v.push_back(std::string(1, equation[i]));

        } else if (isDigit(equation[i])) {
            equation_v.push_back(getNumber(i, equation));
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

std::vector<Token> Lexer::toTokens(const std::vector<std::string> &equation_v) {
    std::vector<Token> tokenEquation_v;
    for (const std::string &e : equation_v) {
        if ((int)e.size() >= 1 && isDigit(e[0])) tokenEquation_v.push_back(Token(tt_num, std::stod(e)));
        else if (e == "(") tokenEquation_v.push_back(Token(tt_obr));
        else if (e == ")") tokenEquation_v.push_back(Token(tt_cbr));
        else if (e == "+") tokenEquation_v.push_back(Token(tt_add));
        else if (e == "-") tokenEquation_v.push_back(Token(tt_sub));
        else if (e == "*") tokenEquation_v.push_back(Token(tt_mul));
        else if (e == "/") tokenEquation_v.push_back(Token(tt_dev));
        else if (e == "^") tokenEquation_v.push_back(Token(tt_pow));
        else if (e == "sqrt") tokenEquation_v.push_back(Token(tt_sqrt));
        else if (e == "ln") tokenEquation_v.push_back(Token(tt_ln));
        else if (e == "log") tokenEquation_v.push_back(Token(tt_log));
        else if (e == "log_") tokenEquation_v.push_back(Token(tt_logb));
        else if (e == "sin") tokenEquation_v.push_back(Token(tt_sin));
        else if (e == "cos") tokenEquation_v.push_back(Token(tt_cos));
        else if (e == "tan") tokenEquation_v.push_back(Token(tt_tan));
        else tokenEquation_v.push_back(Token(tt_invalid));
    }

    convNegNum(tokenEquation_v);
    return tokenEquation_v;
}

void Lexer::convNegNum(std::vector<Token> &equation_v) {
    bool expectsNum = true;
    for (Token &e : equation_v) {
        if (e.type == tt_sub && expectsNum) {
            e.type = tt_neg;
            expectsNum = true;

        } else if (e.type == tt_num || e.type == tt_cbr || e.type == tt_var) {
            expectsNum = false;

        } else if (isOp(e.type) || e.type == tt_obr || isAdvOp(e.type)) {
            expectsNum = true;
        }
    }
}


// Util functions
bool Lexer::isDigit(char c) {
    return c >= '0' && c <= '9';
}
bool Lexer::isOp(std::string op) {
    return op == "+" || op == "-" || op == "*" || op == "/" || op == "^";
}
bool Lexer::isOp(TokenType op) {
    return op == tt_add || op == tt_sub || op == tt_mul || op == tt_dev || op == tt_pow;
}
bool Lexer::isOp(char op) {
    return op == '+' || op == '-' || op == '*' || op == '/' || op == '^';
}
bool Lexer::isAdvOp(std::string op) {
    return op == "ln" || op == "log" || op == "log_" || op == "sin" || op == "cos" || op == "tan" || op == "sqrt";
}
bool Lexer::isAdvOp(TokenType op) {
    return op == tt_ln || op == tt_log || op == tt_logb || op == tt_sin || op == tt_cos || op == tt_tan || op == tt_sqrt;
}
std::string Lexer::getNumber(int &i, const std::string &equation) {
    std::string num;

    bool isFloating = false;
    if (equation[i] == '-') num += equation[i++];
    while (i < (int)equation.size() && (isDigit(equation[i]) || (equation[i] == '.' && !isFloating))) {
        if (equation[i] == '.') isFloating = true;
        num += equation[i++];
    }

    return num;
}
bool Lexer::isVar(std::string str) { return false; }
