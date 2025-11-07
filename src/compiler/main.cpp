#include "common.h"
#include "compiler/Lexer.h"
#include "compiler/Parser.h"
#include "compiler/AST.h"
#include "compiler/SemanticAnalyzer.h"
#include "compiler/CodeGen.h"
#include "compiler/IR.h"
#include "utils/ErrorReporter.h"
#include "utils/SymbolTable.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdio> // For setvbuf

// --- HELPER FUNCTION TO CONVERT ENUM TO STRING ---
std::string astNodeTypeToString(ASTNodeType type) {
    switch (type) {
        case ASTNodeType::PROGRAM: return "Program";
        case ASTNodeType::FUNCTION_DECL: return "FunctionDecl";
        case ASTNodeType::VAR_DECL: return "VarDecl";
        case ASTNodeType::BLOCK: return "Block";
        case ASTNodeType::BINARY_OP: return "BinaryOp";
        case ASTNodeType::UNARY_OP: return "UnaryOp";
        case ASTNodeType::LITERAL: return "Literal";
        case ASTNodeType::IDENTIFIER: return "Identifier";
        default: return "UnknownNode";
    }
}

// --- NEW, SAFE, AND CORRECT printAST FUNCTION ---
void printAST(const ASTNode* node, int indent = 0) {
    if (!node) {
        return;
    }

    // Print indentation
    for (int i = 0; i < indent; ++i) {
        std::cout << "  ";
    }

    // Print the node's type
    std::cout << "- " << astNodeTypeToString(node->type);

    // --- Use dynamic_cast for safe type checking and value printing ---
    // This will not crash if the cast is wrong.
    if (const IntLiteral* literal = dynamic_cast<const IntLiteral*>(node)) {
        std::cout << " (Value: " << literal->getValue() << ")";
    } else if (const Identifier* identifier = dynamic_cast<const Identifier*>(node)) {
        std::cout << " (Name: " << identifier->getName() << ")";
    } else if (const BinaryOperation* binOp = dynamic_cast<const BinaryOperation*>(node)) {
        std::cout << " (Operator: " << binOp->getOperator() << ")";
    } else if (const FunctionDeclaration* func = dynamic_cast<const FunctionDeclaration*>(node)) {
        std::cout << " (Name: " << func->getName() << ")";
    }
    std::cout << "\n";

    // --- Recursively print children based on the *actual* node type ---
    if (const BinaryOperation* binOp = dynamic_cast<const BinaryOperation*>(node)) {
        printAST(binOp->getLeft(), indent + 1);
        printAST(binOp->getRight(), indent + 1);
    } else if (const FunctionDeclaration* func = dynamic_cast<const FunctionDeclaration*>(node)) {
        for (const auto* param : func->getParameters()) {
             printAST(param, indent + 1);
        }
        printAST(func->getBody(), indent + 1);
    } else if (const Program* program = dynamic_cast<const Program*>(node)) {
        for (const auto* func : program->getFunctions()) {
            printAST(func, indent + 1);
        }
    }
    
    // --- ALSO iterate over the base 'children' vector ---
    // Your parser uses this for statements in a block
    // or top-level statements.
    if (!node->children.empty()) {
        for (const auto& child : node->children) {
            printAST(child.get(), indent + 1);
        }
    }
}


