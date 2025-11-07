#include <gtest/gtest.h>
#include "../src/compiler/SemanticAnalyzer.h"
#include "../src/utils/ErrorReporter.h"

class SemanticAnalyzerTest : public ::testing::Test {
protected:
    SemanticAnalyzer* analyzer;
    ErrorReporter* errorReporter;

    void SetUp() override {
        errorReporter = new ErrorReporter();
        analyzer = new SemanticAnalyzer(errorReporter);
    }

    void TearDown() override {
        delete analyzer;
        delete errorReporter;
    }
};

TEST_F(SemanticAnalyzerTest, TestVariableDeclaration) {
    // Test for valid variable declaration
    std::string code = "int a;";
    ASSERT_TRUE(analyzer->analyze(code));
    ASSERT_EQ(errorReporter->getErrorCount(), 0);
}

TEST_F(SemanticAnalyzerTest, TestVariableScope) {
    // Test for variable scope resolution
    std::string code = "int main() { int a; { int a; } }";
    ASSERT_TRUE(analyzer->analyze(code));
    ASSERT_EQ(errorReporter->getErrorCount(), 0);
}

TEST_F(SemanticAnalyzerTest, TestTypeMismatch) {
    // Test for type mismatch error
    std::string code = "int a; a = 3.14;";
    ASSERT_FALSE(analyzer->analyze(code));
    ASSERT_GT(errorReporter->getErrorCount(), 0);
}

TEST_F(SemanticAnalyzerTest, TestUndefinedVariable) {
    // Test for usage of undefined variable
    std::string code = "int main() { a = 5; }";
    ASSERT_FALSE(analyzer->analyze(code));
    ASSERT_GT(errorReporter->getErrorCount(), 0);
}

TEST_F(SemanticAnalyzerTest, TestFunctionDeclaration) {
    // Test for valid function declaration
    std::string code = "void func() {}";
    ASSERT_TRUE(analyzer->analyze(code));
    ASSERT_EQ(errorReporter->getErrorCount(), 0);
}

TEST_F(SemanticAnalyzerTest, TestFunctionCall) {
    // Test for valid function call
    std::string code = "void func(); int main() { func(); }";
    ASSERT_TRUE(analyzer->analyze(code));
    ASSERT_EQ(errorReporter->getErrorCount(), 0);
}