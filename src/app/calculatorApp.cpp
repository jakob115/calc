#include "calculatorApp.h"
#include "../calculator/calculator.h"

#include <iostream>
#include <string>



void CalculatorApp::run() {
    cli_newline();
    while (true) {
        char c;
        std::cin.get(c);
        if (c == '\n') {
            int r = processInput();
            if (r) return;
            cli_newline();
        } else input += c;
    }
}

void CalculatorApp::cli_newline() const {
    std::cout << "calc> ";
}

int CalculatorApp::processInput() {

    switch (determineType()) {
    case inputType_exit:
        return 1;
        break;

    case inputType_save:
        return 2;
        break;

    case inputType_var:
        break;

    default: // is equation
        solve();
        displayAnswer();
    }

    input = "";
    return 0;
}

CalculatorApp::inputType CalculatorApp::determineType() const {
    return inputType_equation;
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
}

void CalculatorApp::displayAnswer() const {
    std::cout << answer << '\n';
}

void save() {}

void saveVar() {}
