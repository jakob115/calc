#pragma once

#include "../core/symbolTable.h"

#include <mutex>
#include <raylib.h>
#include <string>
#include <thread>
#include <vector>

class CalculatorApp {
  public:
    void run();

  private:
    std::string saveFileName = "data/history.txt";

    std::string input = "";
    std::string answer = "";

    SymbolTable symbolTable;


    // Functions
    void cli_newline() const;
    void displayAnswer() const;
    void printVariables(const std::vector<std::pair<std::string, SymbolEntry>> &table_v);

    void solve();
    void save() const;
    void readySave() const;
};
