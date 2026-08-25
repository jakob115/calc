#include "calculatorApp.h"
#include "../core/calculator.h"

#include <iostream>
#include <string>

void CalculatorApp::run() {
    cli_newline();
    while (true) {
        char c;
        std::cin.get(c);
        if (c == '\n') {
            solve();
            displayAnswer();
            cli_newline();
        } else input += c;
    }
}

void CalculatorApp::cli_newline() const {
    std::cout << "calc> ";
}

void CalculatorApp::solve() {
    Calculator calc;
    
    calc.giveEquation(input);
    calc.calculate();
    double ansDouble = calc.getResult();
    
    if ((int)ansDouble == ansDouble) {
        answer = std::to_string((int)ansDouble);
    } else {
        answer = std::to_string(ansDouble);
    }

    input = "";
}

void CalculatorApp::displayAnswer() const {
    std::cout << answer << '\n';
}

