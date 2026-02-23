#include "process.h"

#include <cmath>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

std::string calculate(std::string equation) {

    if (!isValid(equation)) return "Error: Invalid Equation";

    return std::to_string(calculateEquation(infix2postfix(equation)));
}

bool isOp(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

bool isOp(std::string c) {
    return c == "+" || c == "-" || c == "*" || c == "/" || c == "^";
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isValid(std::string equation) {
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
            while (i + 1 < eLen && isDigit(equation[i + 1])) i++;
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

int opPrec(std::string c) {
    if (c == "+" || c == "-")
        return 1;
    else if (c == "*" || c == "/")
        return 2;
    else if (c == "^")
        return 3;
    return -1;
}

std::string getNumberFromEquation(std::string equation, int &i) {
    // assumes equation is valid

    std::string num;

    while (isDigit(equation[i]) || equation[i] == '.') {
        num += equation[i++];
    }

    return num;
}

std::vector<std::string> infix2postfix(std::string infixEquation) {
    // Assumes infixEquation is valid
    
    int len = infixEquation.size();

    std::stack<std::string> s;
    std::vector<std::string> result;

    for (int i = 0; i < len; i++) {
        char c = infixEquation[i];

        if (isDigit(c)) {
            result.push_back(getNumberFromEquation(infixEquation, i));
        } else if (c == 'e') {
            s.push("e");
        } else if (c == 'p') {
            s.push("pi");
        } else if (c == 'l') { // log_a(b) == "ablog"
            std::string a, b;
            if (infixEquation[i + 1] == 'n') { // ln(a) -> log_e(a)
                a = "e";
                i += 2; // skip 'n' and '('
                b = getNumberFromEquation(infixEquation, i);
                i += 1; // skip ')'
            } else {    // log_a(b)
                i += 3; // skip 'o', 'g', _'
                a = getNumberFromEquation(infixEquation, i);
                i += 1; // skip '('
                b = getNumberFromEquation(infixEquation, i);
                i += 1; // skip ')'
            }
            result.push_back(a);
            result.push_back(b);
            result.push_back("log");
        } else if (c == '(') {
            s.push("(");
        } else if (c == ')') {
            while (!s.empty() && s.top() != "(") {
                result.push_back(s.top());
                s.pop();
            }
            s.pop();
        } else if (isOp(c)) {
            std::string str(1, c);

            while (!s.empty() && s.top() != "(" &&
                   opPrec(s.top()) >= opPrec(str) && c != '^') {
                result.push_back(s.top());
                s.pop();
            }
            s.push(str);
        } else
            continue;
    }

    while (!s.empty()) {
        result.push_back(s.top());
        s.pop();
    }

    return result;
}

double calcSimple(double a, std::string op, double b) {
    double result = -1;

    if (op == "+") {
        result = a + b;
    } else if (op == "-") {
        result = a - b;
    } else if (op == "*") {
        result = a * b;
    } else if (op == "/") {
        if (b == 0.0f) {
            std::cout << "Error: Division by 0\n";
            return result;
        }
        result = a / b;
    } else if (op == "^") { // check 0^0
        result = std::pow(a, b);
    } else if (op == "log") { // log_a(b)
        result = std::log(a) / std::log(b);
    }

    return result;
}

double calculateEquation(std::vector<std::string> postfixEquation) {

    std::stack<double> s;
    for (std::string e : postfixEquation) {
        if (!isOp(e) && e[0] != 'l')
            s.push(std::stof(e));
        else {

            std::string a, b, op;

            if (e[0] == 'l') {


                // handle log/ln
            } else {
                b = s.top();
                s.pop();
                a = s.top();
                s.pop();
                op = e;
            }

            double res = calcSimple(std::stof(a), op, std::stof(b));
            s.push(res);
        }
    }

    return s.top();
}
