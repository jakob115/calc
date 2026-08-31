#include "cliApp.h"
#include "../core/calculator.h"

#include <fstream>
#include <iostream>
#include <string>

void CliApp::run() {
    readySave();
    cli_newline();
    bool run = true;
    while (run) {
        char c;
        std::cin.get(c);
        if (c == '\n') {
            if (input == "quit" || input == "exit") {
                run = false;
                continue;
            } else if (input == "showVar") {
                printVariables(symbolTable.getAll());
            } else {
                try {
                    solve();
                    displayAnswer();
                    save();
                } catch (const std::runtime_error &e) {
                    std::cout << "Error: " << e.what() << std::endl;
                }
            }
            input = "";
            cli_newline();
        } else if (c == 0x1b) { // doesnt work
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

void CliApp::cli_newline() const {
    std::cout << "calc> ";
}

void CliApp::solve() {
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

void CliApp::readySave() const {
    std::ofstream hist(saveFileName, std::ios::trunc);
    hist.close();
}

void CliApp::save() const {
    std::ofstream hist(saveFileName, std::ios::app);
    hist << input << " (ans) " << answer << "\n";
    hist.close();
}

void CliApp::displayAnswer() const {
    std::cout << answer << '\n';
}

void CliApp::printVariables(const std::vector<std::pair<std::string, SymbolEntry>> &table_v) {
    for (const auto &[id, entry] : table_v) {
        std::cout << id << " = " << entry.value << " (const) " << (entry.isConst == true ? "true" : "false") << "\n";
    }
}
