#include <iostream>
using namespace std;

bool isOp(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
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

        if (c == '(') {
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


#include <fstream>
#include <string>

int main() {
    std::ifstream in("input.txt");
    if (!in) {
        std::cerr << "Failed to open file\n";
        return 1;
    }

    int i = 0;
    std::string line;
    while (std::getline(in, line)) {
        cout << "Eq" << i << ": " << line << " is " << isValid(line) << endl;
        i++;
    }
}
