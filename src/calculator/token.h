#pragma once

#include <iostream>
#include <optional>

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
