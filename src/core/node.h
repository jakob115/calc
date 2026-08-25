#pragma once

#include "token.h"

struct Node {
    Token t = Token(tt_invalid);
    Node *left = nullptr;
    Node *right = nullptr;

    Node(Token token) { t = token; }
};
