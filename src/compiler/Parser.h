#ifndef PARSER_H
#define PARSER_H

#include "AST.h"
#include "Lexer.h"
#include "SemanticAnalyzer.h"
#include <memory>
#include <vector>

class Parser {
public:
    Parser(Lexer& lexer);
    std::unique_ptr<ASTNode> parse();
    
private:
    Lexer& lexer;
    Token currentToken;

    void consume(TokenType type);
    void error(const std::string& message);
    std::unique_ptr<ASTNode> parseExpression();
    std::unique_ptr<ASTNode> parseStatement();
    std::unique_ptr<ASTNode> parseDeclaration();
    void parseProgram(std::vector<std::unique_ptr<ASTNode>>& statements);
};

#endif // PARSER_H