#include "IRGenerator.h"

IRGenerator::IRGenerator() {}

void IRGenerator::visit(const ASTNode* node) {
    // Stub implementation that adds a placeholder instruction
    addInstruction(IROpType::NOP);
}

void IRGenerator::generateIR(const ASTNode* ast) {
    // Clear any existing instructions
    instructions.clear();
    
    // Visit the AST root
    if (ast) {
        visit(ast);
    }
}

const std::vector<IRInstruction>& IRGenerator::getInstructions() const {
    return instructions;
}

void IRGenerator::addInstruction(IROpType op, std::string result, std::string arg1, std::string arg2) {
    instructions.push_back(IRInstruction(op, result, arg1, arg2));
}