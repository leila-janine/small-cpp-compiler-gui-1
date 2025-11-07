#include <gtest/gtest.h>
#include "Parser.h"
#include "AST.h"

class ParserTest : public ::testing::Test {
protected:
    Parser* parser;

    void SetUp() override {
        parser = new Parser();
    }

    void TearDown() override {
        delete parser;
    }
};

TEST_F(ParserTest, TestSimpleExpression) {
    const char* input = "a + b;";
    parser->setInput(input);
    ASTNode* root = parser->parse();
    ASSERT_NE(root, nullptr);
    // Further assertions to validate the structure of the AST
}

TEST_F(ParserTest, TestVariableDeclaration) {
    const char* input = "int x = 10;";
    parser->setInput(input);
    ASTNode* root = parser->parse();
    ASSERT_NE(root, nullptr);
    // Further assertions to validate the structure of the AST
}

TEST_F(ParserTest, TestFunctionDeclaration) {
    const char* input = "void func() {}";
    parser->setInput(input);
    ASTNode* root = parser->parse();
    ASSERT_NE(root, nullptr);
    // Further assertions to validate the structure of the AST
}

TEST_F(ParserTest, TestSyntaxError) {
    const char* input = "int x = ;"; // Missing value
    parser->setInput(input);
    ASSERT_THROW(parser->parse(), SyntaxError);
}