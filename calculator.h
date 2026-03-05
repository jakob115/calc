#pragma once

#include <optional>
#include <stack>
#include <string>
#include <vector>

class Calculator {

  private:
    enum TokenType {
        num,
        neg,
        obr,
        cbr,
        add,
        sub,
        mul,
        dev,
        pow,
        sqrt,
        ln,
        log,
        logb,
        sin,
        cos,
        tan,
        var,

        invalid
    };

    struct Token {
        TokenType type = invalid;
        std::optional<double> number = std::nullopt;
        std::optional<std::string> variable = std::nullopt;

        Token(TokenType tt, double n) {
            type = tt;
            number = n;
        }
        Token(TokenType tt, std::string var) {
            type = tt;
            variable = var;
        }
        Token(TokenType tt) {
            type = tt;
        }

        Token makeNum(double n) {
            return Token(num, n);
        }
        Token makeVar(std::string v) {
            return Token(var, v);
        }
        Token makeToken(TokenType t) {
            return Token(t);
        }
    };

    struct Node {
        Token t = Token(invalid);
        Node *left = nullptr;
        Node *right = nullptr;

        Node(Token token) { t = token; }
    };

    // variables
    std::string equation = "";
    double result = 0.0f;


    // Functions for calculate()
    std::vector<std::string> toElements();
    std::vector<Token> toTokens(const std::vector<std::string> &equation_v); // check
    void convNegNum(std::vector<Token> &equation_v);                         // check
    bool isValid(const std::vector<Token> &equation_v);                      // check
    Node *buildExpressionTree(const std::vector<Token> &equation_v);         // imlement neg number
    double evaluateTree(Node *node);                                         // convert optional to double
    void deleteTree(Node *node);

    // Utility functions
    bool isDigit(char c);
    bool isOp(char op);
    bool isOp(TokenType tt);
    bool isOp(std::string op);
    bool isAdvOp(TokenType tt);
    bool isAdvOp(std::string op);
    bool isVar(std::string str);    // not done
    double getVar(std::string var); // not done
    bool isBinaryOp(TokenType tt);  // not done
    bool isUnaryOp(TokenType tt);   // not done
    int opPrec(std::string op);
    int opPrec(TokenType tt);
    std::string getNumber(int &i);
    void buildNode(std::stack<TokenType> &o_st, std::stack<Node *> &n_st);
    double solve(TokenType op, double n1, double n2);
    double solve(TokenType op, double n);
    void printToken(Token e);

  public:
    void giveEquation(std::string equation);
    void calculate(); // not done
    double getResult();
};
