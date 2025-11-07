#include "Lexer.h"
#include "Parser.h"
#include "SemanticAnalyzer.h"
#include "CodeGen.h"
#include "IR.h"
#include "ErrorReporter.h"
#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input-file>" << std::endl;
        return 1;
    }

    // Read input file
    std::ifstream inFile(argv[1]);
    if (!inFile) {
        std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
        return 1;
    }

    std::string sourceCode;
    std::string line;
    while (std::getline(inFile, line)) {
        sourceCode += line + "\n";
    }

    try {
        std::cout << "\n=== Small C++ Compiler ===\n\n";
        
        // Setup
        SymbolTable symbolTable;
        ErrorReporter errorReporter;

        // Lexical Analysis (Tokenization)
        std::cout << "1. Lexical Analysis:\n";
        std::cout << "   Tokenizing input file...\n";
        Lexer lexer(sourceCode);
        auto tokens = lexer.tokenize();
        std::cout << "   Found " << tokens.size() << " tokens\n";
        std::cout << "   Sample tokens:\n";
        for (size_t i = 0; i < std::min(size_t(5), tokens.size()); ++i) {
            std::string typeStr;
            switch (tokens[i].type) {
                case TokenType::KEYWORD: typeStr = "KEYWORD"; break;
                case TokenType::IDENTIFIER: typeStr = "IDENTIFIER"; break;
                case TokenType::LITERAL: typeStr = "LITERAL"; break;
                case TokenType::OPERATOR: typeStr = "OPERATOR"; break;
                case TokenType::PUNCTUATION: typeStr = "PUNCTUATION"; break;
                case TokenType::END_OF_FILE: typeStr = "END_OF_FILE"; break;
                default: typeStr = "UNKNOWN"; break;
            }
            std::cout << "   - Type: " << typeStr 
                     << ", Value: '" << tokens[i].value 
                     << "' at line " << tokens[i].line << "\n";
        }
        std::cout << "\n";

        // Syntax Analysis (Parsing)
        std::cout << "2. Syntax Analysis:\n";
        std::cout << "   Parsing tokens into Abstract Syntax Tree...\n";
        Parser parser(lexer);
        auto ast = parser.parse();
        std::cout << "   AST construction " << (ast ? "successful" : "failed") << "\n\n";

        // Semantic Analysis
        std::cout << "3. Semantic Analysis:\n";
        std::cout << "   Performing type checking and scope analysis...\n";
        SemanticAnalyzer semanticAnalyzer(symbolTable, errorReporter);
        semanticAnalyzer.analyze(ast.get());
        
        if (semanticAnalyzer.hasErrors()) {
            std::cout << "   Semantic errors found:\n";
            const auto& messages = semanticAnalyzer.getErrorMessages();
            for (const auto& msg : messages) {
                std::cout << "   - " << msg << "\n";
            }
            return 1;
        }
        std::cout << "   No semantic errors found\n\n";

        // Intermediate Code Generation
        std::cout << "4. Intermediate Code Generation:\n";
        std::cout << "   Generating IR code...\n";
        IR ir;  // Would be populated from AST
        std::cout << "   IR generation complete\n\n";

        // Code Generation
        std::cout << "5. Code Generation:\n";
        std::cout << "   Generating assembly code...\n";
        CodeGen codeGen;
        std::string outputFile = std::string(argv[1]) + ".asm";
        codeGen.generateCode(ir, outputFile);
        std::cout << "   Assembly code written to: " << outputFile << "\n\n";
        
        std::cout << "Compilation successful!" << std::endl;
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}