#ifndef SEMANTICANALYZER_H
#define SEMANTICANALYZER_H

#include "AST.h"
#include "SymbolTable.h"
#include "ErrorReporter.h"
#include <memory>

class SemanticAnalyzer {
public:
    SemanticAnalyzer(SymbolTable& symbolTable, ErrorReporter& errorReporter);
    
    void analyze(ASTNode* root);
    bool hasErrors() const;
    std::vector<std::string> getErrorMessages() const;
    const ASTNode* getAST() const;
    
private:
    SymbolTable& symbolTable;
    ErrorReporter& errorReporter;
    bool hasErrorsFlag;
    std::vector<std::string> errorMessages;
    std::unique_ptr<ASTNode> analyzedAST;

    void checkVariableDeclarations(ASTNode* node);
    void checkFunctionDeclarations(ASTNode* node);
    void checkTypeCompatibility(ASTNode* node);
    void checkScope(ASTNode* node);
};

#endif // SEMANTICANALYZER_H