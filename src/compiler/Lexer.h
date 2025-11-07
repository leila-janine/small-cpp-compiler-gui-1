#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>
#include <map>

enum class TokenType {
    KEYWORD,
    IDENTIFIER,
    LITERAL,
    OPERATOR,
    PUNCTUATION,
    END_OF_FILE,
    ERROR
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;

    Token() : type(TokenType::END_OF_FILE), value(""), line(0), column(0) {}
    Token(TokenType type, const std::string& value, int line, int column)
        : type(type), value(value), line(line), column(column) {}
};

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();
    
private:
    std::string source;
    size_t current;
    int line;
    int column;

    char peek();
    char advance();
    bool isAtEnd();
    void skipWhitespace();
    Token createToken(TokenType type, const std::string& value);
    Token scanToken();
    Token scanIdentifier();
    Token scanNumber();
    Token scanString();
    Token scanKeyword(const std::string& identifier);
};

#endif // LEXER_H