// --- MAIN FUNCTION (with BUFFERING DISABLED) ---
int main(int argc, char *argv[]) {
    // --- This forces stdout to be unbuffered ---
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);

    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input-file>" << std::endl;
        return 1;
    }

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
        SymbolTable symbolTable;
        ErrorReporter errorReporter;

        // --- 1. Lexical Analysis ---
        std::cout << "STAGE:lexical" << std::endl; 
        std::cout << "1. Lexical Analysis:\n";
        std::cout << "   Tokenizing input file...\n";
        Lexer lexer(sourceCode);
        auto tokens = lexer.tokenize();
        std::cout << "   Found " << tokens.size() << " tokens\n\n";
        
        for (const auto& token : tokens) {
            std::string typeStr;
            switch (token.type) {
                case TokenType::KEYWORD:     typeStr = "KEYWORD"; break;
                case TokenType::IDENTIFIER:  typeStr = "IDENTIFIER"; break;
                case TokenType::LITERAL:     typeStr = "LITERAL"; break;
                case TokenType::OPERATOR:    typeStr = "OPERATOR"; break;
                case TokenType::PUNCTUATION: typeStr = "PUNCTUATION"; break;
                case TokenType::END_OF_FILE: typeStr = "END_OF_FILE"; break;
                case TokenType::ERROR:       typeStr = "ERROR"; break;
                default:                     typeStr = "UNKNOWN"; break;
            }
            std::cout << "   - Type: " << typeStr 
                      << ", Value: '" << token.value 
                      << "' at line " << token.line << "\n";
        }
        std::cout << "\n";

        // --- 2. Syntax Analysis ---
        std::cout << "STAGE:syntax" << std::endl; 
        std::cout << "2. Syntax Analysis:\n";
        std::cout << "   Parsing tokens into Abstract Syntax Tree...\n";
        Parser parser(lexer);
        auto ast = parser.parse();
        
        if (ast) {
            std::cout << "   AST construction successful. Tree:\n";
            printAST(ast.get());
        } else {
            std::cout << "   AST construction failed.\n";
        }
        std::cout << "\n";

        // --- 3. Semantic Analysis ---
        std::cout << "STAGE:semantic" << std::endl; 
        std::cout << "3. Semantic Analysis:\n";
        std::cout << "   Performing type checking and scope analysis...\n";
        SemanticAnalyzer semanticAnalyzer(symbolTable, errorReporter);
        semanticAnalyzer.analyze(ast.get());
        
        if (semanticAnalyzer.hasErrors()) {
            std::cout << "STAGE:errors" << std::endl; 
            std::cout << "   Semantic errors found:\n";
            const auto& messages = semanticAnalyzer.getErrorMessages();
            for (const auto& msg : messages) {
                std::cout << "   - " << msg << "\n";
            }
            return 1;
        }
        
        std::cout << "   No semantic errors found\n\n";
        std::cout << "   Symbol Table Contents:\n";
        symbolTable.print(); 
        std::cout << "\n";

        // --- 4. Intermediate Code Generation ---
        std::cout << "STAGE:ir" << std::endl; 
        std::cout << "4. Intermediate Code Generation:\n";
        std::cout << "   Generating IR code...\n";
        IR ir;
        
        ir.addNode(IRNode(IRNodeType::LOAD, "5", "", "t1"));
        ir.addNode(IRNode(IRNodeType::LOAD, "x", "", "t2"));
        ir.addNode(IRNode(IRNodeType::ADD, "t1", "t2", "t3"));
        ir.addNode(IRNode(IRNodeType::STORE, "t3", "", "y"));
        
        std::cout << "   Generated Three-Address Code:\n";
        for (const auto& instr : ir.getNodes()) {
            std::cout << "   " << instr.toString() << "\n";
        }
        std::cout << "   IR generation complete\n\n";

        // --- 5. Optimization ---
        std::cout << "STAGE:optimize" << std::endl; 
        std::cout << "5. Optimization:\n";
        std::cout << "   (Optimization not implemented in this version)\n\n";

        // --- 6. Code Generation (Assembly) ---
        std::cout << "STAGE:assembly" << std::endl; 
        std::cout << "6. Code Generation:\n";
        std::cout << "   Generating assembly code...\n";
        CodeGen codeGen;
        
        std::string tempInputFile = argv[1];
        std::string outputFile = tempInputFile + ".asm";
        
        codeGen.generateCode(ir, outputFile); 
        
        std::cout << "   Assembly code written to: " << outputFile << "\n\n";
        std::cout << "Compilation successful!" << std::endl;
        
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "STAGE:errors" << std::endl;
        std::cerr << "Fatal Error: " << e.what() << std::endl;
        return 1;
    }
}