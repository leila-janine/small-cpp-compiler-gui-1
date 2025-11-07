#include "SemanticAnalyzer.h"
#include "AST.h"
#include "SymbolTable.h"
#include "ErrorReporter.h"

SemanticAnalyzer::SemanticAnalyzer(SymbolTable& symbolTable, ErrorReporter& errorReporter)
    : symbolTable(symbolTable), errorReporter(errorReporter), hasErrorsFlag(false) {}

void SemanticAnalyzer::analyze(ASTNode* root) {
    if (!root) return;
    
    checkVariableDeclarations(root);
    checkFunctionDeclarations(root);
    checkTypeCompatibility(root);
    checkScope(root);
    
    for (const auto& child : root->children) {
        analyze(child.get());
    }
}

bool SemanticAnalyzer::hasErrors() const {
    return hasErrorsFlag;
}

std::vector<std::string> SemanticAnalyzer::getErrorMessages() const {
    return errorMessages;
}

const ASTNode* SemanticAnalyzer::getAST() const {
    return analyzedAST.get();
}

void SemanticAnalyzer::checkVariableDeclarations(ASTNode* node) {
    // Stub implementation - will be enhanced later
}

void SemanticAnalyzer::checkFunctionDeclarations(ASTNode* node) {
    // Stub implementation - will be enhanced later
}

void SemanticAnalyzer::checkTypeCompatibility(ASTNode* node) {
    // Stub implementation - will be enhanced later
}

void SemanticAnalyzer::checkScope(ASTNode* node) {
    // Stub implementation - will be enhanced later
}