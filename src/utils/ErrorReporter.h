#ifndef ERROR_REPORTER_H
#define ERROR_REPORTER_H

#include <string>
#include <iostream>

class ErrorReporter {
public:
    // Report a lexical error
    static void reportLexicalError(const std::string& message, int line, int column) {
        std::cerr << "Lexical Error: " << message << " at line " << line << ", column " << column << std::endl;
    }

    // Report a syntax error
    static void reportSyntaxError(const std::string& message, int line, int column) {
        std::cerr << "Syntax Error: " << message << " at line " << line << ", column " << column << std::endl;
    }

    // Report a semantic error
    static void reportSemanticError(const std::string& message, int line, int column) {
        std::cerr << "Semantic Error: " << message << " at line " << line << ", column " << column << std::endl;
    }

    // Report a general error
    static void reportError(const std::string& message, int line, int column) {
        std::cerr << "Error: " << message << " at line " << line << ", column " << column << std::endl;
    }
};

#endif // ERROR_REPORTER_H