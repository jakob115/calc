#pragma once

#include "symbolTable.h"

#include <string>

class Calculator {

  private:
    std::string equation = "";
    double result = 0.0f;
    SymbolTable &symbolTable;

  public:
    Calculator(SymbolTable &table) : symbolTable(table) {}

    void giveEquation(std::string equation);
    void calculate();
    double getResult();
};
