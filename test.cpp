#include <iostream>
#include <string>

#include "calculator.cpp"
#include "calculator.h"

int main() {

    std::string equation = "-1 --(-12) --13 +-1 -3";
    Calculator calc;
    calc.giveEquation(equation);
    calc.calculate();
    std::cout << calc.getResult() << std::endl;
}

