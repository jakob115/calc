#pragma once

#include <iostream>
#include <optional>

enum TokenType {
    tt_num,
    tt_id,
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

    tt_assign, // variable assignment

    tt_invalid
};

struct Token {
    TokenType type = tt_invalid;
    std::optional<double> number = std::nullopt;
    std::optional<std::string> identificator = std::nullopt;

    Token(double n) {
        type = tt_num;
        number = n;
    }
    Token(std::string id) {
        type = tt_id;
        identificator = id;
    }
    Token(TokenType tt) {
        type = tt;
    }
};
