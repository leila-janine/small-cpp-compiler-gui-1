#include "AST.h"

// Only implement the non-defaulted destructors

BinaryOperation::~BinaryOperation() {
    delete left;
    delete right;
}

FunctionDeclaration::~FunctionDeclaration() {
    delete body;
    for (auto param : params) {
        delete param;
    }
}

Program::~Program() {
    for (auto func : functions) {
        delete func;
    }
}