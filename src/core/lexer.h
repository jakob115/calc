#pragma once

#include "token.h"

#include <string>
#include <vector>

class Lexer {

  private:
    std::vector<std::string> toElements(const std::string &equation);
    std::vector<Token> toTokens(const std::vector<std::string> &equation_v);
    void convNegNum(std::vector<Token> &equation_v);

    // Util functions
    bool isDigit(char c);
    bool isOp(char op);
    bool isOp(TokenType tt);
    bool isOp(std::string op);
    bool isAdvOp(TokenType tt);
    bool isAdvOp(std::string op);
    bool isVar(const std::string &var);
    bool isAlphabetical(char c);
    std::string getNumber(int &i, const std::string &equation);

  public:
    std::vector<Token> tokenize(const std::string &equation);
};
