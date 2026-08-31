#include "calculatorApp.h"
#include "../core/calculator.h"

#include <fstream>
#include <iostream>
#include <string>

void CalculatorApp::run() {
    readySave();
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
                save();
            }
            input = "";
            cli_newline();
        } else if (c == 0x1b) {
            std::cin.get(c);
            if (c == '[' || c == 'O') {
                std::cin.get(c);
                if (c == 'A') {
                    // getPrevInput();
                    std::cout << "down";
                } else if (c == 'B') {
                    // getNextInput();
                    std::cout << "down";
                } else if (c == 'C') {
                    continue;
                } else if (c == 'D') {
                    continue;
                }
            }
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

void CalculatorApp::readySave() const {
    std::ofstream hist(saveFileName, std::ios::trunc);
    hist.close();
}

void CalculatorApp::save() const {
    std::ofstream hist(saveFileName, std::ios::app);
    hist << input << " (ans) " << answer << "\n";
    hist.close();
}

void CalculatorApp::displayAnswer() const {
    std::cout << answer << '\n';
}

void CalculatorApp::printVariables(const std::vector<std::pair<std::string, SymbolEntry>> &table_v) {
    for (const auto &[id, entry] : table_v) {
        std::cout << id << " = " << entry.value << " (const) " << (entry.isConst == true ? "true" : "false") << "\n";
    }
}
