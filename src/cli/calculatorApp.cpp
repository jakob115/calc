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
            if (input == "showVar") {
                printVariables(symbolTable.getAll());
            } else {
                solve();
                displayAnswer();
            }
            input = "";
            cli_newline();
        } else input += c;
    }
}

void CalculatorApp::cli_newline() const {
    std::cout << "calc> ";
}

void CalculatorApp::solve() {
    Calculator calc(symbolTable);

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

void CalculatorApp::printVariables(const std::vector<std::pair<std::string, SymbolEntry>> &table_v) {
    for (const auto &[id, entry] : table_v) {
        std::cout << id << " = " << entry.value << " (const) " << (entry.isConst == true ? "true" : "false") << "\n";
    }
}
