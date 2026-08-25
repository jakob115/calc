#pragma once

#include <string>

class Calculator {

  private:
    std::string equation = "";
    double result = 0.0f;

  public:
    void giveEquation(std::string equation);
    void calculate(); // not done
    double getResult();
};
