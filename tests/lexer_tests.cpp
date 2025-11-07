#include <gtest/gtest.h>
#include "../src/compiler/Lexer.h"

class LexerTest : public ::testing::Test {
protected:
    Lexer* lexer;

    void SetUp() override {
        lexer = new Lexer();
    }

    void TearDown() override {
        delete lexer;
    }
};

TEST_F(LexerTest, TokenizeKeywords) {
    std::string code = "int main() { return 0; }";
    lexer->setInput(code);
    Token token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::KEYWORD);
    EXPECT_EQ(token.value, "int");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::IDENTIFIER);
    EXPECT_EQ(token.value, "main");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::SYMBOL);
    EXPECT_EQ(token.value, "(");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::SYMBOL);
    EXPECT_EQ(token.value, ")");
}

TEST_F(LexerTest, TokenizeOperators) {
    std::string code = "a + b - c * d / e;";
    lexer->setInput(code);
    Token token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::IDENTIFIER);
    EXPECT_EQ(token.value, "a");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::OPERATOR);
    EXPECT_EQ(token.value, "+");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::IDENTIFIER);
    EXPECT_EQ(token.value, "b");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::OPERATOR);
    EXPECT_EQ(token.value, "-");
}

TEST_F(LexerTest, TokenizeLiterals) {
    std::string code = "int x = 42;";
    lexer->setInput(code);
    Token token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::KEYWORD);
    EXPECT_EQ(token.value, "int");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::IDENTIFIER);
    EXPECT_EQ(token.value, "x");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::OPERATOR);
    EXPECT_EQ(token.value, "=");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::LITERAL);
    EXPECT_EQ(token.value, "42");
}

TEST_F(LexerTest, HandleInvalidInput) {
    std::string code = "int @main() { return 0; }";
    lexer->setInput(code);
    Token token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::KEYWORD);
    EXPECT_EQ(token.value, "int");

    token = lexer->nextToken();
    EXPECT_EQ(token.type, TokenType::INVALID);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}