#include <iostream>
#include <string>

#include "calculator.cpp"
#include "calculator.h"

int main() {

    std::string equation = "";
    std::cin >> equation;
    Calculator calc;
    calc.giveEquation(equation);
    calc.calculate();
    std::cout << calc.getResult() << std::endl;
}

