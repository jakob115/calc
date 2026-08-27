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
    std::cout << "tokens done\n";
    Node *tree = parser.parse(tokens);
    std::cout << "parsing done\n";
    result = evaluator.evaluate(tree);
    std::cout << "evaluating done\n";
}
