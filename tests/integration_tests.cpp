#include <gtest/gtest.h>
#include "../src/compiler/Lexer.h"
#include "../src/compiler/Parser.h"
#include "../src/compiler/SemanticAnalyzer.h"
#include "../src/compiler/CodeGen.h"
#include "../src/utils/ErrorReporter.h"

class CompilerIntegrationTest : public ::testing::Test {
protected:
    Lexer lexer;
    Parser parser;
    SemanticAnalyzer semanticAnalyzer;
    CodeGen codeGen;
    ErrorReporter errorReporter;

    void SetUp() override {
        // Initialize components if necessary
    }

    void TearDown() override {
        // Clean up resources if necessary
    }

    void compileAndRun(const std::string& code) {
        // Tokenize the code
        auto tokens = lexer.tokenize(code);
        ASSERT_FALSE(tokens.empty()) << "Lexer failed to tokenize the input.";

        // Parse the tokens
        auto ast = parser.parse(tokens);
        ASSERT_NE(ast, nullptr) << "Parser failed to generate AST.";

        // Perform semantic analysis
        bool semanticCheck = semanticAnalyzer.analyze(ast);
        ASSERT_TRUE(semanticCheck) << "Semantic analysis failed.";

        // Generate intermediate representation
        auto ir = codeGen.generateIR(ast);
        ASSERT_NE(ir, nullptr) << "Code generation failed.";

        // Here you could add code to execute the generated IR or assembly
    }
};

TEST_F(CompilerIntegrationTest, SimpleProgram) {
    std::string code = R"(
        int main() {
            return 0;
        }
    )";
    compileAndRun(code);
}

TEST_F(CompilerIntegrationTest, VariableDeclaration) {
    std::string code = R"(
        int main() {
            int x = 5;
            return x;
        }
    )";
    compileAndRun(code);
}

TEST_F(CompilerIntegrationTest, FunctionCall) {
    std::string code = R"(
        int add(int a, int b) {
            return a + b;
        }
        int main() {
            return add(2, 3);
        }
    )";
    compileAndRun(code);
}