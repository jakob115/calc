#include "calculator.h"

#include "evaluate.h"
#include "lexer.h"
#include "parser.h"

void Calculator::giveEquation(std::string new_equation) {
    equation = new_equation;
}

double Calculator::getResult() {
    return result;
}

void Calculator::calculate() {

    Lexer lexer;
    Parser parser;
    Evaluator evaluator(symbolTable);

    std::vector<Token> tokens = lexer.tokenize(equation);
    Node *tree = parser.parse(tokens);
    result = evaluator.evaluate(tree);
    parser.freeTree(tree);
}
