#include "calculator.h"

#include <cmath>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

bool Calculator::isValid() {
    int eLen = equation.size();
    int openBrackets = 0;
    bool expectOperand = true;

    for (int i = 0; i < eLen; i++) {
        char c = equation[i];

        if (c == ' ') {
            continue;
        } else if (c == '(') {
            if (!expectOperand) return false;
            openBrackets++;
        } else if (c == ')') {
            if (expectOperand) return false;
            openBrackets--;
            if (openBrackets < 0) return false;
            expectOperand = false; // (2)3 is not correct
        } else if (isOp(c)) {
            if (expectOperand) return false;
            expectOperand = true;
        } else if (isDigit(c)) {
            if (!expectOperand) return false;
            bool period = false;
            while (i + 1 < eLen && (isDigit(equation[i + 1]) || (!period && equation[i + 1] == '.'))) {
                i++;
                if (equation[i + 1] == '.') period = true;
            }
            expectOperand = false;
        } else if (c == 'e') {
            if (!expectOperand) return false;
            expectOperand = false;
        } else if (c == 'p') { // pi
            if (!expectOperand) return false;
            expectOperand = false;
            if (i + 1 >= eLen || equation[i + 1] != 'i') return false;
            i++;
        } else if (c == 'l') { // log or ln. (counts as a number)
            if (!expectOperand) return false;
            expectOperand = true;

            if (i + 1 < eLen && equation[i + 1] == 'n') {
                i++; // ln
                if (i + 1 >= eLen || equation[i + 1] != '(') return false;
                i++; // ln(
                openBrackets++;
            } else if (i + 2 < eLen && equation[i + 1] == 'o' && equation[i + 2] == 'g') {
                i += 2; // log

                if (i + 1 >= eLen || equation[i + 1] != '_') return false;
                i++; // log_

                if (i + 1 >= eLen || !isDigit(equation[i + 1])) return false;
                i++;                                                  // log_1
                while (i + 1 < eLen && isDigit(equation[i + 1])) i++; // log_123

                if (i + 1 >= eLen || equation[i + 1] != '(') return false;
                i++; // log_123(
                openBrackets++;

            } else
                return false;
        } else
            return false;
    }

    if (openBrackets != 0 || expectOperand) return false;

    return true;
}



std::vector<Calculator::EquationElement> Calculator::infix2postfix() {
    // Assumes infixEquation is valid

    int len = equation.size();

    std::stack<std::string> s;
    std::vector<EquationElement> res;

    for (int i = 0; i < len; i++) {
        char c = equation[i];
        EquationElement e;

        if (isDigit(c)) {
            e.number = std::stod(getNumber(i));
            i--;
            res.push_back(e);
        } else if (c == 'e') {
            s.push("e");
        } else if (c == 'p') {
            s.push("pi");
        } else if (c == 'l') { // log_a(b) == "a b l"
            e.op = 'l';
            i += 1; // skip 'l'

            EquationElement a, b;
            if (equation[i] == 'n') { // ln(a) -> log_e(a)
                a.number = std::exp(1);
                i += 2; // skip 'n' and '('
                b.number = std::stod(getNumber(i));
                i += 1; // skip ')'
            } else {    // log_a(b)
                i += 3; // skip 'o', 'g', _'
                a.number = std::stod(getNumber(i));
                i += 1; // skip '('
                b.number = std::stod(getNumber(i));
                i += 1; // skip ')'
            }
            res.push_back(a);
            res.push_back(b);
            res.push_back(e);
        } else if (c == '(') {
            s.push("(");
        } else if (c == ')') {
            while (!s.empty() && s.top() != "(") {
                char cOp = s.top()[0];
                if (isOp(cOp)) {
                    e.op = cOp;
                } else {
                    e.number = std::stod(s.top());
                }

                res.push_back(e);
                s.pop();
            }
            s.pop();
        } else if (isOp(c)) {

            while (!s.empty() && s.top() != "(" &&
                   opPrec(s.top()[0]) >= opPrec(c) && c != '^') {

                char cOp = (s.top())[0];
                e.op = cOp;
                res.push_back(e);
                s.pop();
            }

            std::string str(1, c);
            s.push(str);
        } else
            continue;
    }

    while (!s.empty()) {
        EquationElement e;
        char cOp = s.top()[0];
        if (isOp(cOp)) {
            e.op = cOp;
        } else {
            e.number = std::stod(s.top());
        }
        res.push_back(e);
        s.pop();
    }

    return res;
}

bool Calculator::isOp(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

bool Calculator::isDigit(char c) {
    return c >= '0' && c <= '9';
}

int Calculator::opPrec(char c) {
    if (c == '+' || c == '-')
        return 1;
    else if (c == '*' || c == '/')
        return 2;
    else if (c == '^')
        return 3;
    return -1;
}

std::string Calculator::getNumber(int &i) {
    // Assumes equation is valid

    std::string num;

    while (i < (int)equation.size() && (isDigit(equation[i]) || equation[i] == '.')) {
        num += equation[i++];
    }

    return num;
}

double Calculator::calcSimple(double a, char op, double b) {
    if (op == '+') {
        return a + b;
    } else if (op == '-') {
        return a - b;
    } else if (op == '*') {
        return a * b;
    } else if (op == '/') {
        if (b == 0.0f) {
            std::cerr << "Error: Division by 0\n";
            return NAN;
        }
        return a / b;
    } else if (op == '^') { // check 0^0
        return std::pow(a, b);
    } else if (op == 'l') { // log_a(b)
        double la = std::log(a);
        double lb = std::log(b);
        if (lb == 0.0f) {
            std::cerr << "Error: Division by 0\n";
            return NAN;
        }

        return lb / la;
    } else {
        std::cerr << "Error: Unrecognised operator\n";
        return NAN;
    }
}

void Calculator::calculate() {

    if (!isValid()) {
        std::cerr << "Error: Equation not valid\n";
        result = NAN;
        return;
    }

    std::vector<EquationElement> postfix = infix2postfix();

    std::stack<double> s;
    for (EquationElement e : postfix) {
        if (e.op == '\0')
            s.push(e.number);
        else {
            double b = s.top();
            s.pop();
            double a = s.top();
            s.pop();
            char op = e.op;

            double res = calcSimple(a, op, b);
            s.push(res);
        }
    }

    result = s.top();
}

void Calculator::giveEquation(std::string infixEquation) {
    equation = infixEquation;
}

double Calculator::getResult() {
    return result;
}
