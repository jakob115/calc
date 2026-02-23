#pragma once

#include <string>
#include <vector>

class Calculator {
  private:
    std::string equation;
    double result;

    struct EquationElement {
        double number;
        char op = '\0';
    };

  private:
    // Functions for calculate()
    bool isValid();
    std::vector<EquationElement> infix2postfix();

    // Small utility functions
    bool isOp(char c);
    bool isDigit(char c);
    int opPrec(char c);
    std::string getNumber(int &i);
    double calcSimple(double a, char op, double b);

  public:
    void giveEquation(std::string equation);
    void calculate();
    double getResult();
};

