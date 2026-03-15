#pragma once

#include <iostream>
#include <optional>

enum TokenType {
    tt_num,
    tt_neg,
    tt_obr,
    tt_cbr,
    tt_add,
    tt_sub,
    tt_mul,
    tt_dev,
    tt_pow,
    tt_sqrt,
    tt_ln,
    tt_log,
    tt_logb,
    tt_sin,
    tt_cos,
    tt_tan,
    tt_var,

    tt_invalid
};

struct Token {
    TokenType type = tt_invalid;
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
        return Token(tt_num, n);
    }
    Token makeVar(std::string v) {
        return Token(tt_var, v);
    }
    Token makeToken(TokenType t) {
        return Token(t);
    }
};
