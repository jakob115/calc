#pragma once

#include <string>
#include <vector>

std::string calculate(std::string infixEquation);

bool isOp(char c);

bool isOp(std::string c);

bool isDigit(char c);

bool isValid(std::string equation);

std::vector<std::string> infix2postfix(std::string infixEquation);

double calculateEquation(std::vector<std::string> postfixEquation);
